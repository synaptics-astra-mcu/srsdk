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
 * \file	nand_sample_app.c
 *
 * \brief	NAND Driver sample application
 */
/*******************************************************************************
*                              Include Files
*******************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "nand_sample_app.h"
#include "logger.h"
#include "flash.h"
#include "FreeRTOS.h"

/*******************************************************************************
*                              Static Helper Functions
*******************************************************************************/
/**
 * \brief       verify_erase
 *
 * \details     Verifies that the erase operation was successful
 *
 * \param buf   The buffer to be verified
 * \param len   The length of the buffer
 * 
 * \return      true if all bytes in the buffer are 0xFF, false otherwise.
 */
static bool verify_erase(const uint8_t *buf, uint32_t len)
{
    for (uint32_t i = 0; i < len; i++) {
        if (buf[i] != 0xFFU) {
            LOG_ERROR(LOG_MOD_FLASH, "[FLASH] Erase verify failed @%u: 0x%02X\n", i, buf[i]);
            return false;
        }
    }
    return true;
}

/**
 * \brief       verify_buffers
 *
 * \details     Verifies that the buffers are equal
 *
 * \param exp   The expected buffer
 * \param act   The actual buffer
 * \param len   The length of the buffer
 * 
 * \return      true if both buffers match for the full length, false otherwise.
 */
static bool verify_buffers(const uint8_t *exp, const uint8_t *act, uint32_t len)
{
    uint32_t mismatch_count = 0;
    for (uint32_t i = 0; i < len; i++) {
        if (exp[i] != act[i]) {
            if (mismatch_count < 5U) {
                LOG_ERROR(LOG_MOD_FLASH,
                          "[FLASH] Data mismatch @%u: exp=0x%02X act=0x%02X\n",
                          i, exp[i], act[i]);
            }
            mismatch_count++;
        }
    }

    if (mismatch_count > 5U) {
        LOG_ERROR(LOG_MOD_FLASH, "[FLASH] Total mismatches: %u\n", mismatch_count);
    }

    return (mismatch_count == 0U);
}

/**
 * \brief       Check and log NAND protection bits status
 *
 * \details     This function reads the NAND protection bits for the given
 *              instance and logs an error message if the read operation fails.
 *              It acts as a wrapper over nand_read_protection_bits() with
 *              additional logging support for debugging and traceability.
 *
 * \param instance   Flash/NAND instance ID
 * \param step       Step description string used for logging context
 *
 * \return           flash_status_en
 *                   - FLASH_DRIVER_OK on success
 *                   - Error code returned by nand_read_protection_bits() on failure
 */
static flash_status_en nand_log_protection_bits_checked(uint32_t instance, const char *step)
{
    flash_status_en status = nand_read_protection_bits(instance);

    if (status != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "%s: read protection bits failed rc=%d\n", step, status);
    }

    return status;
}

/**
 * \brief       Prepare NAND block for write
 *
 * \details     Checks and clears protection bits, then verifies that the
 *              specified block is not a bad block before write operations.
 *
 * \param instance    NAND instance ID
 * \param block_num   Target block number
 *
 * \return            flash_status_en
 *                    - FLASH_DRIVER_OK on success
 *                    - FLASH_DRIVER_ERROR_FAIL if block is bad
 *                    - Error code on failure
 */
static flash_status_en nand_prepare_block_write(uint32_t instance, uint32_t block_num)
{
    flash_status_en status = nand_log_protection_bits_checked(instance, "Before clear protection");
    if (status != FLASH_DRIVER_OK) {
        return status;
    }

    status = nand_clear_protection_bits(instance);
    if (status != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "Clear protection bits failed rc=%d\n", status);
        return status;
    }

    status = nand_log_protection_bits_checked(instance, "After clear protection");
    if (status != FLASH_DRIVER_OK) {
        return status;
    }

    if (flash_is_bad_block(instance, block_num)) {
        LOG_ERROR(LOG_MOD_FLASH, "Refusing to access bad block %u\n", block_num);
        return FLASH_DRIVER_ERROR_FAIL;
    }

    return FLASH_DRIVER_OK;
}

/*******************************************************************************
*                              Function Definitions
*******************************************************************************/
/**
 * \brief       test_nand_write_randomized_block
 *
 * \details     Tests NAND block erase, randomized page write, and
 *              read-back verification. Generates a deterministic
 *              page-dependent pattern, erases the target block,
 *              writes one page, reads it back, and compares data.
 *
 * \return      FLASH_TEST_RC_OK    if write and verification succeed.
 * \return      FLASH_TEST_RC_FAIL  if erase, write, read, allocation,
 *                                  or data comparison fails.
 */
static int32_t test_nand_write_randomized_block(void)
{
    flash_status_en status = FLASH_DRIVER_ERROR_FAIL;
    flash_device_t *device = NULL;
    flash_ctx_t *ctx = NULL;
    geometry_t *geo = NULL;
    uint8_t *write_buf = NULL;
    uint8_t *read_buf = NULL;
    uint32_t total_blocks;
    uint32_t page;
    uint32_t addr;

    LOG_INFO(LOG_MOD_FLASH, "Randomizer Block Write Test (Block %u)\n", CONFIG_APP_NAND_TEST_BLOCK_RANDOM);

    device = get_flash_device(FLASH_INSTANCE_0);
    if ((device == NULL) || (device->ctx == NULL)) {
        LOG_ERROR(LOG_MOD_FLASH, "Device/ctx NULL for instance %u\n", FLASH_INSTANCE_0);
        return FLASH_TEST_RC_FAIL;
    }

    ctx = (flash_ctx_t *)device->ctx;
    geo = &ctx->geo;
    if ((geo->page_size == 0U) || (geo->pages_per_block == 0U) || (geo->block_size == 0U) || (geo->oob_size == 0U)) {
        LOG_ERROR(LOG_MOD_FLASH,
                  "Invalid NAND geometry: page=%u pages_per_block=%u block=%u oob=%u\n",
                  geo->page_size,
                  geo->pages_per_block,
                  geo->block_size,
                  geo->oob_size);
        return FLASH_TEST_RC_FAIL;
    }

    if (CONFIG_APP_NAND_TEST_PAGE_IN_BLOCK >= geo->pages_per_block) {
        LOG_ERROR(LOG_MOD_FLASH, "Invalid TEST_PAGE_IN_BLOCK=%u (pages_per_block=%u)\n",
                  CONFIG_APP_NAND_TEST_PAGE_IN_BLOCK, geo->pages_per_block);
        return FLASH_TEST_RC_FAIL;
    }

    if ((geo->block_size == 0U) || ((CONFIG_APP_NAND_FLASH_MAIN_ARRAY_SIZE_BYTES % geo->block_size) != 0U)) {
        LOG_ERROR(LOG_MOD_FLASH, "Unsupported block geometry for configured NAND capacity: block=%u capacity=%u\n",
                  geo->block_size,
                  CONFIG_APP_NAND_FLASH_MAIN_ARRAY_SIZE_BYTES);
        return FLASH_TEST_RC_FAIL;
    }

    total_blocks = CONFIG_APP_NAND_FLASH_MAIN_ARRAY_SIZE_BYTES / geo->block_size;
    if (CONFIG_APP_NAND_TEST_BLOCK_RANDOM >= total_blocks) {
        LOG_ERROR(LOG_MOD_FLASH, "Invalid TEST_BLOCK_RANDOM=%u (total_blocks=%u)\n",
                  CONFIG_APP_NAND_TEST_BLOCK_RANDOM,
                  total_blocks);
        return FLASH_TEST_RC_FAIL;
    }

    if (CONFIG_APP_NAND_TEST_BLOCK_RANDOM > (UINT32_MAX / geo->pages_per_block)) {
        LOG_ERROR(LOG_MOD_FLASH, "Configured test block overflows page calculation\n");
        return FLASH_TEST_RC_FAIL;
    }

    page = (CONFIG_APP_NAND_TEST_BLOCK_RANDOM * geo->pages_per_block) + CONFIG_APP_NAND_TEST_PAGE_IN_BLOCK;
    if (page > (UINT32_MAX / geo->page_size)) {
        LOG_ERROR(LOG_MOD_FLASH, "Configured test page overflows address calculation\n");
        return FLASH_TEST_RC_FAIL;
    }
    addr = page * geo->page_size;

    write_buf = malloc(geo->page_size);
    read_buf = malloc(geo->page_size);
    if ((write_buf == NULL) || (read_buf == NULL)) {
        LOG_ERROR(LOG_MOD_FLASH, "Alloc failed in test_nand_write_randomized_block\n");
        status = FLASH_DRIVER_ERROR_FAIL;
        goto cleanup;
    }

    /* 1) Pattern generation: deterministic, page-dependent */
    for (uint32_t i = 0; i < geo->page_size; i++) {
        write_buf[i] = (uint8_t)((i ^ 0x5AU) ^ page);
    }

    status = nand_prepare_block_write(FLASH_INSTANCE_0, CONFIG_APP_NAND_TEST_BLOCK_RANDOM);
    if (status != FLASH_DRIVER_OK) {
        goto cleanup;
    }

    /* 2) Erase containing block (mandatory for NAND) */
    if (flash_nand_erase_block(FLASH_INSTANCE_0, CONFIG_APP_NAND_TEST_BLOCK_RANDOM, geo->block_size) != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "Block %u erase FAILED\n", CONFIG_APP_NAND_TEST_BLOCK_RANDOM);
        status = FLASH_DRIVER_ERROR_FAIL;
        goto cleanup;
    }

    /* 3) Write full page via your driver (this path triggers randomizer) */
    if (flash_nand_write(FLASH_INSTANCE_0, addr, write_buf, geo->page_size) != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "flash_nand_write FAILED\n");
        status = FLASH_DRIVER_ERROR_FAIL;
        goto cleanup;
    }
    /* 4) Read back via your normal read path (with de-randomizer) */
    if (flash_nand_read(FLASH_INSTANCE_0, addr, read_buf, geo->page_size) != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "flash_nand_read FAILED\n");
        status = FLASH_DRIVER_ERROR_FAIL;
        goto cleanup;
    }

    for (uint32_t i = 0; i < geo->page_size; i++) {
        if (write_buf[i] != read_buf[i]) {
            LOG_ERROR(LOG_MOD_FLASH,
                      "WRITE VERIFY FAILED at byte %u: exp=0x%02X got=0x%02X\n",
                      i, write_buf[i], read_buf[i]);
            status = FLASH_DRIVER_ERROR_FAIL;
            goto cleanup;
        }
    }

    LOG_INFO(LOG_MOD_FLASH,
             "WRITE+VERIFY SUCCESS: Block=%u Page=%u Addr=0x%08X Size=%u\n",
             CONFIG_APP_NAND_TEST_BLOCK_RANDOM,
             CONFIG_APP_NAND_TEST_PAGE_IN_BLOCK,
             addr,
             geo->page_size);
    status = FLASH_DRIVER_OK;

cleanup:
    free(write_buf);
    free(read_buf);
    return (status == FLASH_DRIVER_OK) ? FLASH_TEST_RC_OK : FLASH_TEST_RC_FAIL;
}

/**
 * \brief       Read a NAND page and its OOB area after block erase.
 *
 * \details     Uses runtime NAND geometry to allocate page and OOB
 *              buffers, erases the block containing the requested page,
 *              reads back the page data plus OOB data, and verifies that
 *              both regions remain in the erased state.
 *
 * \param test_page  Page index to read after erasing its containing block.
 *
 * \return      FLASH_TEST_RC_OK    if page and OOB readback match the
 *                                  erased pattern.
 * \return      FLASH_TEST_RC_FAIL  if geometry is invalid, allocation
 *                                  fails, erase/read fails, or verification
 *                                  detects non-erased data.
 */
static int32_t test_nand_read_with_oob(uint32_t test_page)
{
    flash_status_en status = FLASH_DRIVER_ERROR_FAIL;
    flash_device_t *device = NULL;
    flash_ctx_t *ctx = NULL;
    geometry_t *geo = NULL;
    uint8_t *page_data = NULL;
    uint8_t *page_oob = NULL;
    uint32_t block_num;

    LOG_INFO(LOG_MOD_FLASH, "NAND Page + OOB Read (page=%u)\n", test_page);

    device = get_flash_device(FLASH_INSTANCE_0);
    if ((device == NULL) || (device->ctx == NULL)) {
        LOG_ERROR(LOG_MOD_FLASH, "Device/ctx NULL for instance %u\n", FLASH_INSTANCE_0);
        return FLASH_TEST_RC_FAIL;
    }

    ctx = (flash_ctx_t *)device->ctx;
    geo = &ctx->geo;
    if ((geo->page_size == 0U) || (geo->pages_per_block == 0U) || (geo->block_size == 0U) || (geo->oob_size == 0U)) {
        LOG_ERROR(LOG_MOD_FLASH,
                  "Invalid NAND geometry: page=%u pages_per_block=%u block=%u oob=%u\n",
                  geo->page_size,
                  geo->pages_per_block,
                  geo->block_size,
                  geo->oob_size);
        return FLASH_TEST_RC_FAIL;
    }

    if (test_page > (UINT32_MAX / geo->page_size)) {
        LOG_ERROR(LOG_MOD_FLASH, "Invalid page %u for address calculation\n", test_page);
        return FLASH_TEST_RC_FAIL;
    }

    block_num = test_page / geo->pages_per_block;
    status = nand_prepare_block_write(FLASH_INSTANCE_0, block_num);
    if (status != FLASH_DRIVER_OK) {
        return FLASH_TEST_RC_FAIL;
    }

    if ((CONFIG_APP_NAND_PAGE_SIZE != (int32_t)geo->page_size) ||
        (CONFIG_APP_NAND_PAGES_PER_BLOCK != (int32_t)geo->pages_per_block)) {
        LOG_INFO(LOG_MOD_FLASH,
                 "Runtime geometry differs from config: page=%u/%u pages_per_block=%u/%u\n",
                 geo->page_size,
                 CONFIG_APP_NAND_PAGE_SIZE,
                 geo->pages_per_block,
                 CONFIG_APP_NAND_PAGES_PER_BLOCK);
    }

    page_data = malloc(geo->page_size);
    page_oob = malloc(geo->oob_size);
    if ((page_data == NULL) || (page_oob == NULL)) {
        LOG_ERROR(LOG_MOD_FLASH, "malloc for page/OOB buffers failed\n");
        status = FLASH_DRIVER_ERROR_FAIL;
        goto cleanup;
    }

    if (flash_nand_erase_block(FLASH_INSTANCE_0, block_num, geo->block_size) != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "Erase failed for block %u\n", block_num);
        status = FLASH_DRIVER_ERROR_FAIL;
        goto cleanup;
    }

    status = nand_read_page(FLASH_INSTANCE_0, test_page, page_data, page_oob);
    if (status != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "nand_read_page failed rc=%d\n", status);
        goto cleanup;
    }

    if (!verify_erase(page_data, geo->page_size) || !verify_erase(page_oob, geo->oob_size)) {
        LOG_ERROR(LOG_MOD_FLASH, "Page + OOB erase verification failed for page %u\n", test_page);
        status = FLASH_DRIVER_ERROR_FAIL;
        goto cleanup;
    }

    LOG_INFO(LOG_MOD_FLASH,
             "NAND Read Page with OOB succeeded: page=%u data=%uB oob=%uB\n",
             test_page,
             geo->page_size,
             geo->oob_size);
    status = FLASH_DRIVER_OK;

cleanup:
    free(page_data);
    free(page_oob);
    return (status == FLASH_DRIVER_OK) ? FLASH_TEST_RC_OK : FLASH_TEST_RC_FAIL;
}

/**
 * \brief       Test NAND multi-page read operation
 *
 * \details     Allocates a buffer and performs a read of multiple NAND pages
 *              starting from a fixed page index. Validates device context,
 *              geometry parameters, and read status. Logs the result and
 *              frees allocated memory after the operation.
 *
 * \return      int32_t
 *              - FLASH_TEST_RC_OK on success
 *              - FLASH_TEST_RC_FAIL on failure
 */
static int32_t test_nand_multipage_reads(void)
{
    flash_device_t *device = NULL;
    flash_ctx_t *ctx = NULL;
    geometry_t *geo = NULL;
    flash_status_en status;
    uint32_t total_size;
    uint8_t *multi_data = NULL;
    const uint32_t test_start_page = 0U;
    const uint32_t page_count = 2U;

    LOG_INFO(LOG_MOD_FLASH, "NAND Multi-Page Read (2 Pages)\n");

    device = get_flash_device(FLASH_INSTANCE_0);
    if ((device == NULL) || (device->ctx == NULL)) {
        LOG_ERROR(LOG_MOD_FLASH, "Device/ctx NULL for instance %u\n", FLASH_INSTANCE_0);
        return FLASH_TEST_RC_FAIL;
    }

    ctx = (flash_ctx_t *)device->ctx;
    geo = &ctx->geo;
    if ((geo->page_size == 0U) || (geo->pages_per_block == 0U) || (geo->block_size == 0U)) {
        LOG_ERROR(LOG_MOD_FLASH,
                  "Invalid NAND geometry: page=%u pages_per_block=%u block=%u\n",
                  geo->page_size,
                  geo->pages_per_block,
                  geo->block_size);
        return FLASH_TEST_RC_FAIL;
    }

    total_size = geo->page_size * page_count;
    multi_data = malloc(total_size);
    if (multi_data == NULL) {
        LOG_ERROR(LOG_MOD_FLASH, "malloc(%uB) failed\n", total_size);
        return FLASH_TEST_RC_FAIL;
    }

    status = nand_read_multipage(FLASH_INSTANCE_0, test_start_page, multi_data, page_count, false);
    free(multi_data);

    if (status == FLASH_DRIVER_OK) {
        LOG_INFO(LOG_MOD_FLASH, "NAND Multi-Page Read SUCCESS: %u pages (%uB)\n", page_count, total_size);
        return FLASH_TEST_RC_OK;
    }

    LOG_ERROR(LOG_MOD_FLASH, "NAND Multi-Page Read FAILED rc=%d\n", status);
    return FLASH_TEST_RC_FAIL;
}

/**
 * \brief       Write multiple NAND pages
 *
 * \details     Writes data to NAND flash starting from the specified page.
 *              The input data length must be aligned to the NAND page size.
 *              The function validates device context, geometry, address bounds,
 *              and ensures no writes occur to bad blocks.
 *
 *              The target pages must belong to an already erased block.
 *              This function performs program operations only and does not
 *              erase the target block before writing.
 *
 *              For each page:
 *              - Loads data into NAND cache (program load)
 *              - Executes program operation to target page
 *
 *              The operation stops immediately if any error occurs.
 *
 * \param instance    NAND instance ID
 * \param start_page  Starting page address for write
 * \param data        Pointer to input data buffer
 * \param len         Length of data in bytes (must be page aligned)
 *
 * \return            flash_status_en
 *                    - FLASH_DRIVER_OK on success
 *                    - FLASH_DRIVER_ERROR_INVALID_PARAM for invalid inputs
 *                    - FLASH_DRIVER_ERROR_FAIL for bad block access
 *                    - Error code from underlying NAND operations on failure
 */
flash_status_en flash_nand_write_pages(uint32_t instance, uint32_t start_page,
                                       const uint8_t *data, size_t len)
{
    flash_device_t *device = NULL;
    flash_ctx_t *ctx = NULL;
    geometry_t *geo = NULL;
    flash_status_en status;
    uint32_t page_count;
    uint32_t total_pages;

    device = get_flash_device(instance);
    if ((device == NULL) || (device->ctx == NULL)) {
        LOG_ERROR(LOG_MOD_FLASH, "Device/ctx NULL for instance %u\n", instance);
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }

    ctx = (flash_ctx_t *)device->ctx;
    geo = &ctx->geo;
    if ((geo->page_size == 0U) || (geo->pages_per_block == 0U) || (geo->block_size == 0U)) {
        LOG_ERROR(LOG_MOD_FLASH,
                  "Invalid NAND geometry: page=%u pages_per_block=%u block=%u\n",
                  geo->page_size,
                  geo->pages_per_block,
                  geo->block_size);
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }

    if ((data == NULL) || (len == 0U)) {
        LOG_ERROR(LOG_MOD_FLASH, "Invalid params for NAND write\n");
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }

    if ((len % geo->page_size) != 0U) {
        LOG_ERROR(LOG_MOD_FLASH, "Write size %u not aligned to page size %u\n",
                  (unsigned int)len, geo->page_size);
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }

    page_count = (uint32_t)(len / geo->page_size);
    if ((page_count == 0U) || (start_page > (UINT32_MAX - page_count))) {
        LOG_ERROR(LOG_MOD_FLASH, "Invalid page range start=%u count=%u\n", start_page, page_count);
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }

    if ((geo->page_size == 0U) || ((CONFIG_APP_NAND_FLASH_MAIN_ARRAY_SIZE_BYTES % geo->page_size) != 0U)) {
        LOG_ERROR(LOG_MOD_FLASH,
                  "Unsupported page geometry for configured NAND capacity: page=%u capacity=%u\n",
                  geo->page_size,
                  CONFIG_APP_NAND_FLASH_MAIN_ARRAY_SIZE_BYTES);
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }

    total_pages = CONFIG_APP_NAND_FLASH_MAIN_ARRAY_SIZE_BYTES / geo->page_size;
    if ((start_page >= total_pages) || (page_count > (total_pages - start_page))) {
        LOG_ERROR(LOG_MOD_FLASH, "Write range exceeds device bounds: start=%u count=%u total_pages=%u\n",
                  start_page,
                  page_count,
                  total_pages);
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }

    for (uint32_t page = 0; page < page_count; page++) {
        uint32_t page_addr = start_page + page;
        uint32_t block_id = page_addr / geo->pages_per_block;
        const uint8_t *page_data = data + ((size_t)page * geo->page_size);

        if (flash_is_bad_block(instance, block_id)) {
            LOG_ERROR(LOG_MOD_FLASH, "Rejecting write into bad block %u (page %u)\n", block_id, page_addr);
            return FLASH_DRIVER_ERROR_FAIL;
        }

        status = nand_program_load(instance, page_data, geo->page_size);
        if (status != FLASH_DRIVER_OK) {
            LOG_ERROR(LOG_MOD_FLASH, "nand_program_load failed for page %u rc=%d\n", page_addr, status);
            return status;
        }
 
        status = nand_program_execute(instance, page_addr);
        if (status != FLASH_DRIVER_OK) {
            LOG_ERROR(LOG_MOD_FLASH, "nand_program_execute failed for page %u rc=%d\n", page_addr, status);
            return status;
        }
    }
 
    return FLASH_DRIVER_OK;
}

/**
 * \brief Test NAND page read operation without OOB data.
 *
 * This function performs a NAND read operation for two consecutive pages
 * starting from address 0x0. The read excludes OOB (Out-Of-Band) data
 * and retrieves only the main page data.
 *
 * If the read succeeds, the first 256 bytes of each page are printed
 * in hexadecimal format for verification.
 *
 * \return      int32_t
 *              - FLASH_TEST_RC_OK on success
 *              - FLASH_TEST_RC_FAIL on failure
 */
static int32_t test_nand_read_without_oob(void)
{
    flash_device_t *device = NULL;
    flash_ctx_t *ctx = NULL;
    geometry_t *geo = NULL;
    flash_status_en status;
    uint32_t total_size;
    uint8_t *buffer = NULL;

    LOG_INFO(LOG_MOD_FLASH, "\nTesting NAND Read WITHOUT OOB\n");

    device = get_flash_device(FLASH_INSTANCE_0);
    if ((device == NULL) || (device->ctx == NULL)) {
        LOG_ERROR(LOG_MOD_FLASH, "Device/ctx NULL for instance %u\n", FLASH_INSTANCE_0);
        return FLASH_TEST_RC_FAIL;
    }

    ctx = (flash_ctx_t *)device->ctx;
    geo = &ctx->geo;
    if ((geo->page_size == 0U) || (geo->pages_per_block == 0U) || (geo->block_size == 0U)) {
        LOG_ERROR(LOG_MOD_FLASH,
                  "Invalid NAND geometry: page=%u pages_per_block=%u block=%u\n",
                  geo->page_size,
                  geo->pages_per_block,
                  geo->block_size);
        return FLASH_TEST_RC_FAIL;
    }

    total_size = geo->page_size * 2U;
    buffer = malloc(total_size);
    if (buffer == NULL) {
        LOG_ERROR(LOG_MOD_FLASH, "Failed to allocate read buffer\n");
        return FLASH_TEST_RC_FAIL;
    }

    status = flash_nand_read(FLASH_INSTANCE_0, 0x0, buffer, total_size);
    if (status == FLASH_DRIVER_OK) {
        LOG_INFO(LOG_MOD_FLASH, "Read SUCCESS\n");

        /* Print first page (first 256 bytes) */
        LOG_INFO(LOG_MOD_FLASH, "\nPage 0 Data (first 256 bytes)\n");
        for (int i = 0; i < 256; i += 16) {
            char line[128];
            int pos = snprintf(line, sizeof(line), "%04X: ", i);
            for (int j = 0; j < 16; j++) {
                pos += snprintf(line + pos, sizeof(line) - pos, "%02X ", buffer[i + j]);
            }
            LOG_INFO(LOG_MOD_FLASH, "%s\n", line);
        }

        LOG_INFO(LOG_MOD_FLASH, "\nPage 1 Data (first 256 bytes)\n");
        /* Print second page (first 256 bytes of page 1) */
        for (uint32_t i = geo->page_size; i < geo->page_size + 256U; i += 16U) {
            char line[128];
            int pos = snprintf(line, sizeof(line), "%04X: ", i);
            for (int j = 0; j < 16; j++) {
                pos += snprintf(line + pos, sizeof(line) - pos, "%02X ", buffer[i + j]);
            }
            LOG_INFO(LOG_MOD_FLASH, "%s\n", line);
        }

        LOG_INFO(LOG_MOD_FLASH, "\nBuffer layout: [Page0:%u][Page1:%u]\n", geo->page_size, geo->page_size);
        LOG_INFO(LOG_MOD_FLASH, "Total bytes read: %u\n", total_size);
        LOG_INFO(LOG_MOD_FLASH, "OOB data: NOT included\n");
    } else {
        LOG_ERROR(LOG_MOD_FLASH, "Read FAILED: %d\n", status);
        free(buffer);
        return FLASH_TEST_RC_FAIL;
    }

    free(buffer);
    return FLASH_TEST_RC_OK;
}

/**
 * \brief   Execute NAND read test cases.
 *
 * \details This function validates NAND read operations by running
 *          two test scenarios:
 *          - Page read without OOB data
 *          - Page read with OOB data
 *
 *          It calls the corresponding helper functions and returns
 *          the overall test result.
 *
 * \return  int32_t Returns FLASH_TEST_RC_OK if all read tests pass,
 *          otherwise FLASH_TEST_RC_FAIL.
 */
static int32_t nand_test_read(void)
{
    int32_t rc = FLASH_TEST_RC_OK;

    LOG_INFO(LOG_MOD_FLASH, "NAND Read without OOB\n");
    if (test_nand_read_without_oob() != FLASH_TEST_RC_OK) {
        rc = FLASH_TEST_RC_FAIL;
    }

    LOG_INFO(LOG_MOD_FLASH, "NAND Read with OOB\n\n");
    if (test_nand_read_with_oob(2U) != FLASH_TEST_RC_OK) {
        rc = FLASH_TEST_RC_FAIL;
    }

    return rc;
}

/**
 * \brief Initializes the SPI NAND flash for testing.
 *
 * Calls the flash initialization API with SPI NAND configuration.
 * Logs an error if initialization fails.
 *
 * \return FLASH_TEST_RC_OK   on success.
 * \return FLASH_TEST_RC_FAIL on failure.
 */
static int32_t nand_test_init(void)
{
    int32_t rc = flash_init(FLASH_INSTANCE_0, 0, SPI_NAND);
    if (rc != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "Init failed rc=%d\n", rc);
        return FLASH_TEST_RC_FAIL;
    }

    LOG_INFO(LOG_MOD_FLASH, "Init successful\n");
    return FLASH_TEST_RC_OK;
}

/**
 * \brief Reads the NAND JEDEC device ID.
 *
 * This function reads the JEDEC device ID from the NAND flash connected
 * to the default flash instance and logs the decoded byte values.
 *
 * \return FLASH_TEST_RC_OK   if the JEDEC ID is read successfully.
 * \return FLASH_TEST_RC_FAIL if the JEDEC ID read fails.
 */
static int32_t nand_flash_read_device_id(void)
{
    uint32_t jedec_id;
    int32_t rc = flash_read_jedec_id(FLASH_INSTANCE_0, 0, &jedec_id);

    if (rc != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "JEDEC read failed rc=%d\n", rc);
        return FLASH_TEST_RC_FAIL;
    }

    LOG_INFO(LOG_MOD_FLASH,
             "JEDEC ID: 0x%06X [byte0=0x%02X byte1=0x%02X byte2=0x%02X]\n",
             jedec_id,
             (uint8_t)(jedec_id & 0xFFU),
             (uint8_t)((jedec_id >> 8) & 0xFFU),
             (uint8_t)((jedec_id >> 16) & 0xFFU));

    return FLASH_TEST_RC_OK;
}

/**
 * \brief     nand_test_basic
 *
 * \details   Performs basic NAND operations: read protection bits,
 *            clear protection bits, read page, erase block, verify erase, write page,
 *            read back and verify.
 *
 * \return    int32_t
 *            - FLASH_TEST_RC_OK on success
 *            - FLASH_TEST_RC_FAIL on failure
 */
static int32_t nand_test_basic(void)
{
    flash_status_en status = FLASH_DRIVER_ERROR_FAIL;
    flash_device_t *device = NULL;
    flash_ctx_t *ctx = NULL;
    geometry_t *geo = NULL;
    uint8_t *attr_buf = NULL;
    uint8_t *attr_write = NULL;
    uint32_t test_page;
    uint32_t block_num;
    uint32_t page_addr;
    uint8_t test_pattern[CONFIG_APP_NAND_BASIC_TEST_SIZE] = {0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88};

    device = get_flash_device(FLASH_INSTANCE_0);
    if ((device == NULL) || (device->ctx == NULL)) {
        LOG_ERROR(LOG_MOD_FLASH, "Device/ctx NULL for instance %u\n", FLASH_INSTANCE_0);
        return FLASH_TEST_RC_FAIL;
    }

    ctx = (flash_ctx_t *)device->ctx;
    geo = &ctx->geo;
    if ((geo->page_size == 0U) || (geo->pages_per_block == 0U) || (geo->block_size == 0U)) {
        LOG_ERROR(LOG_MOD_FLASH,
                  "Invalid NAND geometry: page=%u pages_per_block=%u block=%u\n",
                  geo->page_size,
                  geo->pages_per_block,
                  geo->block_size);
        return FLASH_TEST_RC_FAIL;
    }

    if ((CONFIG_APP_NAND_PAGE_0_ADDR % geo->page_size) != 0U) {
        LOG_ERROR(LOG_MOD_FLASH, "CONFIG_APP_NAND_PAGE_0_ADDR must be page aligned\n");
        return FLASH_TEST_RC_FAIL;
    }

    test_page = CONFIG_APP_NAND_PAGE_0_ADDR / geo->page_size;
    block_num = test_page / geo->pages_per_block;
    page_addr = test_page * geo->page_size;

    attr_buf = malloc(geo->page_size);
    attr_write = malloc(geo->page_size);
    if ((attr_buf == NULL) || (attr_write == NULL)) {
        LOG_ERROR(LOG_MOD_FLASH, "Basic test buffer allocation failed\n");
        status = FLASH_DRIVER_ERROR_FAIL;
        goto cleanup;
    }

    LOG_INFO(LOG_MOD_FLASH, "NAND Flash Basic Page Test\n");
    status = nand_prepare_block_write(FLASH_INSTANCE_0, block_num);
    if (status != FLASH_DRIVER_OK) {
        goto cleanup;
    }

    if (flash_nand_read(FLASH_INSTANCE_0, page_addr, attr_buf, geo->page_size) != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "Initial read failed\n");
        status = FLASH_DRIVER_ERROR_FAIL;
        goto cleanup;
    }

    LOG_INFO(LOG_MOD_FLASH, "First 8 bytes before erase:\n");
    for (int i = 0; i < CONFIG_APP_NAND_BASIC_TEST_SIZE; i++) {
        if ((i % 4) == 0 && i != 0) {
            LOG_INFO(LOG_MOD_GENERIC, "\n");
        }
        LOG_INFO(LOG_MOD_GENERIC, "0x%02X ", attr_buf[i]);
    }
    LOG_INFO(LOG_MOD_GENERIC, "\n\n");

    LOG_INFO(LOG_MOD_FLASH, "Erasing block %u\n", block_num);
    if (flash_nand_erase_block(FLASH_INSTANCE_0, block_num, geo->block_size) != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "Erase failed\n");
        status = FLASH_DRIVER_ERROR_FAIL;
        goto cleanup;
    }

    if (flash_nand_read(FLASH_INSTANCE_0, page_addr, attr_buf, geo->page_size) != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "Read after erase failed\n");
        status = FLASH_DRIVER_ERROR_FAIL;
        goto cleanup;
    }

    if (!verify_erase(attr_buf, geo->page_size)) {
        LOG_ERROR(LOG_MOD_FLASH, "Erase verification failed\n");
        status = FLASH_DRIVER_ERROR_FAIL;
        goto cleanup;
    }

    memset(attr_write, 0xFF, geo->page_size);
    memcpy(attr_write, test_pattern, CONFIG_APP_NAND_BASIC_TEST_SIZE);

    if (flash_nand_write_pages(FLASH_INSTANCE_0, test_page, attr_write, geo->page_size) != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "Program failed\n");
        status = FLASH_DRIVER_ERROR_FAIL;
        goto cleanup;
    }

    if (flash_nand_read(FLASH_INSTANCE_0, page_addr, attr_buf, geo->page_size) != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "Read after program failed\n");
        status = FLASH_DRIVER_ERROR_FAIL;
        goto cleanup;
    }

    if (!verify_buffers(attr_write, attr_buf, geo->page_size)) {
        LOG_ERROR(LOG_MOD_FLASH, "Data verification failed\n");
        status = FLASH_DRIVER_ERROR_FAIL;
        goto cleanup;
    }

    LOG_INFO(LOG_MOD_FLASH, "Basic NAND page test completed successfully\n");
    status = FLASH_DRIVER_OK;

cleanup:
    free(attr_buf);
    free(attr_write);
    return (status == FLASH_DRIVER_OK) ? FLASH_TEST_RC_OK : FLASH_TEST_RC_FAIL;
}

/**
 * \brief       Test NAND flash throughput.
 *
 * \details     This function checks how fast the NAND flash can write and read
 *              data. It erases a block, writes data page by page, then reads
 *              the data back and compares it to make sure everything matches.
 *
 *              The time taken for write and read operations is measured using
 *              FreeRTOS ticks and printed in milliseconds.
 *
 * \return      int32_t
 *              - FLASH_TEST_RC_OK on success
 *              - FLASH_TEST_RC_FAIL on failure
 */
static int32_t flash_test_throughput(void)
{
    flash_status_en status = FLASH_DRIVER_ERROR_FAIL;
    flash_device_t *device = NULL;
    flash_ctx_t *ctx = NULL;
    geometry_t *geo = NULL;
    uint8_t *wr = NULL;
    uint8_t *rd = NULL;
    uint32_t block_num = 0U;
    uint32_t start_page;
    uint32_t addr = CONFIG_APP_NAND_PAGE_0_ADDR;
    TickType_t t_start;
    TickType_t t_end;

    device = get_flash_device(FLASH_INSTANCE_0);
    if ((device == NULL) || (device->ctx == NULL)) {
        LOG_ERROR(LOG_MOD_FLASH, "Device/ctx NULL for instance %u\n", FLASH_INSTANCE_0);
        return FLASH_TEST_RC_FAIL;
    }

    ctx = (flash_ctx_t *)device->ctx;
    geo = &ctx->geo;
    if ((geo->page_size == 0U) || (geo->pages_per_block == 0U) || (geo->block_size == 0U)) {
        LOG_ERROR(LOG_MOD_FLASH,
                  "Invalid NAND geometry: page=%u pages_per_block=%u block=%u\n",
                  geo->page_size,
                  geo->pages_per_block,
                  geo->block_size);
        return FLASH_TEST_RC_FAIL;
    }

    if ((addr % geo->page_size) != 0U) {
        LOG_ERROR(LOG_MOD_FLASH, "Throughput test address must be page aligned\n");
        return FLASH_TEST_RC_FAIL;
    }

    /* Keep this test within one erased block to avoid crossing block boundaries. */
    if (CONFIG_APP_NAND_THROUGHPUT_TEST_FLASH_BUFFER_SIZE > geo->block_size) {
        LOG_ERROR(LOG_MOD_FLASH,
                  "Throughput buffer %u exceeds block size %u\n",
                  CONFIG_APP_NAND_THROUGHPUT_TEST_FLASH_BUFFER_SIZE,
                  geo->block_size);
        return FLASH_TEST_RC_FAIL;
    }

    if ((CONFIG_APP_NAND_THROUGHPUT_TEST_FLASH_BUFFER_SIZE % geo->page_size) != 0U) {
        LOG_ERROR(LOG_MOD_FLASH,
                  "Throughput buffer %u is not page-size aligned to %u\n",
                  CONFIG_APP_NAND_THROUGHPUT_TEST_FLASH_BUFFER_SIZE,
                  geo->page_size);
        return FLASH_TEST_RC_FAIL;
    }

    wr = malloc(CONFIG_APP_NAND_THROUGHPUT_TEST_FLASH_BUFFER_SIZE);
    rd = malloc(CONFIG_APP_NAND_THROUGHPUT_TEST_FLASH_BUFFER_SIZE);
    if ((wr == NULL) || (rd == NULL)) {
        LOG_ERROR(LOG_MOD_FLASH, "Buffer allocation failed\n");
        status = FLASH_DRIVER_ERROR_FAIL;
        goto cleanup;
    }

    for (uint32_t i = 0; i < CONFIG_APP_NAND_THROUGHPUT_TEST_FLASH_BUFFER_SIZE; i++) {
        wr[i] = (uint8_t)i;
        rd[i] = 0U;
    }

    status = nand_prepare_block_write(FLASH_INSTANCE_0, block_num);
    if (status != FLASH_DRIVER_OK) {
        goto cleanup;
    }

    if (flash_nand_erase_block(FLASH_INSTANCE_0, block_num, geo->block_size) != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "Erase failed\n");
        status = FLASH_DRIVER_ERROR_FAIL;
        goto cleanup;
    }

    if ((flash_nand_read(FLASH_INSTANCE_0, addr, rd, CONFIG_APP_NAND_THROUGHPUT_TEST_FLASH_BUFFER_SIZE) != FLASH_DRIVER_OK) ||
        !verify_erase(rd, CONFIG_APP_NAND_THROUGHPUT_TEST_FLASH_BUFFER_SIZE)) {
        LOG_ERROR(LOG_MOD_FLASH, "Erase verification failed\n");
        status = FLASH_DRIVER_ERROR_FAIL;
        goto cleanup;
    }

    start_page = addr / geo->page_size;

    t_start = xTaskGetTickCount();
    if (flash_nand_write_pages(FLASH_INSTANCE_0, start_page, wr, CONFIG_APP_NAND_THROUGHPUT_TEST_FLASH_BUFFER_SIZE) != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "Write failed\n");
        status = FLASH_DRIVER_ERROR_FAIL;
        goto cleanup;
    }
    t_end = xTaskGetTickCount();
    LOG_INFO(LOG_MOD_FLASH,
             "Write: %u bytes in %u ms\n",
             CONFIG_APP_NAND_THROUGHPUT_TEST_FLASH_BUFFER_SIZE,
             (t_end - t_start) * portTICK_PERIOD_MS);

    t_start = xTaskGetTickCount();
    if (flash_nand_read(FLASH_INSTANCE_0, addr, rd, CONFIG_APP_NAND_THROUGHPUT_TEST_FLASH_BUFFER_SIZE) != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "Read failed\n");
        status = FLASH_DRIVER_ERROR_FAIL;
        goto cleanup;
    }
    t_end = xTaskGetTickCount();
    LOG_INFO(LOG_MOD_FLASH,
             "[FLASH] Read : %u bytes in %u ms\n",
             CONFIG_APP_NAND_THROUGHPUT_TEST_FLASH_BUFFER_SIZE,
             (t_end - t_start) * portTICK_PERIOD_MS);

    if (!verify_buffers(wr, rd, CONFIG_APP_NAND_THROUGHPUT_TEST_FLASH_BUFFER_SIZE)) {
        LOG_ERROR(LOG_MOD_FLASH, "Data verification failed\n");
        status = FLASH_DRIVER_ERROR_FAIL;
        goto cleanup;
    }

    LOG_INFO(LOG_MOD_FLASH, "REW throughput test passed\n");
    status = FLASH_DRIVER_OK;

cleanup:
    free(wr);
    free(rd);
    return (status == FLASH_DRIVER_OK) ? FLASH_TEST_RC_OK : FLASH_TEST_RC_FAIL;

}

/**
 * \brief Executes the NAND flash sample application to validate NAND APIs.
 *
 * This function runs a sequence of NAND flash validation tests including
 * initialization, device identification, read/write verification, multipage
 * access, randomizer validation, and throughput measurement based on
 * compile-time configuration.
 *
 * The execution flow is controlled using the following macros:
 * - NAND_BASIC_REW_TEST
 * - NAND_READ_TEST
 * - NAND_MULTI_REW_TEST
 * - NAND_READ_RANDMISER_TEST
 * - NAND_THROUGHPUT_TEST
 *
 * \return    void
 *
 * \note If flash initialization fails, the current FreeRTOS task
 *       is deleted to prevent further execution.
 */
void nand_sample_app_main(void)
{
    int32_t app_status = FLASH_TEST_RC_OK;
    int32_t test_rc;

    LOG_INFO(LOG_MOD_FLASH, "\n");
    LOG_INFO(LOG_MOD_FLASH, "NAND Flash Test Application\n");

    /* Test 1: Initialization */
    LOG_INFO(LOG_MOD_FLASH, "Test 1: Flash Initialization\n");
    test_rc = nand_test_init();
    if (test_rc == FLASH_TEST_RC_OK) {
        LOG_INFO(LOG_MOD_FLASH, "Test 1 PASSED: Flash Initialization\n\n");
    } else {
        LOG_ERROR(LOG_MOD_FLASH, "Test 1 FAILED: Flash Initialization\n\n");
        app_status = FLASH_TEST_RC_FAIL;
        goto exit_app;
    }

    /* Test 2: Device ID */
    LOG_INFO(LOG_MOD_FLASH, "Test 2: Read Device ID\n");
    test_rc = nand_flash_read_device_id();
    if (test_rc == FLASH_TEST_RC_OK) {
        LOG_INFO(LOG_MOD_FLASH, "Read Device ID PASSED\n");
        LOG_INFO(LOG_MOD_FLASH, "Test 2 PASSED: Read Device ID\n\n");
    } else {
        LOG_ERROR(LOG_MOD_FLASH, "Read Device ID FAILED\n");
        LOG_ERROR(LOG_MOD_FLASH, "Test 2 FAILED: Read Device ID\n\n");
        app_status = FLASH_TEST_RC_FAIL;
    }

#if CONFIG_APP_NAND_BASIC_REW_TEST
    /* Test 3: 8-Byte Test */
    LOG_INFO(LOG_MOD_FLASH, "Test 3: Basic Read/Write/Erase\n");
    test_rc = nand_test_basic();
    if (test_rc == FLASH_TEST_RC_OK) {
        LOG_INFO(LOG_MOD_FLASH, "Test 3 PASSED: Basic Read/Write/Erase\n\n");
    } else {
        LOG_ERROR(LOG_MOD_FLASH, "Test 3 FAILED: Basic Read/Write/Erase\n\n");
        app_status = FLASH_TEST_RC_FAIL;
    }
#endif

#if CONFIG_APP_NAND_READ_TEST
    /* Test 4: Reads */
    LOG_INFO(LOG_MOD_FLASH, "Test 4: NAND Flash Reads Test\n");
    test_rc = nand_test_read();
    if (test_rc == FLASH_TEST_RC_OK) {
        LOG_INFO(LOG_MOD_FLASH, "Test 4 PASSED: NAND Flash Reads Test\n\n");
    } else {
        LOG_ERROR(LOG_MOD_FLASH, "Test 4 FAILED: NAND Flash Reads Test\n\n");
        app_status = FLASH_TEST_RC_FAIL;
    }
#endif

#if CONFIG_APP_NAND_MULTI_REW_TEST
    /* Test 5: Page/Multipage APIs */
    LOG_INFO(LOG_MOD_FLASH, "Test 5: NAND Page/Multipage Reads\n");
    test_rc = test_nand_multipage_reads();
    if (test_rc == FLASH_TEST_RC_OK) {
        LOG_INFO(LOG_MOD_FLASH, "Test 5 PASSED: NAND Page/Multipage Reads\n\n");
    } else {
        LOG_ERROR(LOG_MOD_FLASH, "Test 5 FAILED: NAND Page/Multipage Reads\n\n");
        app_status = FLASH_TEST_RC_FAIL;
    }
#endif

#if CONFIG_APP_NAND_READ_RANDMIZER_TEST
    /* Test 6: Read Randomizer Test */
    LOG_INFO(LOG_MOD_FLASH, "Test 6: NAND Read Randomizer Test\n");
    test_rc = test_nand_write_randomized_block();
    if (test_rc == FLASH_TEST_RC_OK) {
        LOG_INFO(LOG_MOD_FLASH, "Test 6 PASSED: NAND Read Randomizer Test\n\n");
    } else {
        LOG_ERROR(LOG_MOD_FLASH, "Test 6 FAILED: NAND Read Randomizer Test\n\n");
        app_status = FLASH_TEST_RC_FAIL;
    }
#endif

#if CONFIG_APP_NAND_THROUGHPUT_TEST
    /* Test 7: Throughput Test */
    LOG_INFO(LOG_MOD_FLASH, "Test 7: NAND Flash Throughput Test\n");
    test_rc = flash_test_throughput();
    if (test_rc == FLASH_TEST_RC_OK) {
        LOG_INFO(LOG_MOD_FLASH, "Test 7 PASSED: NAND Flash Throughput Test\n\n");
    } else {
        LOG_ERROR(LOG_MOD_FLASH, "Test 7 FAILED: NAND Flash Throughput Test\n\n");
        app_status = FLASH_TEST_RC_FAIL;
    }
#endif

exit_app:
    if (app_status == FLASH_TEST_RC_OK) {
        LOG_INFO(LOG_MOD_FLASH, "NAND Sample Application PASSED\n");
    } else {
        LOG_ERROR(LOG_MOD_FLASH, "NAND Sample Application FAILED\n");
    }

    LOG_INFO(LOG_MOD_FLASH, "NAND Sample Application Completed!\n");
    vTaskDelete(NULL);

}
