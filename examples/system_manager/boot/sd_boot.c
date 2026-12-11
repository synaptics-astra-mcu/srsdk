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
 * @file    sd_boot.c
 *
 * @brief   SD card boot flow for System Manager (post-SYSMGR)
 *
 * @details Initializes SDIO + SD card, parses GPT, then loads/verifies
 *          `bl_a` (U-Boot) and `tzk_a` (OP-TEE/ATF container) similar to the
 *          existing eMMC boot flow, but using SDIO-backed storage reads.
 */
#if CONFIG_MODULE_SDIO_ENABLED
#include <stdint.h>
#include <stdbool.h>
#include <inttypes.h>
#include "FreeRTOS.h"
#include "task.h"
#include "logger.h"
#include "sdio.h"
#include "image_parser.h"
#include "image_header.h"
#include "gpt_parser.h"
#include "gpt.h"
#include "seclib.h"
#include "board.h"

extern uint8_t __preload_buf_start[];
extern uint8_t __img_buff_start[];

/* Global variable for time profiling across functions */
static TickType_t sdio_boot_part_info;
static TickType_t sdio_boot_part_info_end;
static TickType_t sdio_boot_bl_verify;
static TickType_t sdio_boot_bl_verify_end;
static TickType_t sdio_boot_tzk_verify;
static TickType_t sdio_boot_tzk_verify_end;

/* Image buffer capacity guard. */
#ifndef SD_BOOT_IMAGE_BUF_CAP_BYTES
#define SD_BOOT_IMAGE_BUF_CAP_BYTES (16U * 1024U * 1024U)
#endif

/**
 * @brief Initialize SDIO host and SD card for boot
 *
 * @details Initializes the SDIO host controller, configures the host settings,
 *          and initializes the SD card. Sets up the GPT parser to use the
 *          configured SDIO instance for raw reads.
 *
 * @return int32_t 0 on success, -1 on failure
 */
static int32_t sd_boot_sd_card_init(sdio_instance_en inst)
{
    sdio_status_en rc;
    static bool is_inited[SDIO_COUNT];
    uint32_t sd_card_check;
 
    if ((uint32_t)inst >= (uint32_t)SDIO_COUNT) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Invalid SDIO instance=%d\n", inst);
        return -1;
    }
 
    const sdio_config_t host_cfg = {
        .dmaType = CONFIG_SDIO_HOST_DMA_TYPE,
    };

    sdio_card_type_en card_type;
    uint32_t rca;
    sdio_card_capacity_en card_capacity;

    sdio_sd_card_config_t card_cfg = {
#ifdef CONFIG_SDIO_CARD__LOW_VOLTAGE_SIGNALING
        .lowVoltageSignaling = true,
#endif
        .busWidth = CONFIG_SDIO_CARD_BUS_WIDTH,
        .cardType = &card_type,
        .rca = &rca,
        .cardCapacity = &card_capacity,
        .clockSpeed = CONFIG_SDIO_CLOCK,
        .busSpeed = CONFIG_SDIO_SDR50_SPEED,
    };

    if (((uint32_t)inst < (uint32_t)(sizeof(is_inited) / sizeof(is_inited[0]))) &&
        is_inited[(uint32_t)inst]) {
        uint32_t blocks = 0;
        if (sdio_get_block_count(inst, &blocks) == SDIO_OK) {
            (void)gpt_set_sdio_instance((uint32_t)inst);
            return 0;
        }
        is_inited[(uint32_t)inst] = false;
    }

    for (uint32_t attempt = 0; attempt < 3U; attempt++) {
        card_cfg.busSpeed = CONFIG_SDIO_SDR50_SPEED;
        rc = sdio_init(inst);
        if (rc != SDIO_OK) {
            LOG_ERROR(LOG_MOD_SYSTEM, "SDIO init failed inst=%d rc=%d attempt=%" PRIu32 "\n",
                        inst, rc, attempt);
            (void)sdio_deinit(inst);
            vTaskDelay(pdMS_TO_TICKS(20U));
            continue;
        }

        rc = sdio_config(inst, &host_cfg);
        if (rc != SDIO_OK) {
            LOG_ERROR(LOG_MOD_SYSTEM, "SDIO config failed inst=%d rc=%d attempt=%" PRIu32 "\n",
                        inst, rc, attempt);
            (void)sdio_software_reset(inst, SDIO_RESET_ALL);
            (void)sdio_deinit(inst);
            vTaskDelay(pdMS_TO_TICKS(20U));
            continue;
        }

        sd_card_check = (SDIO_PSTATE_REG(SDIO_BASE_ADDR_FROM_ID(inst)) >> 16) & 0x1;
        if (sd_card_check == 0) {
            LOG_WARNING(LOG_MOD_SYSTEM, "SD Card not detected!\n");
            (void)sdio_software_reset(inst, SDIO_RESET_ALL);
            (void)sdio_deinit(inst);
            return -1;
        }

        rc = sdio_sd_card_init(inst, &card_cfg);
        if (rc != SDIO_OK) {
            LOG_WARNING(LOG_MOD_SYSTEM,
                        "SD card SDR50 init failed inst=%d rc=%d, fallback to default speed\n",
                        inst, rc);
 
            card_cfg.busSpeed = SDIO_BUS_SPEED_DEFAULT;
            rc = sdio_sd_card_init(inst, &card_cfg);
        }
        if (rc == SDIO_ERROR_UNUSABLE_CARD){
            LOG_DEBUG(LOG_MOD_SYSTEM, "SD card not detected inst=%d rc=%d attempt=%" PRIu32 "\n",
                        inst, rc, attempt);
            (void)sdio_software_reset(inst, SDIO_RESET_ALL);
            (void)sdio_deinit(inst);
            vTaskDelay(pdMS_TO_TICKS(20U));
            return -1;
        }
 
        if (rc != SDIO_OK) {
            LOG_ERROR(LOG_MOD_SYSTEM, "SD card init failed inst=%d rc=%d attempt=%" PRIu32 "\n",
                      inst, rc, attempt);
            (void)sdio_software_reset(inst, SDIO_RESET_ALL);
            (void)sdio_deinit(inst);
            vTaskDelay(pdMS_TO_TICKS(20U));
            continue;
        }
 
        is_inited[(uint32_t)inst] = true;

        LOG_DEBUG(LOG_MOD_SYSTEM, "SD card: type=%d cap=%d rca=0x%08" PRIX32 "\n",
                  (int)card_type, (int)card_capacity, (uint32_t)rca);

        (void)gpt_set_sdio_instance((uint32_t)inst);
        return 0;
    }

    return -1;
}

/**
 * @brief Load an image from SD card by partition name
 *
 * @details Reads the image header first to get the image size,
 *          then reads the full image from the specified partition
 *          into the image buffer.
 *
 * @param[in]  pt_name   Partition name to load from
 * @param[out] pImage    Pointer to store the loaded image address
 *
 * @return int32_t 0 on success, -1 on failure
 */
static int32_t sd_load_image_by_ptname(const char *pt_name, uint8_t *img_buf, uint8_t **pImage)
{
    imager_header_t *img_hdr = (imager_header_t *)img_buf;
    uint8_t *Image;
    int32_t rc;
    int pt_index;
    struct gpt_ent gpte;
    uint64_t part_blocks;
    uint64_t part_bytes;

    if (!pt_name || !img_buf || !pImage) {
        return -1;
    }

    rc = read_image_by_ptname(pt_name, sizeof(imager_header_t), (unsigned char *)img_hdr);
    if (rc) {
        LOG_ERROR(LOG_MOD_SYSTEM, "SD read hdr failed pt=%s size=%u rc=%d\n",
                  pt_name, (unsigned)sizeof(imager_header_t), (int)rc);
        *pImage = NULL;
        return -1;
    }

    pt_index = find_partition(pt_name);
    if ((pt_index < 0) || (fetch_partition_info(pt_index, &gpte) < 0)) {
        LOG_ERROR(LOG_MOD_SYSTEM, "SD load: partition not found pt=%s\n", pt_name);
        *pImage = NULL;
        return -1;
    }

    if (gpte.ent_lba_end < gpte.ent_lba_start) {
        *pImage = NULL;
        return -1;
    }
    part_blocks = (uint64_t)(gpte.ent_lba_end - gpte.ent_lba_start + 1U);
    if (part_blocks > (UINT64_MAX / (uint64_t)SDIO_BLK_SIZE)) {
        LOG_ERROR(LOG_MOD_SYSTEM, "SD load: partition size overflow pt=%s\n", pt_name);
        *pImage = NULL;
        return -1;
    }
    part_bytes = part_blocks * (uint64_t)SDIO_BLK_SIZE;

    if ((img_hdr->Length < sizeof(imager_header_t)) || ((uint64_t)img_hdr->Length > part_bytes)) {
        LOG_ERROR(LOG_MOD_SYSTEM, "SD load: invalid Length=%" PRIu32 " part_bytes=%" PRIu64 " pt=%s\n",
                  (uint32_t)img_hdr->Length, part_bytes, pt_name);
        *pImage = NULL;
        return -1;
    }
    if ((uint64_t)img_hdr->Length > (uint64_t)SD_BOOT_IMAGE_BUF_CAP_BYTES) {
        LOG_ERROR(LOG_MOD_SYSTEM, "SD load: image length exceeds buffer cap len=%" PRIu32 " cap=%" PRIu32 " pt=%s\n",
                  (uint32_t)img_hdr->Length, (uint32_t)SD_BOOT_IMAGE_BUF_CAP_BYTES, pt_name);
        *pImage = NULL;
        return -1;
    }

    Image = img_buf;
    if (img_hdr->Length > sizeof(imager_header_t)) {
        uint32_t remaining = img_hdr->Length - (uint32_t)sizeof(imager_header_t);
        rc = read_image_from_offset(&gpte, (uint32_t)sizeof(imager_header_t), remaining,
                                    (unsigned char *)&Image[sizeof(imager_header_t)]);
        if (rc) {
            LOG_ERROR(LOG_MOD_SYSTEM, "SD read failed pt=%s remaining=%" PRIu32 " rc=%d\n",
                      pt_name, remaining, rc);
            *pImage = NULL;
            return -1;
        }
    }

    *pImage = Image;
    return 0;
}

/**
 * @brief Verify a partition image from SD card
 *
 * @details Loads an image from the specified partition, verifies the
 *          Image_ID matches the expected value, and performs secure
 *          image verification using the security library.
 *
 * @param[in] pt_name       Partition name to verify
 * @param[in] image_id      Expected Image_ID value
 * @param[in] image_offset  Offset to the start of the image data for verification
 *
 * @return int32_t 0 on success, -1 on failure
 */
static int32_t sd_verify_partition_image(const char *pt_name, uint32_t image_id, uint32_t image_offset)
{
    uint8_t *pImage = NULL;
    int32_t rc;
    psa_status_t psa_status;
    const imager_header_t *hdr;

    rc = sd_load_image_by_ptname(pt_name, (uint8_t *)__img_buff_start, &pImage);
    if (rc) {
        LOG_ERROR(LOG_MOD_SYSTEM, "SD load image failed pt=%s rc=%d\n", pt_name, rc);
        return rc;
    }

    hdr = (const imager_header_t *)pImage;
    if ((hdr->Length < sizeof(imager_header_t)) || (image_offset >= hdr->Length)) {
        LOG_ERROR(LOG_MOD_SYSTEM, "SD %s: invalid length=%" PRIu32 " image_offset=%" PRIu32 "\n",
                  pt_name, (uint32_t)hdr->Length, (uint32_t)image_offset);
        return -1;
    }

    if (hdr->Image_ID != image_id) {
        LOG_ERROR(LOG_MOD_SYSTEM,
                  "SD %s: unexpected Image_ID=0x%08" PRIX32 " expected=0x%08" PRIX32
                  " len=%" PRIu32 " dest=0x%08" PRIX32 " entry=0x%08" PRIX32 "\n",
                  pt_name,
                  (uint32_t)hdr->Image_ID, (uint32_t)image_id,
                  (uint32_t)hdr->Length,
                  (uint32_t)hdr->Destination_address,
                  (uint32_t)hdr->image_entry_point);
        return -1;
    }

    LOG_INFO(LOG_MOD_SYSTEM, "Loading %s\n", pt_name);

    if (image_id == IMAGE_ID_OPTEE_CONTAINER_HEADER) {
        sdio_boot_tzk_verify_end = xTaskGetTickCount();
        LOG_DEBUG(LOG_MOD_SYSTEM, "Time to reach %s = %lu msec\n", "TZK verification stage", 
                (uint32_t)pdTICKS_TO_MS(sdio_boot_tzk_verify_end - sdio_boot_tzk_verify));
    }

    psa_status = sec_lib_verify_sw_image(image_id, SSCHEME_SHA512_ECDSA_P521,
                                         (uint8_t *)pImage, (uint8_t *)&pImage[image_offset]);
    if (psa_status) {
        LOG_ERROR(LOG_MOD_SYSTEM, "%s image verify failed psa_status: %d\n", pt_name, psa_status);
        return -1;
    }
    return 0;
}

/**
 * @brief Execute SD card boot flow to load and verify boot images
 *
 * @details Initializes the SDIO host and SD card, parses the GPT partition
 *          table, and loads/verifies the required boot images (U-Boot and
 *          OP-TEE) from the SD card. This function performs the complete
 *          SD boot sequence similar to eMMC boot but using SDIO storage.
 *
 *          The boot flow includes:
 *          - SDIO and SD card initialization
 *          - GPT partition table parsing
 *          - Verification of BL_A (U-Boot) partition
 *          - Verification of TZK_A (OP-TEE container) partition
 *
 * @return int32_t 0 on success, negative value on failure
 */
int32_t sd_boot_flow(void)
{
    int32_t rc;
    const sdio_instance_en inst = sd_boot_select_instance();
    image_parser_boot_slot_t slot_sel = IMAGE_PARSER_BOOT_SLOT_INVALID;
    int32_t ab_rc;

    LOG_INFO(LOG_MOD_SYSTEM, "SD: Boot A55\n");

    rc = sd_boot_sd_card_init(inst);
    if (rc) {
        LOG_DEBUG(LOG_MOD_SYSTEM, "SD boot: card init failed\n");
        goto out_fail;
    }

    rc = gpt_select_blockdev(GPT_BLOCKDEV_SDIO);
    if (rc) {
        LOG_ERROR(LOG_MOD_SYSTEM, "SD boot: failed to select SDIO blockdev for GPT\n");
        goto out_fail;
    }

    /* Start time profiling for fetching partition info */
    sdio_boot_part_info = xTaskGetTickCount();
    
    /* Buffer size must be >= 0x6800, and the buffer should be 512-byte aligned for DMA. */
    rc = get_partition_info((void *)__preload_buf_start);
    if (rc) {
        LOG_ERROR(LOG_MOD_SYSTEM, "SD boot: GPT parse failed\n");
        goto out_fail;
    }

    sdio_boot_part_info_end = xTaskGetTickCount();
    LOG_DEBUG(LOG_MOD_SYSTEM, "Time for %s = %lu msec\n", "fetching partition info",
             (unsigned long)pdTICKS_TO_MS(sdio_boot_part_info_end - sdio_boot_part_info));

    /* LOG_INFO(LOG_MOD_SYSTEM, "SD boot: GPT table dump\n");
    dump_gpt_table(); */

    ab_rc = image_parser_get_boot_slot_from_misc(&slot_sel);
    if (ab_rc != 0) {
        LOG_DEBUG(LOG_MOD_SYSTEM,
                    "A/B: invalid misc metadata; init default slot A\n");

        ab_rc = image_parser_init_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_A);
        if (ab_rc == 0) {
            slot_sel = IMAGE_PARSER_BOOT_SLOT_A;
        } else {
            ab_rc = image_parser_get_boot_slot_from_misc(&slot_sel);
            if (ab_rc != 0) {
                LOG_DEBUG(LOG_MOD_SYSTEM,
                            "A/B: invalid misc metadata, init slot B\n");
                ab_rc = image_parser_init_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_B);
                if (ab_rc == 0) {
                    slot_sel = IMAGE_PARSER_BOOT_SLOT_B;
                } else {
                    slot_sel = IMAGE_PARSER_BOOT_SLOT_INVALID;
                }
            }
        }
    }

    if (slot_sel == IMAGE_PARSER_BOOT_SLOT_INVALID) {
        LOG_DEBUG(LOG_MOD_SYSTEM,
                    "A/B: no bootable slots found\n");
        goto out_fail;
    }

    /* Start time profiling for verifying BL image */
    sdio_boot_bl_verify = xTaskGetTickCount();

    if (slot_sel == IMAGE_PARSER_BOOT_SLOT_B) {
        LOG_DEBUG(LOG_MOD_SYSTEM, "A/B: selected slot B from misc; trying B then A\n");

        rc = sd_verify_partition_image(BL_B_NAME, IMAGE_ID_UBOOT, sizeof(uboot_image_t));
        if (rc) {
            LOG_ERROR(LOG_MOD_SYSTEM, "SD boot: failed to load %s image rc %d\n", BL_B_NAME, rc);
            (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_B);
            rc = sd_verify_partition_image(BL_A_NAME, IMAGE_ID_UBOOT, sizeof(uboot_image_t));
            if (rc) {
                LOG_ERROR(LOG_MOD_SYSTEM, "SD boot: failed to load %s image rc %d\n", BL_A_NAME, rc);
                (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_A);
                goto out_fail;
            }
        }

        sdio_boot_bl_verify_end = xTaskGetTickCount();
        LOG_DEBUG(LOG_MOD_SYSTEM, "Time for %s = %lu msec\n", "verifying BL image",
                 (unsigned long)pdTICKS_TO_MS(sdio_boot_bl_verify_end - sdio_boot_bl_verify));

        /* Start time profiling for verifying TZK image */
        sdio_boot_tzk_verify = xTaskGetTickCount();

        rc = sd_verify_partition_image(TZK_B_NAME, IMAGE_ID_OPTEE_CONTAINER_HEADER, sizeof(image_info_header_t));
        if (rc) {
            LOG_ERROR(LOG_MOD_SYSTEM, "SD boot: failed to load %s image rc %d\n", TZK_B_NAME, rc);
            (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_B);
            rc = sd_verify_partition_image(TZK_A_NAME, IMAGE_ID_OPTEE_CONTAINER_HEADER, sizeof(image_info_header_t));
            if (rc) {
                LOG_ERROR(LOG_MOD_SYSTEM, "SD boot: failed to load %s image rc %d\n", TZK_A_NAME, rc);
                (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_A);
                goto out_fail;
            }
        }
    } else {
        LOG_DEBUG(LOG_MOD_SYSTEM, "A/B: selected slot A (or default); trying A then B\n");

        rc = sd_verify_partition_image(BL_A_NAME, IMAGE_ID_UBOOT, sizeof(uboot_image_t));
        if (rc) {
            LOG_ERROR(LOG_MOD_SYSTEM, "SD boot: failed to load %s image rc %d\n", BL_A_NAME, rc);
            (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_A);
            rc = sd_verify_partition_image(BL_B_NAME, IMAGE_ID_UBOOT, sizeof(uboot_image_t));
            if (rc) {
                LOG_ERROR(LOG_MOD_SYSTEM, "SD boot: failed to load %s image rc %d\n", BL_B_NAME, rc);
                (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_B);
                goto out_fail;
            }
        }

        sdio_boot_bl_verify_end = xTaskGetTickCount();
        LOG_DEBUG(LOG_MOD_SYSTEM, "Time for %s = %lu msec\n", "verifying BL image",
                 (unsigned long)pdTICKS_TO_MS(sdio_boot_bl_verify_end - sdio_boot_bl_verify));

        /* Start time profiling for verifying TZK image */
        sdio_boot_tzk_verify = xTaskGetTickCount();

        rc = sd_verify_partition_image(TZK_A_NAME, IMAGE_ID_OPTEE_CONTAINER_HEADER, sizeof(image_info_header_t));
        if (rc) {
            LOG_ERROR(LOG_MOD_SYSTEM, "SD boot: failed to load %s image rc %d\n", TZK_A_NAME, rc);
            (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_A);
            rc = sd_verify_partition_image(TZK_B_NAME, IMAGE_ID_OPTEE_CONTAINER_HEADER, sizeof(image_info_header_t));
            if (rc) {
                LOG_ERROR(LOG_MOD_SYSTEM, "SD boot: failed to load %s image rc %d\n", TZK_B_NAME, rc);
                (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_B);
                goto out_fail;
            }
        }
    }

    return 0;

out_fail:
    (void)sdio_deinit(inst);
    return -1;
}
#endif /* CONFIG_MODULE_SDIO_ENABLED */
