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
#include <inttypes.h>
#include "syna_device.h"
#include "logger.h"
#include "image_parser.h"
#include "image_header.h"
#include "gpt_parser.h"
#include "seclib.h"
#include "flash.h"

/**
 * @brief Boot from specific XSPI partition
 *
 * @details Attempts to load and verify bootloader and OP-TEE images from the specified
 *          XSPI flash partition.
 *
 * @param boot_src Boot source type (BOOT_SRC_SPI_NOR or BOOT_SRC_SPI_NAND)
 * @param partition_idx Partition index (0 for A, 1 for B)
 * @param cmboot_name Partition name for NAND ("cmboot_a" or "cmboot_b")
 * @param bl_name Bootloader partition name (BL_A_NAME or BL_B_NAME)
 * @param tzk_name OP-TEE partition name (TZK_A_NAME or TZK_B_NAME)
 * @return int32_t - 0 on success, -1 on failure
 *
 * @note This function handles booting from a single specified partition
 */
static int32_t xspi_boot_from_partition(boot_src_t boot_src, uint32_t partition_idx,
                                     const char *cmboot_name, const char *bl_name, const char *tzk_name)
{
    uint8_t *pImage;
    psa_status_t psa_status;

    if (boot_src == BOOT_SRC_SPI_NOR) {
        flash_read_image_from_partition(partition_idx, IMAGE_ID_UBOOT, &pImage);
    } else {
        nand_read_image_from_cmboot(cmboot_name, IMAGE_ID_UBOOT, &pImage);
    }
    if (pImage == NULL) {
        LOG_INFO(LOG_MOD_SYSTEM, "Failed to load %s\n", bl_name);
        return -1;
    }

    LOG_INFO(LOG_MOD_SYSTEM, "Loading %s...\n", bl_name);
    psa_status = sec_lib_verify_sw_image(IMAGE_ID_UBOOT, SSCHEME_SHA512_ECDSA_P521,
                                         (uint8_t*)pImage, (uint8_t*)&pImage[sizeof(uboot_image_t)]);
    if (psa_status) {
        LOG_ERROR(LOG_MOD_SYSTEM, "%s image verify failed psa_status: %d\n", bl_name, psa_status);
        return (int32_t)psa_status;
    }

    /* ---- Load OP-TEE ---- */
    if (boot_src == BOOT_SRC_SPI_NOR) {
        flash_read_image_from_partition(partition_idx, IMAGE_ID_OPTEE_CONTAINER_HEADER, &pImage);
    } else {
        nand_read_image_from_cmboot(cmboot_name, IMAGE_ID_OPTEE_CONTAINER_HEADER, &pImage);
    }
    if (pImage == NULL) {
        LOG_INFO(LOG_MOD_SYSTEM, "Failed to load %s\n", tzk_name);
        return -1;
    }

    LOG_INFO(LOG_MOD_SYSTEM, "Loading %s...\n", tzk_name);
    psa_status = sec_lib_verify_sw_image(IMAGE_ID_OPTEE_CONTAINER_HEADER, SSCHEME_SHA512_ECDSA_P521,
                                         (uint8_t*)pImage, (uint8_t*)&pImage[sizeof(image_info_header_t)]);
    if (psa_status) {
        LOG_ERROR(LOG_MOD_SYSTEM, "%s image verify failed psa_status: %d\n", tzk_name, psa_status);
        return (int32_t)psa_status;
    }

    return 0;
}

int32_t xspi_boot_flow(boot_src_t boot_src)
{
    uint32_t rc;
    int32_t last_err = -1;

    LOG_INFO(LOG_MOD_SYSTEM, "XSPI %s: Boot A55\n", boot_src == BOOT_SRC_SPI_NOR ? "NOR" : "NAND");

    rc = flash_init(FLASH_INSTANCE_0, 0, boot_src == BOOT_SRC_SPI_NAND ? SPI_NAND : SPI_NOR);
    if(rc) {
        LOG_INFO(LOG_MOD_SYSTEM, "Failed to init XSPI device\n");
        return -1;
    }

    if(boot_src == BOOT_SRC_SPI_NOR) {
        rc = flash_configure_direct_mode(FLASH_INSTANCE_0);
        if(rc) {
            LOG_INFO(LOG_MOD_SYSTEM, "Failed to configure XSPI device\n");
            return -1;
        }

        if (get_flash_partition_info() != 0) {
            LOG_INFO(LOG_MOD_SYSTEM, "Flash partition magic failed\n");
            return -1;
        }
    } else {
        if (get_nand_partition_info() != 0) {
            LOG_INFO(LOG_MOD_SYSTEM, "Flash partition magic failed\n");
            return -1;
        }
    }

    /* Try partition A (index 0) first */
    last_err = xspi_boot_from_partition(boot_src, 0, "cmboot_a", BL_A_NAME, TZK_A_NAME);
    if (last_err == 0) {
        return 0; /* Success, partition A booted successfully */
    }

    /* Try partition B (index 1) only if partition A failed */
    LOG_WARNING(LOG_MOD_SYSTEM,"Boot from partition A failed. Trying partition B\n");
    last_err = xspi_boot_from_partition(boot_src, 1, "cmboot_b", BL_B_NAME, TZK_B_NAME);

    return last_err;
}
