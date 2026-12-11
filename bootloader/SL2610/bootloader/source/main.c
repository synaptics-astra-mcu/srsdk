/**
* SPDX-License-Identifier: Apache-2.0
*
* Copyright 2025 Synaptics Incorporated
*
* Licensed under the Apache License, Version 2.0 (the "License");
* you may not use this file except in compliance with the License.
* You may obtain a copy of the License at
*
* http://www.apache.org/licenses/LICENSE-2.0
*
* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an "AS IS" BASIS,
* WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.
*/

/**
 * @file main.c
 *
 * @brief This file contains the Bootloader main implementation
 *
 * @details Implementation of a basic power-up sequence of busses, PLL,
 *             clock setting and boot procedures from Flash memory or External
 *             Host.
 */

/* ****************************** Include files *********************************/
#include <stdbool.h>
#include "syna_device.h"
#include "global.h"
#include "dev_xspi.h"
#include "dhl_lib.h"
#include "emmc.h"
#include "utils.h"
#include "mpu.h"
#include "seclib.h"
#include "image_parser.h"
#include "gpt_parser.h"
#include "logger.h"
#include "soc.h"
#include "board.h"
#include "hw_init.h"
#include "clk.h"
#include "secure_definition.h"
#include "usb.h"
#include "irq.h"
#include "flash.h"
#if CONFIG_MODULE_SDIO_ENABLED
#include "sdio.h"
#endif
#include "image_header.h"

#if !defined(__ARMCC_VERSION)
    __attribute__((cmse_nonsecure_entry))
    void dummy_veneer(void) {
    }
#endif

/*----------------------------------------------------------------------------
Variable Definitions
*---------------------------------------------------------------------------*/
#define SYNC0                   0x5B
#define SYNC1                   0x5A
#define SERVICE_ID              0x33
#define SERVICE_READ_VERSION    0x0A
#define SERVICE_DOWNLOAD_IMAGE  0x12
#define SERVICE_RUN_IMAGE       0x0B
#define OPCODE_INVALID          0xFF

#define FW_VERSION       0x00010005
#define IMAGE_ID_VALUE   0x00000001

/* Image buffer capacity guard. */
#ifndef SD_BOOT_IMAGE_BUF_CAP_BYTES
#define SD_BOOT_IMAGE_BUF_CAP_BYTES (16U * 1024U * 1024U)
#endif

/*CONFIG_MODULE_DHL_DDR_ENABLED must be enabled to use this preload buffer address*/
extern int __preload_buf_start;
extern int __img_buff_start;
extern int __preload_buf_end;
extern int __img_buff_end;

/* Return codes in response (4-byte LE) */
enum {
    RC_SUCCESS             = 0x00000000,
    RC_FAILURE             = 0x00000001,
    RC_INVALID_HEADER      = 0x00000002,
    RC_MEMORY_OUT_OF_RANGE = 0x00000003,
    RC_RX_INCOMPLETE       = 0x00000004,
    RC_VERIFY_FAILED       = 0x00000005,
    RC_LOAD_ON_MEM_FAILED  = 0x00000006,
    RC_INVALID_OPCODE      = 0x00000007,
};

static volatile uint32_t g_sm_entry_point = 0;
static volatile uint8_t g_sm_ready = 0;

static volatile uint8_t g_verify_pending = 0;
static volatile uint8_t g_copy_pending = 0;

static imager_header_t *g_img_hdr_ptr = NULL;
static uint8_t *g_image_ptr = NULL;

typedef struct __attribute__((packed)) {
    uint8_t  sync1;
    uint8_t  sync2;
    uint8_t  service;
    uint8_t  opcode;
    uint32_t placeholder;
    uint32_t num_words1;
    uint32_t num_words2;
    uint32_t im_addr;
    uint32_t img_type;
    uint32_t flags;
    uint32_t reserved;
} boot_hdr32_t;

/*----------------------------------------------------------------------------
 Function Prototypes
 *---------------------------------------------------------------------------*/
static void p_boot_from_flash_handler(boot_src_t boot_src);
static void p_boot_from_emmc_handler(void);
static void p_run_img(uint32_t u32_addr);
uint32_t usb_download_handler(boot_hdr32_t* hdr, uint8_t* buf, uint32_t rx_len);
static void send_boot_response(uint8_t opcode, uint32_t rc);

/**
 * @brief Branch execution to the specified address
 *
 * @details Creates a function pointer to the target address and calls it to
 *          transfer execution control. This is typically used to jump to the
 *          loaded image entry point after successful image loading and verification.
 *
 * @param u32_addr Target address to jump to (image entry point)
 *
 * @note This function does not return as it transfers control to the target image
 * @warning Ensure the target address contains valid executable code before calling
 */
static void p_run_img(uint32_t u32_addr)
{
    void (*pmain)(void);                 /* declare pmain var as a function pointer to a int(void) function */
    pmain = (void (*)(void)) u32_addr;  /* load the target address in pmain and cast it to the func ptr type */
    pmain();                            /* call the code pointed by pmain */
}

/**
 * @brief Fetch image from eMMC partition
 *
 * @details Reads an image from the specified eMMC partition. First reads the
 *          image header to validate the image ID and get the image length,
 *          then reads the complete image into the buffer.
 *
 * @param pt_name Name of the partition to read from
 * @param pImage Pointer to store the image buffer address
 *
 * @note Sets *pImage to NULL if image reading fails or image is invalid
 * @note Uses XIP base address for direct memory access to flash
 */
static void emmc_fetch_image(const char *pt_name, uint8_t **pImage)
{
    uint32_t rc;
    imager_header_t *img_hdr = (void *)&__img_buff_start;
    uint8_t *Image;

    rc = read_image_by_ptname(pt_name, sizeof(imager_header_t), (void*)img_hdr);
    if (rc) {
        LOG_ERROR(LOG_MOD_SYSTEM, "EMMC read hdr failed to read %d bytes ret:%d\n", img_hdr->Length, rc);
        *pImage = NULL;
        return;
    }

    if (img_hdr->Image_ID != IMAGE_ID_SM) {
        LOG_ERROR(LOG_MOD_SYSTEM, "No valid image from eMMC device ImageID:%d\n", img_hdr->Image_ID);
        *pImage = NULL;
        return;
    }

    //LOG_INFO(LOG_MOD_SYSTEM, "ImagId:%x Length:%x\n", img_hdr->Image_ID, img_hdr->Length);
    Image = (uint8_t *)&__img_buff_start;
    rc = read_image_by_ptname(pt_name, img_hdr->Length, (void*)Image);
    if (rc) {
        LOG_ERROR(LOG_MOD_SYSTEM, "EMMC read failed to read %d bytes ret:%d\n", img_hdr->Length, rc);
        *pImage = NULL;
        return;
    }
    *pImage = Image;
}

/**
 * @brief Boot from specific eMMC partition
 *
 * @details Attempts to load and verify SM (System Manager) image from the specified
 *          eMMC partition. Includes security verification if security library is enabled.
 *
 * @param sm_fw_name Name of the eMMC partition to boot from (e.g., SM_FW_A_NAME, SM_FW_B_NAME)
 * @return int32_t - 0 on success, -1 on failure
 *
 * @note This function handles booting from a single specified partition
 */
static int32_t p_boot_from_emmc_partition(const char *sm_fw_name)
{
    uint8_t *pImage = NULL;
    uint32_t image_pos = sizeof(imager_header_t);
    imager_header_t *img_hdr = NULL;
    int32_t status;
    int32_t rc;

    pImage = NULL;

    LOG_DEBUG(LOG_MOD_SYSTEM, "Trying SM image from eMMC partition: %s\n", sm_fw_name);
    emmc_fetch_image(sm_fw_name, &pImage);
    if (pImage == NULL) {
        return -1;
    }

    img_hdr = (imager_header_t*) &pImage[0];
    if (img_hdr->Length < image_pos) {
        LOG_INFO(LOG_MOD_SYSTEM, "%s image length is too short: 0x%X\n", sm_fw_name, img_hdr->Length);
        return -1;
    }

    status = sec_lib_verify_sw_image(IMAGE_ID_SM, SSCHEME_SHA512_ECDSA_P521, (uint8_t*)pImage, (uint8_t*)&pImage[image_pos]);
    if (status) {
        LOG_ERROR(LOG_MOD_SYSTEM, "%s image verification failed status: %d\n", sm_fw_name, status);
        return -1;
    }

    LOG_INFO(LOG_MOD_SYSTEM, "SM image verified\n");
    rc = load_image_on_memory((void*)img_hdr->Destination_address, img_hdr->Length - image_pos);
    if (!rc && img_hdr->image_entry_point != 0) {
        p_run_img(img_hdr->image_entry_point); /* Jump to the loaded SM image */
        return 0;
    }

    LOG_INFO(LOG_MOD_SYSTEM, "Failed to load %s image from eMMC, rc:%d entry:0x%08X\n",
             sm_fw_name, rc, img_hdr->image_entry_point);
    return -1;
}

/**
 * @brief Handle boot process from eMMC storage
 *
 * @details Initializes eMMC device, reads GPT partition table, and attempts to
 *          load and verify SM (System Manager) images. Tries SM_A partition first,
 *          then falls back to SM_B partition if SM_A fails. Includes security
 *          verification if security library is enabled.
 *
 * @note This function handles the complete eMMC boot flow including device
 *       initialization, partition switching, image verification, and execution.
 */
static void p_boot_from_emmc_handler(void)
{
    int32_t rc;
    int32_t ret;
    image_parser_boot_slot_t slot_sel = IMAGE_PARSER_BOOT_SLOT_INVALID;
    int32_t ab_rc;

    rc = emmc_init(EMMC_INSTANCE_0);
    if (rc) {
        LOG_INFO(LOG_MOD_SYSTEM, "EMMC init failed RC = %d\n", rc);
        return;
    }

    /* Switch to eMMC user partition */
    rc = emmc_switch_part(EMMC_INSTANCE_0, 0);
    if (rc) {
        LOG_INFO(LOG_MOD_SYSTEM, "EMMC switch partition failed: ret:%d\n", rc);
        return;
    }

    /* Buffer size must larger than 0x6800 */
    /* The gpt buff address should be 64byte align for DMA transfer */
    ret = get_partition_info((void *)&__preload_buf_start);
    if(ret) {
        LOG_INFO(LOG_MOD_SYSTEM, "get gpt error!, unable to jump to SM!\n");
        return;
    } else {
        /* dump_gpt_table(); */
    }

    ab_rc = image_parser_get_boot_slot_from_misc(&slot_sel);
    if (ab_rc != 0) {
        LOG_WARNING(LOG_MOD_SYSTEM,
                    "A/B: invalid misc metadata; init default slot A\n");

        ab_rc = image_parser_init_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_A);
        if (ab_rc == 0) {
            slot_sel = IMAGE_PARSER_BOOT_SLOT_A;
        } else {
            ab_rc = image_parser_get_boot_slot_from_misc(&slot_sel);
            if (ab_rc != 0) {
                LOG_WARNING(LOG_MOD_SYSTEM,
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
        LOG_WARNING(LOG_MOD_SYSTEM,
                    "A/B: no bootable slots found\n");
        return;
    }

    if (slot_sel == IMAGE_PARSER_BOOT_SLOT_B) {
        LOG_DEBUG(LOG_MOD_SYSTEM, "A/B: selected slot B from misc; trying B then A\n");
        if (p_boot_from_emmc_partition(SM_FW_B_NAME) == 0) {
            return;
        }
        (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_B);
        LOG_WARNING(LOG_MOD_SYSTEM, "Boot from partition B failed. Trying partition A\n");
        if (p_boot_from_emmc_partition(SM_FW_A_NAME) == 0) {
            return;
        }
        (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_A);
    } else {
        LOG_DEBUG(LOG_MOD_SYSTEM, "A/B: selected slot A (or default); trying A then B\n");
        if (p_boot_from_emmc_partition(SM_FW_A_NAME) == 0) {
            return;
        }
        (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_A);
        LOG_WARNING(LOG_MOD_SYSTEM, "Boot from partition A failed. Trying partition B\n");
        if (p_boot_from_emmc_partition(SM_FW_B_NAME) == 0) {
            return;
        }
        (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_B);
    }

    LOG_INFO(LOG_MOD_SYSTEM, "No bootable SM image found on eMMC \n");
}

/**
 * @brief Boot from specific XSPI partition
 *
 * @details Attempts to load and verify SM (System Manager) image from the specified
 *          XSPI flash partition. Uses XIP (Execute In Place) for efficient flash access.
 *
 * @param boot_src Boot source type (BOOT_SRC_SPI_NOR or BOOT_SRC_SPI_NAND)
 * @param partition_idx Partition index (0 for A, 1 for B)
 * @param cmboot_name Partition name for NAND ("cmboot_a" or "cmboot_b")
 * @return int32_t - 0 on success, -1 on failure
 *
 * @note This function handles booting from a single specified partition
 */
static int32_t p_boot_from_xspi_partition(boot_src_t boot_src, uint32_t partition_idx, const char *cmboot_name)
{
    uint8_t *pImage = NULL;
    uint32_t image_pos = sizeof(imager_header_t);
    imager_header_t *img_hdr = NULL;
    int32_t status;
    int32_t rc;

    pImage = NULL;

    /* Check for SM image */
    if (boot_src == BOOT_SRC_SPI_NOR) {
        LOG_DEBUG(LOG_MOD_SYSTEM, "Trying SM image from NOR partition index: %u\n", partition_idx);
        rc = (flash_read_image_from_partition(partition_idx, IMAGE_ID_SM, &pImage) == 0 && pImage != NULL);
    } else {
        LOG_DEBUG(LOG_MOD_SYSTEM, "Trying SM image from NAND cmboot: %s\n", cmboot_name);
        rc = (nand_read_image_from_cmboot(cmboot_name, IMAGE_ID_SM, &pImage) == 0 && pImage != NULL);
    }

    if (rc != 1) {
        return -1;
    }

    img_hdr = (imager_header_t*) &pImage[0];
    LOG_DEBUG(LOG_MOD_SYSTEM, "ImagId:%x Length:%x\n", img_hdr->Image_ID, img_hdr->Length);
    if (img_hdr->Image_ID != IMAGE_ID_SM) {
        LOG_ERROR(LOG_MOD_SYSTEM, "No valid SM image from XSPI Flash device ImageID:%X\n", img_hdr->Image_ID);
        return -1;
    }

    status = sec_lib_verify_sw_image(IMAGE_ID_SM, SSCHEME_SHA512_ECDSA_P521, (uint8_t*)pImage, (uint8_t*)&pImage[image_pos]);
    if (status) {
        LOG_ERROR(LOG_MOD_SYSTEM, "SM image verification failed status: %d\n", status);
        return -1;
    }

    LOG_INFO(LOG_MOD_SYSTEM, "SM image verified\n");
    rc = load_image_on_memory((const uint8_t *)img_hdr->Destination_address, img_hdr->Length - image_pos);
    if (!rc && img_hdr->image_entry_point != 0) {
        p_run_img(img_hdr->image_entry_point);
        return 0;
    }

    LOG_ERROR(LOG_MOD_SYSTEM, "Failed to load SM image from XSPI Flash, rc:%d entry:0x%08X\n",
              rc, img_hdr->image_entry_point);
    return -1;
}

/**
 * @brief Handle boot process from XSPI flash memory
 *
 * @details Initializes XSPI flash device and attempts to load SM images using
 *          direct read access. Tries SM_A image first, then falls back to SM_B
 *          image if SM_A is not available or fails to load.
 *
 * @note This function uses XIP (Execute In Place) for efficient flash access
 *       without copying data to RAM first.
 */
static void p_boot_from_flash_handler(boot_src_t boot_src)
{
    int32_t rc;

    rc = dev_xspi_open((void*)boot_src);
    if (rc) {
        LOG_ERROR(LOG_MOD_SYSTEM, "XSPI Flash init failed RC = %d\n", rc);
        return;
    }

    /* Try partition A (index 0) first */
    if (p_boot_from_xspi_partition(boot_src, 0, "cmboot_a") == 0) {
        return; /* Success, partition A booted successfully */
    }

    /* Try partition B (index 1) only if partition A failed */
    LOG_WARNING(LOG_MOD_SYSTEM,"Boot from partition A failed. Trying partition B\n");
    p_boot_from_xspi_partition(boot_src, 1, "cmboot_b");

    LOG_ERROR(LOG_MOD_SYSTEM, "No bootable SM image found on XSPI flash\n");
}

#if CONFIG_MODULE_SDIO_ENABLED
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
            LOG_INFO(LOG_MOD_SYSTEM, "SD boot: SDIO already initialized\n");
            return 0;
        }
        is_inited[(uint32_t)inst] = false;
    }

    for (uint32_t attempt = 0; attempt < 3U; attempt++) {
        LOG_DEBUG(LOG_MOD_SYSTEM, "SD boot: SDIO init attempt=%d\n", (int)attempt);
        card_cfg.busSpeed = CONFIG_SDIO_SDR50_SPEED;
        rc = sdio_init(inst);
        if (rc != SDIO_OK) {
            LOG_ERROR(LOG_MOD_SYSTEM, "SDIO init failed inst=%d rc=%d attempt=%d\n",
                        inst, rc, attempt);
            (void)sdio_deinit(inst);
            continue;
        }

        rc = sdio_config(inst, &host_cfg);
        if (rc != SDIO_OK) {
            LOG_ERROR(LOG_MOD_SYSTEM, "SDIO config failed inst=%d rc=%d attempt=%d\n",
                        inst, rc, attempt);
            (void)sdio_software_reset(inst, SDIO_RESET_ALL);
            (void)sdio_deinit(inst);
            continue;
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
            LOG_DEBUG(LOG_MOD_SYSTEM, "SD card not detected inst=%d rc=%d attempt=%d\n",
                        inst, rc, attempt);
            (void)sdio_software_reset(inst, SDIO_RESET_ALL);
            (void)sdio_deinit(inst);
            return -1;
        }

        if (rc != SDIO_OK) {
            LOG_ERROR(LOG_MOD_SYSTEM, "SD card init failed inst=%d rc=%d attempt=%d\n",
                      inst, rc, attempt);
            (void)sdio_software_reset(inst, SDIO_RESET_ALL);
            (void)sdio_deinit(inst);
            continue;
        }

        is_inited[(uint32_t)inst] = true;

        LOG_DEBUG(LOG_MOD_SYSTEM, "SD card: type=%d cap=%d rca=0x%08d\n",
                  (int)card_type, (int)card_capacity, (uint32_t)rca);

        (void)gpt_set_sdio_instance((uint32_t)inst);
        return 0;
    }

    return -1;
}
#endif /* CONFIG_MODULE_SDIO_ENABLED */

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
        LOG_ERROR(LOG_MOD_SYSTEM, "SD load: invalid Length=%d part_bytes=%ld pt=%s\n",
                  (uint32_t)img_hdr->Length, part_bytes, pt_name);
        *pImage = NULL;
        return -1;
    }
    if ((uint64_t)img_hdr->Length > (uint64_t)SD_BOOT_IMAGE_BUF_CAP_BYTES) {
        LOG_ERROR(LOG_MOD_SYSTEM, "SD load: image length exceeds buffer cap len=%d cap=%d pt=%s\n",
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
            LOG_ERROR(LOG_MOD_SYSTEM, "SD read failed pt=%s remaining=%d rc=%d\n",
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
        LOG_ERROR(LOG_MOD_SYSTEM, "SD %s: invalid length=%d image_offset=%d\n",
                  pt_name, (uint32_t)hdr->Length, (uint32_t)image_offset);
        return -1;
    }

    if (hdr->Image_ID != image_id) {
        LOG_ERROR(LOG_MOD_SYSTEM,
                  "SD %s: unexpected Image_ID=0x%08d expected=0x%08d"
                  " len=%d dest=0x%08d entry=0x%08d\n",
                  pt_name,
                  (uint32_t)hdr->Image_ID, (uint32_t)image_id,
                  (uint32_t)hdr->Length,
                  (uint32_t)hdr->Destination_address,
                  (uint32_t)hdr->image_entry_point);
        return -1;
    }

    psa_status = sec_lib_verify_sw_image(image_id, SSCHEME_SHA512_ECDSA_P521,
                                         (uint8_t *)pImage, (uint8_t *)&pImage[image_offset]);
    if (psa_status) {
        LOG_ERROR(LOG_MOD_SYSTEM, "%s image verify failed psa_status: %d\n", pt_name, psa_status);
        return -1;
    }
    return 0;
}

#if CONFIG_MODULE_SDIO_ENABLED
static int32_t p_boot_from_sd_partition(const char *sm_fw_name)
{
    int32_t rc;
    uint8_t *pImage = NULL;
    const imager_header_t *img_hdr = NULL;
    const uint32_t image_pos = (uint32_t)sizeof(imager_header_t);
    uint32_t sm_entry = 0U;
    int32_t status;

    if (!sm_fw_name) {
        return -1;
    }

    LOG_DEBUG(LOG_MOD_SYSTEM, "Trying SM image from SD partition: %s\n", sm_fw_name);
    rc = sd_load_image_by_ptname(sm_fw_name, (uint8_t *)__img_buff_start, &pImage);
    if (rc || (pImage == NULL)) {
        return -1;
    }

    img_hdr = (const imager_header_t *)pImage;
    if ((img_hdr->Length < image_pos) || (img_hdr->image_entry_point == 0U)) {
        LOG_ERROR(LOG_MOD_SYSTEM, "SD boot: invalid SM header pt=%s len=%d entry=0x%08x\n",
                  sm_fw_name, (uint32_t)img_hdr->Length, (uint32_t)img_hdr->image_entry_point);
        return -1;
    }
    if (img_hdr->Image_ID != IMAGE_ID_SM) {
        LOG_ERROR(LOG_MOD_SYSTEM, "SD boot: unexpected Image_ID pt=%s Image_ID=0x%08x expected=0x%08x\n",
                  sm_fw_name, (uint32_t)img_hdr->Image_ID, (uint32_t)IMAGE_ID_SM);
        return -1;
    }

    sm_entry = img_hdr->image_entry_point;

    status = sec_lib_verify_sw_image(IMAGE_ID_SM, SSCHEME_SHA512_ECDSA_P521,
                                     (uint8_t *)pImage, (uint8_t *)&pImage[image_pos]);
    if (status) {
        LOG_ERROR(LOG_MOD_SYSTEM, "SD boot: %s image verification failed status=%d\n", sm_fw_name, status);
        return -1;
    }

    rc = load_image_on_memory((const uint8_t *)img_hdr->Destination_address, img_hdr->Length - image_pos);
    if (rc) {
        LOG_ERROR(LOG_MOD_SYSTEM, "SD boot: load %s image failed rc=%d\n", sm_fw_name, rc);
        return -1;
    }

    p_run_img(sm_entry);
    return 0;
}

/**
 * @brief Handle boot process from SD Card
 *
 * @details Initializes SDIO + SD card, reads GPT partition table, loads and
 *          verifies the System Manager (SM) image from `sysmgr_a` (fallback:
 *          `sysmgr_b`), then loads it into memory and jumps to the SM entry.
 */
static int p_boot_from_sd_handler(void)
{
    int32_t rc;
    const sdio_instance_en inst = sd_boot_select_instance();
    image_parser_boot_slot_t slot_sel = IMAGE_PARSER_BOOT_SLOT_INVALID;
    int32_t ab_rc;

    rc = sd_boot_sd_card_init(inst);
    if (rc) {
        LOG_ERROR(LOG_MOD_SYSTEM, "SD boot: card init failed rc=%d\n", rc);
        goto out_fail;
    }

    rc = gpt_select_blockdev(GPT_BLOCKDEV_SDIO);
    if (rc) {
        LOG_ERROR(LOG_MOD_SYSTEM, "SD boot: failed to select SDIO blockdev for GPT rc=%d\n", rc);
        goto out_fail;
    }

    /* Buffer size must be >= 0x6800, and the buffer should be 512-byte aligned for DMA. */
    rc = get_partition_info((void *)&__preload_buf_start);
    if (rc) {
        LOG_ERROR(LOG_MOD_SYSTEM, "SD boot: GPT parse failed rc=%d\n", rc);
        goto out_fail;
    }

    ab_rc = image_parser_get_boot_slot_from_misc(&slot_sel);
    if (ab_rc != 0) {
        LOG_WARNING(LOG_MOD_SYSTEM,
                    "A/B: invalid misc metadata; init default slot A\n");

        ab_rc = image_parser_init_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_A);
        if (ab_rc == 0) {
            slot_sel = IMAGE_PARSER_BOOT_SLOT_A;
        } else {
            ab_rc = image_parser_get_boot_slot_from_misc(&slot_sel);
            if (ab_rc != 0) {
                LOG_WARNING(LOG_MOD_SYSTEM,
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
        LOG_WARNING(LOG_MOD_SYSTEM,
                    "A/B: no bootable slots found\n");
        goto out_fail;
    }

    if (slot_sel == IMAGE_PARSER_BOOT_SLOT_B) {
        LOG_DEBUG(LOG_MOD_SYSTEM, "A/B: selected slot B from misc; trying B then A\n");
        if (p_boot_from_sd_partition(SM_FW_B_NAME) == 0) {
            return 0;
        }
        (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_B);
        LOG_WARNING(LOG_MOD_SYSTEM, "Boot from partition B failed. Trying partition A\n");
        if (p_boot_from_sd_partition(SM_FW_A_NAME) == 0) {
            return 0;
        }
        (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_A);
    } else {
        LOG_DEBUG(LOG_MOD_SYSTEM, "A/B: selected slot A (or default); trying A then B\n");
        if (p_boot_from_sd_partition(SM_FW_A_NAME) == 0) {
            return 0;
        }
        (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_A);
        LOG_WARNING(LOG_MOD_SYSTEM, "Boot from partition A failed. Trying partition B\n");
        if (p_boot_from_sd_partition(SM_FW_B_NAME) == 0) {
            return 0;
        }
        (void)image_parser_try_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_B);
    }

    LOG_ERROR(LOG_MOD_SYSTEM, "No bootable SM image found on SD\n");
    goto out_fail;

out_fail:
    LOG_INFO(LOG_MOD_SYSTEM, "SD boot: flow failed, deinit SDIO\n");
    (void)sdio_deinit(inst);
    return -1;
}
#endif /* CONFIG_MODULE_SDIO_ENABLED */

/**
 * @brief Power on all SRAM blocks
 *
 * @details Enables power for all SRAM blocks including SPROT ROM and BMC banks.
 *          On Strato and FPGA platforms, SRAM is powered on by default, but this
 *          function ensures consistent power state across all memory blocks.
 *
 * @note SRAM power control is critical for proper memory operation and should
 *       be configured early in the boot sequence.
 */
static void power_on_all_sram()
{
    unsigned int addr;

    /* Enable all PWR_CTRL under Global */
    for (addr = (GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL_OFFSET);
        addr <= (GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL_OFFSET); addr += 4) {
        *(volatile unsigned int *)(addr) = 0;
    }

    *(volatile unsigned int *)(GLOBAL_BASE_ADDRESS + GLOBAL_MCU_GBL_I3C_SRAM_PWR_CTRL_OFFSET) = 0;
}

/**
 * @brief Release all reset signals for system modules
 *
 * @details Releases reset signals for both secure and non-secure domains by
 *          setting all bits in the sticky reset registers. Also enables ROM
 *          power to ensure proper code execution.
 *
 * @note This function should be called early in boot to bring all system
 *       components out of reset state.
 */
static void release_all_resets()
{
    /*Reset programming*/
    SET_VALUE(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0_OFFSET, 0xFFFFFFFF); /*sticky_rst0*/
    SET_VALUE(GLOBAL_BASE_ADDRESS + GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST0_OFFSET, 0xFFFFFFFF); /*sticky_rst0*/
    SET_VALUE(GLOBAL_BASE_ADDRESS + GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST1_OFFSET, 0xFFFFFFFF); /*sticky_rst1*/

    /* Enable ROM power */
    *(volatile unsigned int *)(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL_OFFSET) = 0;

    // release ASOC sticky reset
    unsigned int reg_val;
    reg_val = hw_reg_read(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET);
    reg_val &= ~MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_STICKY_RST_MASK;
    reg_val &= ~MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_STICKY_RST_MASK;
    hw_reg_write(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET, reg_val);


    // Wait for mcu_gbl_cfg_asoc_pwr_strs[asoc_clkrst_rdy]
    //while((hw_reg_read(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_STRS_OFFSET) & MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC_CLKRST_RDY_MASK) == 0);
}

/**
 * @brief Print bootloader information
 *
 * @details Displays platform type (ASIC/FPGA), build date, build time, and
 *          Git commit hash for debugging and version identification purposes.
 */
static void print_boot_info(void)
{
    uint32_t clk_rate;
	uint32_t r3;

    LOG_INFO(LOG_MOD_SYSTEM, "INFO:: Build Date %s Time %s Commit %s\n", BUILD_DATE, BUILD_TIME, GIT_COMMIT_HASH);

	clk_get_rate(CPU_CLK, &r3);
    LOG_INFO(LOG_MOD_SYSTEM, "INFO:: Clock CPU %dMHz PLLBYP:%s\n",
                HZ_TO_MHZ(r3),
                check_pll_bypass() ? "ON" : "OFF");
}

/**
 * @brief Setup MCU
 *
 * @details Initializes the MCU by setting up the reset, PLL, clock, SRAM,
 *          MPU, system counter, and debug interface.
 */
static void setup_mcu(void)
{
    /* ASOC setup is required to read SW_STRAP value moved before board pinmux setup
     * During XSPI boot, sec_lib_mcu_security_init hangs the system
     * To avoid the issue follow setup_soc func, called before sec_lib init
     * This function is critical for proper interoperation between MCU and SoC component
     */
    setup_soc();

    /* Apply board-specific pinmux before the common board setup. */
    bl_board_init();
    /* Debug interface initialization */
    clk_enable(CLK_CFG_UART0);
    clk_enable(CLK_SER_UART0);
    p_utils_dbg_if_init();

    LOG_INFO(LOG_MOD_SYSTEM, "BL: MCU Init...\n");

    /* clock Init, starting with 25M PLL Bypass mode
     * Achieve stable DDR and eMMC bootup
     */
    clk_init_tree(CLK_PLL_CFG_BYPASS);

    /* Reset programming */
    release_all_resets();
    /* SRAM programming */
    power_on_all_sram();

    /* MPU programming */
    mpu_enable_default_wrap(1);

    /* fixed delay before prints data over UART (to let SPK finish its own prints (SPK & APBL are sharing UART0)) */
    p_utils_wait_nop(100000);
}

static void usb_flush_garbage(void)
{
    uint8_t buf[128];

    while (tud_cdc_available())
    {
        tud_cdc_read(buf, sizeof(buf));
    }
}

static void send_boot_response(uint8_t opcode, uint32_t rc)
{
    uint8_t out[8];

    out[0] = SYNC0;
    out[1] = SYNC1;
    out[2] = SERVICE_ID;
    out[3] = opcode;

    out[4] = (rc >> 0) & 0xFF;
    out[5] = (rc >> 8) & 0xFF;
    out[6] = (rc >> 16) & 0xFF;
    out[7] = (rc >> 24) & 0xFF;

    // TinyUSB write
    tud_cdc_write(out, sizeof(out));
    tud_cdc_write_flush();
    uint32_t count = 1000;
    while (!tud_cdc_write_available())
    {
        tud_task();
        if ((--count) == 0) {
            break;
        }
    }
}

uint32_t usb_read_bl_version() {
    uint8_t resp[12] =
    {
        SYNC0, SYNC1,
        SERVICE_ID,
        SERVICE_READ_VERSION,
        (FW_VERSION &0xFF),
        (FW_VERSION>>8)&0xFF, (FW_VERSION>>16)&0xFF,
        (FW_VERSION>>24)&0xFF, (IMAGE_ID_VALUE  &0xFF),
        (IMAGE_ID_VALUE>>8)&0xFF, (IMAGE_ID_VALUE>>16)&0xFF,
        (IMAGE_ID_VALUE>>24)&0xFF
    };

    tud_cdc_write(resp, sizeof(resp));
    tud_cdc_write_flush();
    uint32_t count = 1000;
    while (!tud_cdc_write_available())
    {
        tud_task();
        if ((--count) == 0) {
            break;
        }
    }
    return RC_SUCCESS;;
}

uint32_t usb_run_img() {
    if (g_sm_ready) {
        send_boot_response(SERVICE_RUN_IMAGE, RC_SUCCESS);
        usb_deinit();
        p_run_img(g_sm_entry_point);
    } else {
        send_boot_response(SERVICE_RUN_IMAGE, RC_FAILURE);
        usb_deinit();
    }
    return g_sm_ready ? RC_SUCCESS : RC_FAILURE;
}

static int32_t usb_read_bytes_blocking(uint8_t *dest, uint32_t len)
{
    uint32_t total_read = 0;
    uint32_t timeout_counter = 0;
    const uint32_t TIMEOUT_LIMIT = 5000000;

    while (total_read < len)
    {
        tud_task();

        if (tud_cdc_available())
        {
            uint32_t chunk = tud_cdc_read(dest + total_read, len - total_read);
            total_read += chunk;
            timeout_counter = 0;
        }
        else
        {
            timeout_counter++;
            if (timeout_counter > TIMEOUT_LIMIT) {
                return -1;
            }
        }
    }
    return 0;
}

uint32_t usb_download_handler(boot_hdr32_t* hdr, uint8_t* buf, uint32_t rx_len)
{
    if (rx_len < sizeof(boot_hdr32_t)) {
        LOG_ERROR(LOG_MOD_USB, "Header is too small\n");
        return RC_INVALID_HEADER;
    }

    uint32_t total_size = hdr->num_words1;
    uint32_t dest_addr = hdr->im_addr;

    send_boot_response(SERVICE_DOWNLOAD_IMAGE, RC_SUCCESS);

    if (usb_read_bytes_blocking((uint8_t*)dest_addr, total_size) != 0)
    {
        LOG_ERROR(LOG_MOD_SYSTEM, "USB RX Timeout!\n");
        return RC_RX_INCOMPLETE;
    }

    uint8_t *pImage = (uint8_t *)dest_addr;
    imager_header_t *img_hdr = (imager_header_t *)pImage;

    g_image_ptr  = pImage;
    g_img_hdr_ptr = img_hdr;

    int vrc = sec_lib_verify_sw_image(
        IMAGE_ID_SM,
        SSCHEME_SHA512_ECDSA_P521,
        g_image_ptr,
        g_image_ptr + sizeof(imager_header_t));

    if (vrc != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Image Verify FAILED (%d)\n", vrc);
        return RC_VERIFY_FAILED;
    }

    uint32_t image_pos = sizeof(imager_header_t);
    int lrc = load_image_on_memory(
        (void*)g_img_hdr_ptr->Destination_address,
        g_img_hdr_ptr->Length - image_pos);

    if (lrc != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Load FAILED (%d)\n", lrc);
        return RC_LOAD_ON_MEM_FAILED;
    }

    g_sm_entry_point = g_img_hdr_ptr->image_entry_point;
    g_sm_ready = 1;

    return RC_SUCCESS;
}

uint32_t opcode_handler(uint8_t* buf, uint32_t rx_len) {
    boot_hdr32_t hdr;
    uint32_t rc = 0;

    if (rx_len < 32) {
        send_boot_response(OPCODE_INVALID, RC_INVALID_HEADER);
        return RC_INVALID_HEADER;
    }

    memcpy(&hdr, buf, sizeof(boot_hdr32_t));

    if (hdr.sync1 != SYNC0 || hdr.sync2 != SYNC1) {
        usb_flush_garbage();
        send_boot_response(hdr.opcode, RC_INVALID_HEADER);
        return RC_INVALID_HEADER;
    }

    if (hdr.service != SERVICE_ID) {
        usb_flush_garbage();
        send_boot_response(hdr.opcode, RC_INVALID_HEADER);
        return RC_INVALID_HEADER;
    }

    if (hdr.opcode == SERVICE_READ_VERSION) {
        rc = usb_read_bl_version();
    }
    else if (hdr.opcode == SERVICE_DOWNLOAD_IMAGE) {
        rc = usb_download_handler(&hdr, buf, rx_len);
        send_boot_response(hdr.opcode, rc);
        return rc;
    }
    else if (hdr.opcode == SERVICE_RUN_IMAGE) {
        rc = usb_run_img();
    }
    else {
        usb_flush_garbage();
        send_boot_response(hdr.opcode, RC_INVALID_HEADER);
        rc = RC_INVALID_OPCODE;
    }

    return rc;
}

void usb_cdc_poll(void)
{
    tud_task();
    uint32_t avail = tud_cdc_available();

    if (avail >= 32)
    {
        uint8_t buf[512];
        uint32_t rx_len = 0;
        rx_len = tud_cdc_read(&buf, sizeof(buf));
        if (rx_len > 0)
        {
            opcode_handler(buf, rx_len);
        }
    }
}

static void p_boot_from_usb_handler(void)
{
    /* Init interrupt controller. */
    irq_init();

    /* Initialize USB */
    usb_init();

    while (1)
    {
        usb_cdc_poll();
    }
}

/**
 * @brief Main function
 *
 * @details This is the main function of the bootloader.
 *          It is called after the MCU is initialized.
 *
 * @param argc - Number of arguments
 * @param argv - Array of arguments
 * @return int - Return value
 */
int main(int argc, char *argv[])
{
    boot_src_t boot_src;
    uint32_t product_id;

    setup_mcu();

    product_id = *(volatile uint32_t *)SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_ProductId) &
                 MSK32Gbl_ProductId_Id;
    LOG_INFO(LOG_MOD_SYSTEM, "ProductId = 0x%08X\n",
             product_id);

#if CONFIG_SECLIB_ENABLED
    /* Initialize the security library
     * shall setup both mcu2soc and soc2mcu mapping */
    if(PSA_SUCCESS != sec_lib_mcu_security_init()) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Security library initialization failed\n");
        return -1;
    }

    if(jtag_open() != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Failed to open JTAG for debug\n");
    }

#else
    LOG_INFO(LOG_MOD_SYSTEM, "Security library not integrated\n");
#endif /*CONFIG_SECLIB_ENABLED*/

#if CONFIG_MODULE_DHL_DDR_ENABLED
    ddr_config_t ddr_config = {};
    DDR_INIT_CONFIG(&ddr_config, CONFIG_DDR_TYPE, false);
    if (sys_ddr_init(&ddr_config) != 0) {
        LOG_ERROR(LOG_MOD_SYSTEM, "DDR init failed\n");
        return -1;
    }
#endif /*CONFIG_MODULE_DHL_DDR_ENABLED*/

    boot_src = read_boot_src();

    if (boot_src == BOOT_SRC_SPI_NAND || boot_src == BOOT_SRC_SPI_NOR) {
        if (!(boot_src == BOOT_SRC_SPI_NAND)) {
#if CONFIG_MODULE_SDIO_ENABLED
            LOG_INFO(LOG_MOD_SYSTEM, "Boot from SD\n");
            uint32_t rc = p_boot_from_sd_handler();
            if (rc == 0) {
                return rc;
            }
            LOG_INFO(LOG_MOD_SYSTEM, "Boot from SD flow failed (rc=%d), falling back to xSPI boot flow\n", rc);
            LOG_INFO(LOG_MOD_SYSTEM, "Boot from xSPI %s Flash\n", (boot_src == BOOT_SRC_SPI_NOR) ? "NOR" : "NAND");
#endif /* CONFIG_MODULE_SDIO_ENABLED */
        }
        p_boot_from_flash_handler(boot_src);
    } else if (boot_src == BOOT_SRC_EMMC) {
        LOG_INFO(LOG_MOD_SYSTEM, "Boot from eMMC Flash\n");
        p_boot_from_emmc_handler();
    } else {
        LOG_INFO(LOG_MOD_SYSTEM, "Boot from USB\n");
        p_boot_from_usb_handler();
    }

    return 0;
}

/*EOF*/
