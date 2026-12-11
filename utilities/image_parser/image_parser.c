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
 * @file image_parser.c
 *
 * @brief This file contains image parser implementation
 *
 * @details
 *
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "image_parser.h"
#include "logger.h"
#include "flash.h"
#include "syna_device.h"
#include "gpt_parser.h"

static struct version_table_t *nand_pt = NULL;
static uint32_t nand_active_slot;

/* Default to 16 blocks, will be updated after parsing NAND PT */
static uint32_t skip_randomized_blks = 16;

extern int __preload_buf_start;
extern int __img_buff_start;

static flash_image_info_st flash_image_info = {
                    .flash_magic_number = NOR_FLASH_MAGIC_NUMBER,
                    .flash_attr_A_offset = FLASH_ATTRIBUTE_A_OFFSET,
                    .flash_attr_B_offset = FLASH_ATTRIBUTE_B_OFFSET,
                    .flash_attr_offset = FLASH_ATTRIBUTE_SIZE,
                    .curr_partition = 0
                    };

/**
* @brief   Direct read from flash memory
*
* @param offset - offset in flash memory
* @return uint32_t - address in X
*/
static uint8_t *flash_direct_read(int32_t offset)
{
    if (offset < 0 || offset > (XSPI_XIP_END_ADDRESS - XSPI_XIP_BASE_ADDRESS))
        return NULL;

    return (uint8_t *)(uintptr_t)(XSPI_XIP_BASE_ADDRESS + offset);
}

/**
 * @brief   Copy the image body
 *
 * @param dest_address - destination address
 * @param src_address - source address
 * @param length - length of the image body
 */
static void word_copy(uint32_t dest_address, uint32_t src_address, uint32_t length)
{
    volatile uint32_t *ptr = (volatile uint32_t *)dest_address;
    volatile uint32_t *ptr2 = (volatile uint32_t *)src_address;

    for (uint32_t i = 0; i < length/4; i++) {
        ptr[i] = ptr2[i];
    }
}

/**
 * @brief   Load the System Manager image from flash memory
 *
 * @param pImage - image body pointer
 * @param length - image body length
 * @return int32_t Image Entry Point
 */
int32_t load_image_on_memory(uint8_t *pImage, uint32_t length)
{
    uint32_t image_body_size, num_sections;
    image_trailer_t trailer = {0};
    segment_info_t seg_info = {0};
    uint32_t img_pos = 0;
    uint32_t body_offset;
    uint32_t *img_offset = (uint32_t *)pImage; /* Image offset in flash memory */

    image_body_size = length;
    body_offset = 0;
    img_pos = (length - 4);
    /* Read the last word to get num of segments from trailer info*/
    trailer.segment_count = img_offset[img_pos/4];

   LOG_DEBUG(LOG_MOD_SYSTEM,"pos:0x%X offset:0x%X seg:0x%X\n", img_pos, img_offset, img_offset[img_pos / 4]);

    /* Set offset to read the trailer sync word*/
    img_pos = length - (trailer.segment_count*sizeof(segment_info_t) + 8);
    trailer.magic = img_offset[img_pos/4]; /* Read the trailer sync word */
    img_pos += 4; /* Move to the next word for segment info */

    if (trailer.magic != IMAGE_TRAILER_MAGIC) {
        LOG_ERROR(LOG_MOD_SYSTEM,"Image trailer magic number mismatch %X\n", trailer.magic);
        return -1;
    }

    for(int i = 0; i < trailer.segment_count; i++) {
        /* Copy segment info from image offset */
        memcpy(&seg_info, (uint8_t*)&pImage[img_pos+(i*sizeof(segment_info_t))], sizeof(segment_info_t));
        if(seg_info.needs_copy) {
            word_copy(seg_info.load_address, (uint32_t)&pImage[body_offset+seg_info.offset], seg_info.length);
        } else {
            LOG_INFO(LOG_MOD_SYSTEM,"No copy segment %d\n", i);
        }
    }

    return 0;
}

uint32_t get_nand_skip_blks(void)
{
    return skip_randomized_blks;
}

static int32_t image_parser_misc_bootctrl_read(image_parser_misc_boot_ctrl_t *ctrl)
{
    struct gpt_ent misc_pt;
    int pt_index;
    long long rc;
    uint8_t *dma_buf;

    if (!ctrl) {
        return -1;
    }

    (void)memset(ctrl, 0, sizeof(*ctrl));

    pt_index = find_partition(MISC_NAME);
    if (pt_index < 0) {
        return -1;
    }

    if (fetch_partition_info(pt_index, &misc_pt) < 0) {
        return -1;
    }

    dma_buf = (uint8_t *)(uintptr_t)(&__preload_buf_start);
    (void)memset(dma_buf, 0, sizeof(*ctrl));

    rc = read_image_from_offset(&misc_pt,
                                (unsigned int)IMAGE_PARSER_SYNA_SPACE_OFFSET_IN_MISC,
                                (unsigned int)sizeof(*ctrl),
                                (unsigned char *)dma_buf);
    if (rc != 0) {
        return -1;
    }

    memcpy(ctrl, dma_buf, sizeof(*ctrl));
    return 0;
}

static int32_t image_parser_misc_bootctrl_write(const image_parser_misc_boot_ctrl_t *ctrl)
{
    struct gpt_ent misc_pt;
    int pt_index;
    long long rc;
    uint8_t *dma_buf;

    if (!ctrl) {
        return -1;
    }

    pt_index = find_partition(MISC_NAME);
    if (pt_index < 0) {
        return -1;
    }

    if (fetch_partition_info(pt_index, &misc_pt) < 0) {
        return -1;
    }

    dma_buf = (uint8_t *)(uintptr_t)(&__preload_buf_start);
    memcpy(dma_buf, ctrl, sizeof(*ctrl));

    rc = write_image_to_offset(&misc_pt,
                               (unsigned int)IMAGE_PARSER_SYNA_SPACE_OFFSET_IN_MISC,
                               (unsigned int)sizeof(*ctrl),
                               (unsigned char *)(uintptr_t)dma_buf);
    return (rc == 0) ? 0 : -1;
}

static void image_parser_misc_bootctrl_log(const image_parser_misc_boot_ctrl_t *ctrl)
{
    if (!ctrl) {
        return;
    }

    LOG_DEBUG(LOG_MOD_SYSTEM,
             "A/B: bootctrl magic=0x%08x ver=%u rec_tries=%u\n",
             (unsigned int)ctrl->magic,
             (unsigned int)ctrl->version,
             (unsigned int)ctrl->recovery_tries_remaining);

    LOG_DEBUG(LOG_MOD_SYSTEM,
             "A/B: slot A prio=%u tries=%u ok=%u verity_bad=%u\n",
             (unsigned int)ctrl->slot_info[0].priority,
             (unsigned int)ctrl->slot_info[0].tries_remaining,
             (unsigned int)ctrl->slot_info[0].successful_boot,
             (unsigned int)ctrl->slot_info[0].verity_corrupted);
    LOG_DEBUG(LOG_MOD_SYSTEM,
             "A/B: slot B prio=%u tries=%u ok=%u verity_bad=%u\n",
             (unsigned int)ctrl->slot_info[1].priority,
             (unsigned int)ctrl->slot_info[1].tries_remaining,
             (unsigned int)ctrl->slot_info[1].successful_boot,
             (unsigned int)ctrl->slot_info[1].verity_corrupted);
}

static bool image_parser_misc_bootctrl_is_valid(const image_parser_misc_boot_ctrl_t *ctrl)
{
    if (!ctrl) {
        return false;
    }
    return ((uint32_t)IMAGE_PARSER_MISC_BOOTCTRL_MAGIC == (uint32_t)ctrl->magic) &&
           ((uint8_t)IMAGE_PARSER_MISC_BOOTCTRL_VERSION == (uint8_t)ctrl->version);
}

static bool image_parser_misc_slot_is_bootable(const image_parser_misc_boot_ctrl_t *ctrl, int slot_num)
{
    const image_parser_misc_slot_metadata_t *slot;

    if (!ctrl) {
        return false;
    }
    if ((slot_num != 0) && (slot_num != 1)) {
        return false;
    }

    slot = &ctrl->slot_info[slot_num];
    return (slot->priority > 1U) &&
           (slot->verity_corrupted == 0U) &&
           ((slot->successful_boot != 0U) || (slot->tries_remaining > 0U));
}

static image_parser_boot_slot_t image_parser_misc_slot_select(const image_parser_misc_boot_ctrl_t *ctrl)
{
    if (!ctrl) {
        return IMAGE_PARSER_BOOT_SLOT_INVALID;
    }

    if (!image_parser_misc_slot_is_bootable(ctrl, 0) && !image_parser_misc_slot_is_bootable(ctrl, 1)) {
        return IMAGE_PARSER_BOOT_SLOT_INVALID;
    }
    if (image_parser_misc_slot_is_bootable(ctrl, 0) && !image_parser_misc_slot_is_bootable(ctrl, 1)) {
        return IMAGE_PARSER_BOOT_SLOT_A;
    }
    if (!image_parser_misc_slot_is_bootable(ctrl, 0) && image_parser_misc_slot_is_bootable(ctrl, 1)) {
        return IMAGE_PARSER_BOOT_SLOT_B;
    }

    if (ctrl->slot_info[0].priority != ctrl->slot_info[1].priority) {
        return (ctrl->slot_info[0].priority > ctrl->slot_info[1].priority) ? IMAGE_PARSER_BOOT_SLOT_A : IMAGE_PARSER_BOOT_SLOT_B;
    }
    if (ctrl->slot_info[0].successful_boot != ctrl->slot_info[1].successful_boot) {
        return (ctrl->slot_info[0].successful_boot > ctrl->slot_info[1].successful_boot) ? IMAGE_PARSER_BOOT_SLOT_A : IMAGE_PARSER_BOOT_SLOT_B;
    }
    if (ctrl->slot_info[0].tries_remaining != ctrl->slot_info[1].tries_remaining) {
        return (ctrl->slot_info[0].tries_remaining > ctrl->slot_info[1].tries_remaining) ? IMAGE_PARSER_BOOT_SLOT_A : IMAGE_PARSER_BOOT_SLOT_B;
    }

    return IMAGE_PARSER_BOOT_SLOT_A;
}

int32_t image_parser_init_abmode_from_misc(image_parser_boot_slot_t default_slot)
{
    image_parser_misc_boot_ctrl_t ctrl;

    if ((default_slot != IMAGE_PARSER_BOOT_SLOT_A) && (default_slot != IMAGE_PARSER_BOOT_SLOT_B)) {
        return -1;
    }

    (void)memset(&ctrl, 0, sizeof(ctrl));
    ctrl.slot_info[(int)default_slot].priority = 8U;
    ctrl.slot_info[(int)default_slot].tries_remaining = 2U;
    ctrl.slot_info[(int)default_slot].successful_boot = 0U;

    ctrl.slot_info[1 - (int)default_slot].priority = 3U;
    ctrl.slot_info[1 - (int)default_slot].tries_remaining = 2U;
    ctrl.slot_info[1 - (int)default_slot].successful_boot = 0U;

    ctrl.version = (uint8_t)IMAGE_PARSER_MISC_BOOTCTRL_VERSION;
    ctrl.magic = (uint32_t)IMAGE_PARSER_MISC_BOOTCTRL_MAGIC;

    LOG_DEBUG(LOG_MOD_SYSTEM, "A/B: init bootctrl in misc (default=%c)\n",
             (default_slot == IMAGE_PARSER_BOOT_SLOT_B) ? 'B' : 'A');
    image_parser_misc_bootctrl_log(&ctrl);

    return image_parser_misc_bootctrl_write(&ctrl);
}

int32_t image_parser_get_boot_slot_from_misc(image_parser_boot_slot_t *slot)
{
    image_parser_misc_boot_ctrl_t misc_ctrl;
    image_parser_boot_slot_t selected;

    if (!slot) {
        return -1;
    }

    *slot = IMAGE_PARSER_BOOT_SLOT_INVALID;

    if (image_parser_misc_bootctrl_read(&misc_ctrl) != 0) {
        return -1;
    }

    if (!image_parser_misc_bootctrl_is_valid(&misc_ctrl)) {
        LOG_WARNING(LOG_MOD_SYSTEM,
                    "misc boot control invalid (magic=0x%08d version=%d)\n",
                    (uint32_t)misc_ctrl.magic, (uint8_t)misc_ctrl.version);
        return -1;
    }

    image_parser_misc_bootctrl_log(&misc_ctrl);

    selected = image_parser_misc_slot_select(&misc_ctrl);
    *slot = selected;
    LOG_DEBUG(LOG_MOD_SYSTEM, "A/B: selected slot %c from misc\n",
             (selected == IMAGE_PARSER_BOOT_SLOT_B) ? 'B' : 'A');
    return 0;
}

int32_t image_parser_try_abmode_from_misc(image_parser_boot_slot_t slot)
{
    image_parser_misc_boot_ctrl_t ctrl;
    image_parser_misc_slot_metadata_t *slot_meta;

    if ((slot != IMAGE_PARSER_BOOT_SLOT_A) && (slot != IMAGE_PARSER_BOOT_SLOT_B)) {
        return -1;
    }

    if (image_parser_misc_bootctrl_read(&ctrl) != 0) {
        return -1;
    }
    if (!image_parser_misc_bootctrl_is_valid(&ctrl)) {
        return 1;
    }

    slot_meta = &ctrl.slot_info[(int)slot];
    if (slot_meta->tries_remaining > 0U) {
        slot_meta->tries_remaining -= 1U;
        LOG_DEBUG(LOG_MOD_SYSTEM, "A/B: consume a try for slot %c\n",
                 (slot == IMAGE_PARSER_BOOT_SLOT_B) ? 'B' : 'A');
        image_parser_misc_bootctrl_log(&ctrl);
        if (image_parser_misc_bootctrl_write(&ctrl) != 0) {
            return -1;
        }
        return 0;
    }

    if (slot_meta->priority >= 2U) {
        slot_meta->priority = (uint8_t)(slot_meta->priority - 2U);
    } else {
        slot_meta->priority = 0U;
    }
    LOG_DEBUG(LOG_MOD_SYSTEM, "A/B: slot %c out of tries; reduce priority\n",
             (slot == IMAGE_PARSER_BOOT_SLOT_B) ? 'B' : 'A');
    image_parser_misc_bootctrl_log(&ctrl);
    if (image_parser_misc_bootctrl_write(&ctrl) != 0) {
        return -1;
    }
    return -1;
}

static uint32_t get_nand_subimg_blks(uint32_t idx)
{
    if (nand_pt == NULL) {
        LOG_INFO(LOG_MOD_SYSTEM, "NAND partition table not found\n");
        return 0;
    }

	return nand_pt->table[idx].part1_blks;
}

/**
 * @fn int32_t get_nand_partition_info(void)
 * @brief Get the NAND partition information update global nand_pt pointer
 *
 * @return int32_t - status
 */
int32_t get_nand_partition_info(void)
{
    int ret = 0, blk_count = 8, cur_blk = 0;
    uint8_t *buf = (uint8_t*)malloc(PT_SIZE);
    uint32_t offset = 0;

    if (!buf) {
        LOG_INFO(LOG_MOD_SYSTEM, "NAND PT parse failed\n");
        ret = -1;
        goto Ret;
    }

    geometry_t *geo = NULL;
    flash_device_t *dev = get_flash_device(FLASH_INSTANCE_0);

    if (!dev || !dev->ctx) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Flash device not initialized\n");
        ret = -1;
        goto Ret;
    }

    geo = &((flash_ctx_t*)dev->ctx)->geo;

    if (!geo || geo->block_size == 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Invalid flash geometry: block_size is 0 or geometry unavailable\n");
        ret = -1;
        goto Ret;
    }

    do {
        size_t total = 0;
        struct version_table_t *bp = NULL;

        ++cur_blk;

	LOG_DEBUG(LOG_MOD_SYSTEM, "---debug---, page:0x%x, block:0x%x %s\n", geo->page_size, geo->block_size, __TIME__);

        /*
         * Correctly calculate the offset of the version table copy to align with U-Boot's layout.
         * The real flash layout is: [block0] [preboot0] [preboot1] ... [preboot7]
         * There is no extra block0 preceding every copy.
         */
        uint32_t i = cur_blk - 1;
        uint32_t offset = 0;

        if (geo->page_size == 4096) {
            uint32_t slot_start_physical = geo->block_size + i * (SPI_BOOT_PART_SIZE * 2);
            uint32_t logical_offset_in_slot = SPI_BOOT_PART_SIZE - SPI_PT_OFFSET;
            uint32_t logical_page_index = logical_offset_in_slot / 2048;
            uint32_t physical_offset_in_slot = logical_page_index * geo->page_size;
            offset = slot_start_physical + physical_offset_in_slot;
            LOG_DEBUG(LOG_MOD_SYSTEM, "ROM compat (copy %d): logical=0x%X physical=0x%X\n", i, (i * SPI_BOOT_PART_SIZE), offset);
        } else {
            /* Standard mode (non-ROM compat):
             * slot_start = block0_size + i * slot_size
             * offset = slot_start + slot_size - PT_OFFSET
             */
            uint32_t slot_size = SPI_BOOT_PART_SIZE;
            offset = geo->block_size + (i + 1) * slot_size - SPI_PT_OFFSET;
            LOG_DEBUG(LOG_MOD_SYSTEM, "Standard (copy %d): offset=0x%X\n", i, offset);
        }
        LOG_DEBUG(LOG_MOD_SYSTEM, "NAND PT read offset: 0x%X buf: %p\n", offset, buf);
        if (flash_nand_read(FLASH_INSTANCE_0, offset, buf, PT_SIZE) != FLASH_DRIVER_OK) {
            LOG_ERROR(LOG_MOD_SYSTEM, "NAND PT read failed\n");
            ret = -1;
            goto Ret;
        }

        bp = (struct version_table_t *)buf;
        if (bp->magic != NAND_MAGIC_NUMBER) {
            LOG_ERROR(LOG_MOD_SYSTEM, "Invalid NAND bootparam magic %08X\n", bp->magic);
            continue;
        }

        if (bp->num_entries > 16) {
            LOG_ERROR(LOG_MOD_SYSTEM, "NAND bootparam num_entries invalid: %d\n", bp->num_entries);
            ret = -1;
            goto Ret;
        }

        total = offsetof(struct version_table_t, table) + (size_t)bp->num_entries * sizeof(struct ver_table_entry_t);
        nand_pt = (struct version_table_t*)malloc(total);
        if (!nand_pt) {
            LOG_ERROR(LOG_MOD_SYSTEM, "NAND PT malloc failed\n");
            ret = -1;
            goto Ret;
        }

        memcpy(nand_pt, bp, sizeof(struct version_table_t));
        for(int i = 0; i < bp->num_entries; i++) {
            memcpy(&nand_pt->table[i], &bp->table[i], sizeof(struct ver_table_entry_t));
            LOG_DEBUG(LOG_MOD_SYSTEM, "NAND Part %d: Name=%s, StartBlk=%d, Blks=%d\n",
                    i, bp->table[i].name, bp->table[i].part1_start_blkind, bp->table[i].part1_blks);
        }
        break;
    } while(--blk_count);

    /* MTD 0 and MTD 1 are unrandomized */
	skip_randomized_blks = get_nand_subimg_blks(0) + get_nand_subimg_blks(1);
    LOG_DEBUG(LOG_MOD_SYSTEM, "NAND skip randomized blocks: %u\n", skip_randomized_blks);

Ret:
    if (buf) free(buf);
    return ret;
}

/**
 * @fn static uint32_t get_nand_image_offset(uint32_t)
 * @brief Get the offset of the image in NAND flash memory
 *
 * @param image_id - Image ID
 * @return Offset of the image
 */
static uint32_t get_nand_image_offset(uint32_t image_id)
{
    const char *name;
    geometry_t *geo = NULL;
    flash_device_t *dev = get_flash_device(FLASH_INSTANCE_0);

    if (dev && dev->ctx)
        geo = &((flash_ctx_t*)dev->ctx)->geo;

    if (nand_pt == NULL) {
        LOG_INFO(LOG_MOD_SYSTEM, "NAND partition table not found\n");
        return 0;
    }

    if (image_id == IMAGE_ID_UBOOT || image_id == IMAGE_ID_OPTEE_CONTAINER_HEADER || image_id == IMAGE_ID_SM) {
        name = (nand_active_slot == 0) ? "cmboot_a" : "cmboot_b";
    } else {
        LOG_INFO(LOG_MOD_SYSTEM, "Invalid image id 0x%X\n", image_id);
        return 0;
    }

    if (nand_pt->magic != NAND_MAGIC_NUMBER) {
        LOG_INFO(LOG_MOD_SYSTEM, "NAND partition table magic mismatch %X\n", nand_pt->magic);
        return 0;
    }

    for (int i = 0; i < nand_pt->num_entries; i++) {
        if (!strcmp(nand_pt->table[i].name, name)) {
            LOG_DEBUG(LOG_MOD_SYSTEM, "NAND Image %s offset: 0x%X\n", name,
                      nand_pt->table[i].part1_start_blkind * geo->block_size);
            return nand_pt->table[i].part1_start_blkind * geo->block_size;
        }
     }
     return 0;
 }

 /**
 * @fn uint32_t get_image_offset_for_partition(uint32_t, uint32_t)
 * @brief Get the absolute flash offset of an image in the specified partition
 *
 * @param partition_idx - Partition index (0=A, 1=B)
 * @param image_id - Image ID
 * @return Absolute flash offset, or 0 if not found
 */
uint32_t get_image_offset_for_partition(uint32_t partition_idx, uint32_t image_id)
{
    flash_image_info_st *image_ctx = &flash_image_info;

    if (partition_idx >= MAX_BOOT_PARTITION_NUM) return 0;
    if (!image_ctx->p_flash_attr) return 0;
    if (!image_ctx->flash_layout[partition_idx]) return 0;

    for (int i = 0; i < image_ctx->p_flash_attr->Partition_enties; i++) {
        if (image_ctx->flash_layout[partition_idx]->pt[i].flash_type == image_id) {
            return image_ctx->flash_layout[partition_idx]->pt[i].offset;
        }
    }
    return 0;
}

/**
 * @fn uint32_t get_image_offset(uint32_t)
 * @brief Get the offset of the image
 *
 * @param image_id - Image ID
 * @return Offset of the image
 */
uint32_t get_image_offset(uint32_t image_id)
{
    for (int i = 0; i < flash_image_info.p_flash_attr->Partition_enties; i++) {
        if (flash_image_info.flash_layout[flash_image_info.curr_partition]->pt[i].flash_type == image_id) {
            return flash_image_info.flash_layout[flash_image_info.curr_partition]->pt[i].offset;
        }
    }
    LOG_INFO(LOG_MOD_SYSTEM, "Invalid image id 0x%X\n", image_id);
    return 0;
}

/**
 * @fn static uint32_t get_partition_indicator( uint32_t)
 * @brief Get the current partition indicator
 *
 * @param indic_addr_offset - Indicator address offset
 * @return uint32_t - partition index
 */
static uint32_t get_partition_indicator( uint32_t indic_addr_offset)
{
    uint8_t *entry_prt = NULL;
    uint32_t indic_addr = 0;

    typedef struct _entry_table_t {
        uint16_t index;
        uint16_t valid;
    } entry_table_t;

    entry_table_t entry_buf[ ENTRIES_BUF_LEN ];

    for (int i = 0; i < (BOOT_PARTITION_ENTRIES_LEN / ENTRIES_BUF_LEN); i++) {

        memset( (uint8_t *)entry_buf, 0, sizeof(entry_buf) );

        indic_addr = indic_addr_offset + ( i * sizeof(entry_buf) );
        LOG_DEBUG(LOG_MOD_SYSTEM, "  indic \t 0x%x\n", indic_addr);
        entry_prt = flash_direct_read(indic_addr);
        memcpy(entry_buf, entry_prt, sizeof(entry_buf));

        for (int j = 0; j < ENTRIES_BUF_LEN; j++) {
            if (BOOT_PARTITION_ENTRY_VALID == entry_buf[j].valid) {
                switch (entry_buf[j].index) {
                case BOOT_PARTITION_A_MAGIC:
                    return 0; break;
                case BOOT_PARTITION_B_MAGIC:
                    return 1; break;
                default:
                    LOG_INFO(LOG_MOD_SYSTEM, "j: %d p: INVALID (0x%x), use 0 \n",j, entry_buf[j].index);
                    return 0; break;
                }
            }
        }
    }

    LOG_INFO(LOG_MOD_SYSTEM, "entry: x partition: NOTFOUND, use 0\n");
    return 0; /* default partition A */
}

/**
 * @fn static int32_t flash_update_partition_info(void)
 * @brief Update the flash partition information
 *
 * @return int32_t - status
 */
static int32_t flash_update_partition_info(void)
{
    uint8_t *part_info = NULL;
    uint32_t *magic_number = NULL;
    flash_image_info_st *image_ctx = &flash_image_info;

    part_info = (uint8_t*)flash_direct_read(image_ctx->flash_attr_A_offset);
    magic_number = (uint32_t*)part_info;
    if(part_info && *magic_number == image_ctx->flash_magic_number) {
        image_ctx->p_flash_attr = (flash_attr_ext_st *)&part_info[image_ctx->flash_attr_offset];
        return 0;
    }

    part_info = (uint8_t*)flash_direct_read(image_ctx->flash_attr_B_offset);
    magic_number = (uint32_t*)part_info;
    if(part_info && *magic_number == image_ctx->flash_magic_number) {
        image_ctx->p_flash_attr = (flash_attr_ext_st *)&part_info[image_ctx->flash_attr_offset];
        return 0;
    }
    LOG_INFO(LOG_MOD_SYSTEM, "Flash magic number not found 0x%08X:0x%08X\n", magic_number, *magic_number);
    return -1;
}

/**
 * @fn int32_t get_flash_partition_info(void)
 * @brief Get the flash partition information
 *
 * @return int32_t - status
 */
int32_t get_flash_partition_info(void)
{
    uint32_t partn_addr = 0;
    uint32_t partn_count = 0;
    flash_image_info_st *image_ctx = &flash_image_info;
    Flash_Partition_Table *pt = NULL;

    /* Get the partition_table/s */
    if (flash_update_partition_info() != 0) {
        LOG_INFO(LOG_MOD_SYSTEM, "Flash partition magic failed\n");
        return -1;
    }

    /* partition A MUST be available */
    if (0xFFFFFFFF != image_ctx->p_flash_attr->Partition_Table_A_Offset && image_ctx->p_flash_attr->Partition_Table_A_Offset != 0) {
        partn_addr =  image_ctx->p_flash_attr->Partition_Table_A_Offset;
        image_ctx->flash_layout[0] = (Flash_Partition_Table *)flash_direct_read(partn_addr);
        partn_count++;
    }

    /* Partition B, may or may not be there */
    if (0xFFFFFFFF != image_ctx->p_flash_attr->Partition_Table_B_Offset && image_ctx->p_flash_attr->Partition_Table_B_Offset != 0) {
        partn_addr =  image_ctx->p_flash_attr->Partition_Table_B_Offset;
        image_ctx->flash_layout[1] = (Flash_Partition_Table *)flash_direct_read(partn_addr);
        partn_count++;
    }

    /* Get the currently indicated partition only if there are more than 1 partitions */
    if (partn_count > 1) {
        image_ctx->curr_partition = get_partition_indicator(image_ctx->p_flash_attr->MCU_Boot_Index_Partition);
    } else {
        /* only 1 partition so current partition is 0*/
        image_ctx->curr_partition = 0;
    }
    return 0;
}

/**
 * @fn static uint32_t get_chunk_name(uint32_t)
 * @brief Get the chunk name based on image id
 *
 * @param image_id - Image ID
 * @return Chunk name
 */
static uint32_t get_chunk_name(uint32_t image_id)
{
    switch (image_id) {
        case IMAGE_ID_UBOOT:
            return IMAGE_CHUNK_ID_BOOTLOADER;
        case IMAGE_ID_OPTEE_CONTAINER_HEADER:
            return IMAGE_CHUNK_ID_TZ_KERNEL;
        case IMAGE_ID_SM:
            return IMAGE_CHUNK_ID_SYSTEM_MANAGER;
        default:
            LOG_INFO(LOG_MOD_SYSTEM, "Invalid image id 0x%X\n", image_id);
            return 0;
    }
}

/**
 * @brief Read image from flash partition
 *
 * @details Reads an image from the specified flash partition using the
 *          image ID to locate the correct image. Validates the image header
 *          and copies the image data to the image buffer.
 *
 * @param partition_idx - Index of the partition to read from (0=A, 1=B)
 * @param image_id - Image ID to identify the specific image
 * @param pImage - Pointer to store the loaded image buffer address
 * @return int32_t - 0 on success, -1 on failure
 */
int32_t flash_read_image_from_partition(uint32_t partition_idx, uint32_t image_id, uint8_t **pImage)
{
    uint32_t offset;
    imager_header_t *img_hdr;
    uint8_t *Image;
    flash_image_info_st *image_ctx = &flash_image_info;

    if (!pImage) {
        return -1;
    }

    if (partition_idx >= MAX_BOOT_PARTITION_NUM) {
        *pImage = NULL;
        return -1;
    }

    if (flash_update_partition_info() != 0) {
        *pImage = NULL;
        return -1;
    }

    if (!image_ctx->p_flash_attr) {
        *pImage = NULL;
        return -1;
    }

    /* Populate A/B layout pointers (do not depend on indicator selection). */
    if (!image_ctx->flash_layout[0] && image_ctx->p_flash_attr->Partition_Table_A_Offset &&
        image_ctx->p_flash_attr->Partition_Table_A_Offset != 0xFFFFFFFF) {
        image_ctx->flash_layout[0] = (Flash_Partition_Table *)flash_direct_read(image_ctx->p_flash_attr->Partition_Table_A_Offset);
    }
    if (!image_ctx->flash_layout[1] && image_ctx->p_flash_attr->Partition_Table_B_Offset &&
        image_ctx->p_flash_attr->Partition_Table_B_Offset != 0xFFFFFFFF) {
        image_ctx->flash_layout[1] = (Flash_Partition_Table *)flash_direct_read(image_ctx->p_flash_attr->Partition_Table_B_Offset);
    }

    if (!image_ctx->flash_layout[partition_idx]) {
        *pImage = NULL;
        return -1;
    }

    offset = 0;
    for (int i = 0; i < image_ctx->p_flash_attr->Partition_enties; i++) {
        if (image_ctx->flash_layout[partition_idx]->pt[i].flash_type == image_id) {
            offset = image_ctx->flash_layout[partition_idx]->pt[i].offset;
            break;
        }
    }
    if (offset == 0) {
        *pImage = NULL;
        return -1;
    }

    img_hdr = (imager_header_t *)flash_direct_read(offset);
    if (!img_hdr) {
        *pImage = NULL;
        return -1;
    }

    if (img_hdr->Image_ID != image_id) {
        *pImage = NULL;
        return -1;
    }

    Image = (uint8_t *)&__img_buff_start;
    memcpy(Image, (uint8_t *)img_hdr, img_hdr->Length);
    *pImage = Image;
    return 0;
}

/**
 * @brief Find cmboot offset in NAND flash
 *
 * @details Searches the NAND partition table to find the offset of the
 *          specified cmboot partition. Reads through multiple blocks to
 *          locate the partition table entry.
 *
 * @param name - Name of the cmboot partition to find
 * @return uint32_t - Offset of the cmboot partition, 0 if not found
 */
static uint32_t nand_find_cmboot_offset(const char *name)
{
    uint8_t buf[PT_SIZE];

    if (!name) {
        return 0;
    }

    geometry_t *geo = NULL;
    flash_device_t *dev = get_flash_device(FLASH_INSTANCE_0);

    if (!dev || !dev->ctx) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Flash device not initialized\n");
        return 0;
    }

    geo = &((flash_ctx_t*)dev->ctx)->geo;

    if (!geo || geo->block_size == 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Invalid flash geometry: block_size is 0 or geometry unavailable\n");
        return 0;
    }

    for (int blk = 0; blk < 8; blk++) {
        uint32_t offset = 0;
        uint32_t block_id = 0;
        uint32_t bad_block_skip_count = 0;
        const uint32_t max_skip_iterations = 10;

        if (geo->page_size == 4096) {
            /* ROM compatibility mode for 4KB page NAND:
             * Each 512KB logical boot slot occupies 1MB (SPI_BOOT_PART_SIZE * 2) of physical flash.
             */
            uint32_t slot_start_physical = geo->block_size + blk * (SPI_BOOT_PART_SIZE * 2);
            uint32_t logical_offset_in_slot = SPI_BOOT_PART_SIZE - SPI_PT_OFFSET;
            uint32_t logical_page_index = logical_offset_in_slot / 2048;
            uint32_t physical_offset_in_slot = logical_page_index * geo->page_size;
            offset = slot_start_physical + physical_offset_in_slot;
        } else {
            /* Standard mode (non-ROM compat):
             * slot_start = block0_size + i * slot_size
             * offset = slot_start + slot_size - PT_OFFSET
             */
            uint32_t slot_size = SPI_BOOT_PART_SIZE;
            offset = geo->block_size + (blk + 1) * slot_size - SPI_PT_OFFSET;
        }

        /* Handle bad blocks in partition table region */
        block_id = offset / geo->block_size;
        while (flash_is_bad_block(FLASH_INSTANCE_0, block_id) && 
               bad_block_skip_count < max_skip_iterations) {
            LOG_INFO(LOG_MOD_SYSTEM, 
                     "Bad block at partition table location block %u, skipping\n", 
                     block_id);
            block_id++;
            offset = block_id * geo->block_size;
            bad_block_skip_count++;
        }

        if (bad_block_skip_count >= max_skip_iterations) {
            LOG_ERROR(LOG_MOD_SYSTEM, 
                      "Too many bad blocks near partition table slot %u\n", blk);
            continue;
        }

        if (flash_nand_read(FLASH_INSTANCE_0, offset, buf, sizeof(buf)) != FLASH_DRIVER_OK) {
            LOG_DEBUG(LOG_MOD_SYSTEM, 
                      "Failed to read partition table at offset 0x%X (slot %u)\n", 
                      offset, blk);
            continue;
        }

        struct version_table_t *bp = (struct version_table_t *)buf;
        if (bp->magic != NAND_MAGIC_NUMBER) {
            LOG_DEBUG(LOG_MOD_SYSTEM, 
                      "Invalid partition table magic at slot %u\n", blk);
            continue;
        }
        if (bp->num_entries > 32) {
            LOG_DEBUG(LOG_MOD_SYSTEM, 
                      "Invalid partition entry count %u at slot %u\n", 
                      bp->num_entries, blk);
            continue;
        }

        for (uint32_t i = 0; i < bp->num_entries; i++) {
            if (strcmp(bp->table[i].name, name) == 0) {
                uint32_t partition_offset = bp->table[i].part1_start_blkind * geo->block_size;
                LOG_DEBUG(LOG_MOD_SYSTEM, 
                          "Found partition '%s' at block %u offset 0x%X\n", 
                          name, bp->table[i].part1_start_blkind, partition_offset);
                return partition_offset;
            }
        }
    }

    return 0;
}

/**
 * @brief Read image from cmboot partition in NAND flash
 *
 * @details Reads an image from the specified cmboot partition in NAND flash.
 *          Parses the cmboot image header and extracts the requested image
 *          chunk based on the image ID.
 *
 * @param cmboot_name - Name of the cmboot partition (e.g., "cmboot_a", "cmboot_b")
 * @param image_id - Image ID to identify the specific image chunk
 * @param pImage - Pointer to store the loaded image buffer address
 * @return int32_t - 0 on success, -1 on failure
 */
int32_t nand_read_image_from_cmboot(const char *cmboot_name, uint32_t image_id, uint8_t **pImage)
{
    uint8_t *dst = NULL;
    uint32_t image_offset = 0;
    uint32_t image_chunk_id = 0;

    if (!pImage) {
        return -1;
    }

    image_offset = nand_find_cmboot_offset(cmboot_name);
    if (image_offset == 0) {
        *pImage = NULL;
        return -1;
    }

    flash_device_t *dev = get_flash_device(FLASH_INSTANCE_0);
    uint32_t adjusted_offset = image_offset;
    uint32_t bad_block_count_at_start = 0;
    
    if (dev && dev->ctx) {
        flash_ctx_t *ctx = (flash_ctx_t *)dev->ctx;
        geometry_t *geo = &ctx->geo;

        if (geo && geo->block_size > 0) {
            /* Actual partition size is 16MB (64 blocks × 256KB/block) for both 2K and 4K NAND
             * The write tool allocates the full partition size for the image region */
            uint32_t partition_size = 0x1000000;  /* 16 MB - actual cmboot partition size */
            uint32_t partition_end = image_offset + partition_size;

            /* Count consecutive bad blocks at partition start */
            for (uint32_t offset = image_offset; offset < partition_end; offset += geo->block_size) {
                uint32_t block_id = offset / geo->block_size;
                if (flash_is_bad_block(FLASH_INSTANCE_0, block_id)) {
                    bad_block_count_at_start++;
                    adjusted_offset += geo->block_size;
                } else {
                    /* Stop counting after first good block */
                    break;
                }
            }

            if (bad_block_count_at_start > 0) {
                LOG_INFO(LOG_MOD_SYSTEM,
                         "Partition %s: %u bad block(s) at start, scanning from 0x%X\n",
                         cmboot_name, bad_block_count_at_start, image_offset);
            }
        }
    }

    uint8_t header[PREPEND_IMAGE_INFO_SIZE + sizeof(struct img_header) + (sizeof(struct chunk_param) * MAX_CHUNK_IMAGE_COUNT)];

    /* If bad blocks found at partition start, scan for valid image header */
    int read_status = -1;
    
    if (bad_block_count_at_start > 0) {
        /* Write tool skipped bad blocks but we don't know where it wrote.
         * Scan forward from partition start until we find valid image header */
        
        flash_device_t *scan_dev = get_flash_device(FLASH_INSTANCE_0);
        if (scan_dev && scan_dev->ctx) {
            flash_ctx_t *scan_ctx = (flash_ctx_t *)scan_dev->ctx;
            geometry_t *scan_geo = &scan_ctx->geo;
            
            if (scan_geo && scan_geo->block_size > 0) {
                /* Actual partition size is 16MB for both 2K and 4K NAND */
                uint32_t partition_size = 0x1000000;  /* 16 MB - actual cmboot partition size */
                uint32_t partition_end = image_offset + partition_size;
                uint32_t scan_offset = image_offset;
                uint32_t blocks_scanned = 0;
                const uint32_t max_scan_blocks = 64;  /* 64 blocks = 16 MB partition */
                uint8_t found_valid_image = 0;
                
                /* Scan through blocks looking for valid image header magic */
                while (scan_offset < partition_end && blocks_scanned < max_scan_blocks) {
                    uint32_t block_id = scan_offset / scan_geo->block_size;
                    
                    /* Skip bad blocks during scan */
                    if (flash_is_bad_block(FLASH_INSTANCE_0, block_id)) {
                        scan_offset += scan_geo->block_size;
                        blocks_scanned++;
                        continue;
                    }
                    
                    /* Try reading from this block */
                    read_status = flash_nand_read(FLASH_INSTANCE_0, scan_offset, header, sizeof(header));
                    
                    if (read_status == FLASH_DRIVER_OK) {
                        struct img_info *img_info = (struct img_info *)header;
                        if (img_info->magic == CMBOOT_IMG_MAGIC) {
                            /* Found valid image! Update image_offset for all subsequent reads */
                            image_offset = scan_offset;
                            found_valid_image = 1;
                            break;
                        }
                    }
                    
                    scan_offset += scan_geo->block_size;
                    blocks_scanned++;
                }
                
                if (!found_valid_image) {
                    /* Scan didn't find valid image */
                    LOG_ERROR(LOG_MOD_SYSTEM, "Partition %s: failed to find valid image after scanning\n",
                             cmboot_name);
                    *pImage = NULL;
                    return -1;
                }
            }
        }
    } else {
        /* No bad blocks, read from original offset */
        read_status = flash_nand_read(FLASH_INSTANCE_0, image_offset, header, sizeof(header));
    }

    if (read_status != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Failed to read image header from partition %s\n", cmboot_name);
        *pImage = NULL;
        return -1;
    }

    struct img_info *img_info = (struct img_info *)header;
    if (img_info->magic != CMBOOT_IMG_MAGIC) {
        *pImage = NULL;
        return -1;
    }

    struct img_header *img_hdr = (struct img_header *)(header + PREPEND_IMAGE_INFO_SIZE);
    image_chunk_id = get_chunk_name(image_id);
    if (image_chunk_id == 0) {
        *pImage = NULL;
        return -1;
    }

    for (uint32_t i = 0; i < img_hdr->chunk_num; i++) {
        const struct chunk_param *c = &img_hdr->chunk[i];
        if (c->id != image_chunk_id) {
            continue;
        }

        dst = (uint8_t *)&__img_buff_start;
        if (flash_nand_read(FLASH_INSTANCE_0,
                            (image_offset + PREPEND_IMAGE_INFO_SIZE + c->offset),
                            dst,
                            c->size) != FLASH_DRIVER_OK) {
            *pImage = NULL;
            return -1;
        }
        break;
    }

    if (!dst) {
        *pImage = NULL;
        return -1;
    }

    *pImage = dst;
    return 0;
}

/**
 * @fn int32_t nand_read_image(uint32_t, uint8_t**)
 * @brief Read image from NAND flash memory
 *
 * @param image_id - Image ID
 * @param pImage - Pointer to image body
 * @return int32_t - status
 */
int32_t nand_read_image(uint32_t image_id,
                        uint8_t **pImage)
{
    uint8_t *dst = NULL;
    struct img_header *img_hdr =  NULL;
    unsigned char *header = NULL;
	struct img_info *img_info;
    imager_header_t *chunk_img_hdr;
    uint32_t image_offset = 0;

    image_offset = get_nand_image_offset(image_id);
    if (image_offset == 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Invalid image offset\n");
        *pImage = NULL;
        return -1;
    }

    size_t header_size = PREPEND_IMAGE_INFO_SIZE + sizeof(struct img_header) + (sizeof(struct chunk_param) * MAX_CHUNK_IMAGE_COUNT);
    header = malloc(header_size);
    if (!header) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Failed to allocate memory for image header\n");
        *pImage = NULL;
        return -1;
    }

    /* 1) Read CMBOOT image header */
    if (flash_nand_read(FLASH_INSTANCE_0,
                        image_offset,
                        header,
                        header_size) != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Failed to read image header\n");
        goto ret;
    }

    img_info = (struct img_info *)header;
    LOG_DEBUG(LOG_MOD_SYSTEM, "Image magic: 0x%X\n", img_info->magic);
    if (img_info->magic != CMBOOT_IMG_MAGIC) {
        LOG_INFO(LOG_MOD_SYSTEM, "ERROR: incorrect magic in image info  0x%08x\n", img_info->magic);
        goto ret;
    }

    img_hdr = (void *)(header + PREPEND_IMAGE_INFO_SIZE);
    for (uint32_t i = 0; i < img_hdr->chunk_num; i++) {
        const struct chunk_param* c = &img_hdr->chunk[i];
        uint32_t image_chunk_id = get_chunk_name(image_id);
        if (c->id == image_chunk_id) {
            dst = (uint8_t *)&__img_buff_start;
            LOG_INFO(LOG_MOD_SYSTEM, "chunk %u image %.4s\n", i, (char *)&c->id);
            flash_nand_read(FLASH_INSTANCE_0,
                        (image_offset + PREPEND_IMAGE_INFO_SIZE + c->offset),
                        dst,
                        c->size);
            chunk_img_hdr = (imager_header_t *)dst;
            LOG_DEBUG(LOG_MOD_SYSTEM, "ImagId:0x%X Length:%d\n", chunk_img_hdr->Image_ID, chunk_img_hdr->Length);
            break;
        }
    }

ret:
    if(header) free(header);

    if (!dst) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Image ID 0x%X not found in image\n", image_id);
        *pImage = NULL;
        return -1;
    }
    LOG_DEBUG(LOG_MOD_SYSTEM, "Image ID 0x%X loaded @ 0x%p\n", image_id, dst);
    *pImage = dst;
    return 0;
}

/**
 * @fn int32_t flash_read_image(uint32_t, uint8_t**)
 * @brief Read image from flash memory
 *
 * @param image_id - Image ID
 * @param pImage - Pointer to image body
 * @return int32_t - status
 */
int32_t flash_read_image(uint32_t image_id, uint8_t **pImage)
{
    uint32_t offset;
    imager_header_t *img_hdr;
    uint8_t *Image;

    offset = get_image_offset(image_id);
    if (offset == 0) {
        LOG_INFO(LOG_MOD_SYSTEM, "Invalid offset\n");
        return -1;
    }

    img_hdr = (imager_header_t *)flash_direct_read(offset);
    if (!img_hdr) {
        LOG_INFO(LOG_MOD_SYSTEM, "flash read failed @ 0x%04X\n", offset);
        *pImage = NULL;
        return -1;
    }

    if (img_hdr->Image_ID != image_id) {
        LOG_INFO(LOG_MOD_SYSTEM, "no valid image, ImageID:%d @ 0x%04X\n", img_hdr->Image_ID, offset);
        *pImage = NULL;
        return -1;
    }

    Image = (uint8_t *)&__img_buff_start;
    memcpy(Image, flash_direct_read(offset), img_hdr->Length);
    *pImage = Image;
    return 0;
}
