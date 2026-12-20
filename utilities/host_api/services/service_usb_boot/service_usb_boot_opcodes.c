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
 * @file service_usb_boot_opcodes.c
 *
 * @brief USB BOOT protocol implementation
 */

#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include "service_usb_boot.h"
#include "service_usb_boot_opcodes.h"
#include "host_api.h"
#include "logger.h"
#include "image_header.h"
#include "service_usb_verify.h"
#include "emmc.h"
#include "sparse.h"
#include "gpt_parser.h"
#include "dma.h"
#include "usb.h"
#include "flash.h"
#include "image_parser.h"

/******************************************************************************
 *                             Macro definitions
 ******************************************************************************/

#define SECTOR_SZ              512ULL

#ifndef RC_SUCCESS
#define RC_SUCCESS             0x00000000
#define RC_FAILURE             0x00000001
#define RC_INVALID_HEADER      0x00000002
#define RC_MEMORY_OUT_OF_RANGE 0x00000003
#define RC_RX_INCOMPLETE       0x00000004
#define RC_VERIFY_FAILED       0x00000005
#endif

#define FW_VERSION             0x00010005
#define IMAGE_ID_VALUE         0x00000001

#define BLK_SIZE               (512 * 1024)
#define FILL_BLK_SIZE          (8 * 1024 * 1024)
#define BOOT_SYNC_BYTE1        0x5B
#define BOOT_SYNC_BYTE2        0x5A
#define XSPI_NOR_ERASE_ALIGN   0x1000U

/* MCU-visible DDR range (SOC0 NS + S regions, from nexus_memmap.h) */
#define MCU_DDR_BASE           0xA0000000U
#define MCU_DDR_END            0xBFFFFFFFU
#define MAX_DOWNLOAD_SIZE      (MCU_DDR_END - MCU_DDR_BASE + 1U)

/******************************************************************************
 *                             Variable definitions
 ******************************************************************************/

extern int __img_buff_start;
extern uint8_t __sparse_buff_start[];
static uint64_t g_last_erased_lba = ~0ULL;
static uint64_t g_last_erased_cnt = 0;
static imager_header_t *g_img_hdr_ptr = NULL;
static uint8_t *g_image_ptr = NULL;
static uint32_t g_img_pos = 0;

static sparse_stream_state_t g_sparse_state;
static int g_sparse_streaming_active = 0;
static uint32_t g_last_download_size = 0;

static inline void init_response_header(const h_api_header_t *req, h_api_header_t *resp)
{
    memset(resp, 0, sizeof(*resp));
#if HOST_API_NEW_FORMAT
    resp->sync_byte1 = BOOT_SYNC_BYTE1;
    resp->sync_byte2 = BOOT_SYNC_BYTE2;
#endif
    if (req != NULL) {
        resp->service_id = req->service_id;
        resp->opcode = req->opcode;
    }
}

/**
 * @brief Check if an image ID supports dual partition layout
 *
 * @param image_id - Image ID to check
 * @return int - 1 if image supports partitions, 0 otherwise
 */
static int xspi_is_partitioned_subimage(uint32_t image_id)
{
    switch (image_id) {
    case IMAGE_ID_SM:
    case IMAGE_ID_UBOOT:
    case IMAGE_ID_OPTEE_CONTAINER_HEADER:
        return 1;
    default:
        return 0;
    }
}

/******************************************************************************
 *                             Function definitions
 ******************************************************************************/

/**
 * \brief DMA transfer complete callback.
 *
 * \details Signals the transfer completion semaphore from ISR context.
 *
 * \param instance   DMA instance ID.
 * \param channel    DMA channel index.
 * \param event      DMA status flags.
 * \param user_data  User data.
 */
static void dma_transfer_callback(dma_instance_en instance, uint32_t channel,
                                  uint32_t event, void *user_data)
{
    if (event & DMA_STATUS_DONE) {
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;
        SemaphoreHandle_t sem = dma_get_done_semaphore(instance);
        if (sem != NULL) {
            xSemaphoreGiveFromISR(sem, &xHigherPriorityTaskWoken);
            portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
        }
    }
}

/**
 * \brief Write sparse image data to eMMC storage.
 *
 * Writes one or more blocks of sparse image data to the target eMMC
 * partition, handling alignment and buffering when required.
 *
 * \param info   Sparse storage interface context.
 * \param blk    Starting block number relative to partition.
 * \param blkcnt Number of blocks to write.
 * \param buffer Pointer to source data buffer.
 *
 * \return Number of blocks written on success, negative value on failure.
 */
static lbaint_t sparse_write(struct sparse_storage *info,
                                lbaint_t blk, lbaint_t blkcnt, const void *buffer)
{
    uint64_t addr_in_bytes = (uint64_t)blk * SECTOR_SZ;
    uint64_t total_bytes = (uint64_t)blkcnt * SECTOR_SZ;
    if (total_bytes > UINT32_MAX) {
        LOG_ERROR(LOG_MOD_SYSTEM, "sparse_write: size overflow (blkcnt=%llu)\n",
                    (unsigned long long)blkcnt);
        return -1;
    }
    uint32_t size = (uint32_t)total_bytes;
    const uint32_t max_blk_size = BLK_SIZE;
    const uint8_t *src = (const uint8_t *)buffer;
    uint8_t *w_buf = (uint8_t *)&__sparse_buff_start;
    const uint8_t *write_ptr;

    if (size == 0U) {
        return blkcnt;
    }

    do {
        uint32_t curr_size = (size < max_blk_size) ? size : max_blk_size;

        if (((uintptr_t)src % SECTOR_SZ) == 0) {
            write_ptr = (const uint8_t *)(uintptr_t)DDR_REGION_MCU2SOC((uintptr_t)src);
        } else {
            if (dma_memcpy(DMA_0, w_buf, src, curr_size, dma_transfer_callback) != DMA_OK) {
                LOG_ERROR(LOG_MOD_SYSTEM, "dma_memcpy failed\n");
                return -1;
            }
            write_ptr = (const uint8_t *)(uintptr_t)DDR_REGION_MCU2SOC((uintptr_t)w_buf);
        }

        if (emmc_write_bytes(EMMC_INSTANCE_0, addr_in_bytes, curr_size, write_ptr) != 0) {
            LOG_ERROR(LOG_MOD_SYSTEM,"emmc_write_bytes error\n");
            return -1;
        }

        size -= curr_size;
        addr_in_bytes += curr_size;
        src += curr_size;
    } while (size > 0);

    return blkcnt;
}

/**
 * \brief Write fill pattern data to eMMC with large block size.
 *
 * Dedicated write function for sparse FILL chunks only.
 * Uses a larger block size (2MB) than the RAW path to reduce
 * the number of eMMC commands for large fill regions.
 *
 * The fill buffer is always at __sparse_buff_start which is
 * linker-aligned, so no DMA copy or alignment handling is needed.
 *
 * \param info   Sparse storage interface context.
 * \param blk    Starting block number relative to partition.
 * \param blkcnt Number of blocks to write.
 * \param buffer Pointer to fill pattern buffer (always aligned).
 *
 * \return Number of blocks written on success, negative value on failure.
 */
static lbaint_t sparse_write_fill(struct sparse_storage *info,
                                  lbaint_t blk, lbaint_t blkcnt, const void *buffer)
{
    uint64_t addr_in_bytes = (uint64_t)blk * SECTOR_SZ;
    uint64_t total_bytes = (uint64_t)blkcnt * SECTOR_SZ;
    if (total_bytes > UINT32_MAX) {
        LOG_ERROR(LOG_MOD_SYSTEM, "sparse_write_fill: size overflow (blkcnt=%llu)\n",
                    (unsigned long long)blkcnt);
        return -1;
    }
    uint32_t size = (uint32_t)total_bytes;
    const uint32_t max_fill_blk_size = FILL_BLK_SIZE;
    const uint8_t *src = (const uint8_t *)buffer;
    const uint8_t *write_ptr;

    if (size == 0U) {
        return blkcnt;
    }

    do {
        uint32_t curr_size = (size < max_fill_blk_size) ? size : max_fill_blk_size;
        write_ptr = (const uint8_t *)(uintptr_t)DDR_REGION_MCU2SOC((uintptr_t)src);

        if (emmc_write_bytes(EMMC_INSTANCE_0, addr_in_bytes, curr_size, write_ptr) != 0) {
            LOG_ERROR(LOG_MOD_SYSTEM, "emmc_write_bytes fill error\n");
            return -1;
        }

        size -= curr_size;
        addr_in_bytes += curr_size;
        src += curr_size;
    } while (size > 0);

    return blkcnt;
}

/**
 * \brief Reserve blocks in sparse image without writing data.
 *
 * Advances the write pointer for regions marked as "don't care"
 * in the sparse image.
 *
 * \param info   Sparse storage interface context.
 * \param blk    Starting block number.
 * \param blkcnt Number of blocks to reserve.
 *
 * \return Number of blocks reserved.
 */
static inline lbaint_t sparse_reserve(struct sparse_storage *info, lbaint_t blk, lbaint_t blkcnt)
{
    return blkcnt;
}

/**
 * \brief Report sparse image processing failure.
 *
 * Logs an error message describing the sparse processing failure.
 *
 * \param reason   Error description string.
 * \param response response buffer
 *
 * \return None.
 */
static inline void sparse_fail(const char *reason, char *response)
{
    (void)response;
    LOG_ERROR(LOG_MOD_SYSTEM, "Sparse Error: %s\n", reason);
}

/**
 * \brief Receive raw data from host interface.
 *
 * Wrapper around the active communication interface receive callback.
 *
 * \param dest Destination buffer to store received data.
 * \param len  Number of bytes to receive.
 *
 * \return Interface-specific status code.
 */
static inline int32_t raw_receive(void* dest, uint32_t len) {
    return interface.receive(dest, len);
}

/**
 * \brief Send raw data to host interface.
 *
 * Wrapper around the active communication interface send callback.
 *
 * \param src Pointer to data buffer to send.
 * \param len Number of bytes to send.
 *
 * \return Interface-specific status code.
 */
static inline int32_t raw_send(const void* src, uint32_t len) {
    return interface.send(src, len);
}

/**
 * \brief Deinitialize USB interface if currently active.
 *
 * Performs USB stack deinitialization to ensure a clean shutdown
 * before handing over control to Acore.
 *
 * This prevents USB re-enumeration or descriptor issues caused by
 * improper USB shutdown.
 *
 * \return None.
 */
static void usb_deinit_if_active(void)
{
    if (h_api_get_active_interface() == ACTIVE_INTERFACE_USB) {
        config_active_interface(ACTIVE_INTERFACE_LAST);
        usbd_int_set(0);
        (void)usb_all_uninstall();
    }
}

/**
 * \brief Handle READ_VERSION opcode.
 *
 * Returns SM firmware version and supported image ID to the host.
 *
 * \param opcode   Opcode identifier.
 * \param p_input  Pointer to input buffer.
 * \param p_output Pointer to output buffer.
 *
 * \return RC_SUCCESS on success.
 */
int usb_boot_read_version(uint8_t opcode, uint8_t *p_input, uint8_t* p_output) {
    h_api_header_t *req = (h_api_header_t*)p_input;
    h_api_header_t *resp = (h_api_header_t*)p_output;
    version_payload_t payload;

    init_response_header(req, resp);
    payload.version  = FW_VERSION;
    payload.image_id = IMAGE_ID_VALUE;
    resp->data_length = sizeof(payload);

    memcpy(&p_output[sizeof(h_api_header_t)], &payload, sizeof(payload));
    return RC_SUCCESS;
}

/**
 * \brief Handle eMMC service operations.
 *
 * Processes eMMC-related commands such as initialization, partition
 * switching, write (raw or sparse), read and erase.
 *
 * \param id       Opcode identifier.
 * \param p_input  Pointer to input command buffer.
 * \param p_output Pointer to response buffer.
 *
 * \return 0 on success, negative value on failure.
 */
int usb_emmc_service_handler(uint8_t id, uint8_t* p_input, uint8_t* p_output){
    if (!p_input || !p_output) {
        LOG_ERROR(LOG_MOD_SYSTEM,
                  "NULL buffer (in=%p out=%p)",
                  p_input, p_output);
        return RC_FAILURE;
    }
    int32_t rc_val = RC_SUCCESS;
    h_api_header_t *req = (h_api_header_t*)p_input;
    h_api_header_t *resp = (h_api_header_t*)p_output;
    uint8_t *payload = &p_input[sizeof(h_api_header_t)];
    flash_hdr32_t fh;
    boot_hdr32_t hdr;
    uint64_t addr_in_bytes = 0;
    uint64_t size_in_bytes = 0;
    uint32_t service = 0;

    init_response_header(req, resp);

    if (req->data_length < sizeof(boot_hdr32_t)) {
        LOG_ERROR(LOG_MOD_SYSTEM,
                    "EMMC: header payload too small (%u < %u)\n",
                    req->data_length, (uint32_t)sizeof(boot_hdr32_t));
        rc_val = RC_INVALID_HEADER;
        resp->data_length = sizeof(rc_val);
        memcpy(&p_output[sizeof(h_api_header_t)], &rc_val, sizeof(rc_val));
        return RC_FAILURE;
    }

    memcpy(&hdr, payload, sizeof(hdr));
    memset(&fh, 0, sizeof(fh));

    fh.sync1       = hdr.sync1;
    fh.sync2       = hdr.sync2;
    fh.service     = hdr.service;
    fh.opcode      = hdr.opcode;
    fh.placeholder = hdr.placeholder;
    fh.service_num = hdr.num_words1;
    fh.param1      = hdr.num_words2;
    fh.param2      = hdr.im_addr;
    fh.param3      = hdr.img_type;
    fh.param4      = hdr.flags;
    fh.reserved    = 0;

    service = fh.service_num;

    resp->data_length = 4;

    addr_in_bytes = (uint64_t)fh.param1 * SECTOR_SZ;
    size_in_bytes = (uint64_t)fh.param2 * SECTOR_SZ;

    /* Initialize eMMC */
    if (service == EMMC_SVC_INIT) {
        int rc = emmc_init(EMMC_INSTANCE_0);

        rc_val = (rc == EMMC_OK) ? RC_SUCCESS : RC_FAILURE;
        memcpy(&p_output[sizeof(h_api_header_t)], &rc_val, sizeof(rc_val));
        return rc;
    }

    if (service == EMMC_SVC_BOOT_PT) {
        int rc = emmc_switch_bootpart(EMMC_INSTANCE_0, fh.param1, fh.param2);

        rc_val = (rc == EMMC_OK) ? RC_SUCCESS : RC_FAILURE;
        memcpy(&p_output[sizeof(h_api_header_t)], &rc_val, sizeof(rc_val));
        return (rc == 0) ? 0 : -1;
    }

    /* Switch Partition */
    if (service == EMMC_SVC_SWITCH_PART) {
        int rc = emmc_switch_part(EMMC_INSTANCE_0, fh.param1);

        rc_val = (rc == EMMC_OK) ? RC_SUCCESS : RC_FAILURE;
        memcpy(&p_output[sizeof(h_api_header_t)], &rc_val, sizeof(rc_val));
        return (rc == 0) ? 0 : -1;
    }

    if (size_in_bytes > UINT32_MAX) {
        LOG_ERROR(LOG_MOD_SYSTEM, "EMMC: size_in_bytes 0x%llX exceeds UINT32_MAX\n",
                    (unsigned long long)size_in_bytes);
        rc_val = RC_FAILURE;
        memcpy(&p_output[sizeof(h_api_header_t)], &rc_val, sizeof(rc_val));
        return RC_FAILURE;
    }

    /* Read Partition */
    if (service == EMMC_SVC_READ) {
        uint8_t *pImage = (uint8_t *)&__img_buff_start;
        uint8_t *dma_buf = (uint8_t *)DDR_REGION_MCU2SOC((uintptr_t)pImage);

        emmc_status_en rc = emmc_read_bytes(EMMC_INSTANCE_0, addr_in_bytes, (uint32_t)size_in_bytes, dma_buf);

        rc_val = (rc == EMMC_OK) ? RC_SUCCESS : RC_FAILURE;
        memcpy(&p_output[sizeof(h_api_header_t)], &rc_val, sizeof(rc_val));
        return (rc == EMMC_OK) ? 0 : -1;
    }
    /* Write Partition */
    if (service == EMMC_SVC_WRITE) {
        uint8_t *pImage = (uint8_t *)&__img_buff_start;
        const uint8_t *dma_buf = (const uint8_t *)DDR_REGION_MCU2SOC((uintptr_t)pImage);

        sparse_header_t *sparse_hdr = (sparse_header_t *)pImage;
        int write_rc = -1;
        static struct pt_info pi;
        static struct sparse_storage sparse;

        if ((sparse_hdr->magic == SPARSE_HEADER_MAGIC) || (g_sparse_streaming_active)) {
            if (!g_sparse_streaming_active) {
                pi.start_lba = (uint64_t)fh.param1;
                pi.cnt       = (uint64_t)fh.param3;

                if ((pi.cnt > 0) &&
                    ((pi.start_lba != g_last_erased_lba) || (pi.cnt != g_last_erased_cnt))) {
                    emmc_status_en erase_rc = emmc_erase_bytes(EMMC_INSTANCE_0,
                                                               pi.start_lba * SECTOR_SZ,
                                                               pi.cnt * SECTOR_SZ);
                    if (erase_rc != EMMC_OK) {
                        LOG_ERROR(LOG_MOD_SYSTEM, "EMMC: sparse erase failed rc=%d\n", erase_rc);
                        rc_val = RC_FAILURE;
                        memcpy(&p_output[sizeof(h_api_header_t)], &rc_val, sizeof(rc_val));
                        return RC_FAILURE;
                    }
                    g_last_erased_lba = pi.start_lba;
                    g_last_erased_cnt = pi.cnt;
                }

                memset(&sparse, 0, sizeof(sparse));
                sparse.blksz = SECTOR_SZ;
                sparse.start = pi.start_lba;
                sparse.size = pi.cnt;
                sparse.priv = &pi;
                sparse.write = sparse_write;
                sparse.write_fill = sparse_write_fill;
                sparse.reserve = sparse_reserve;
                sparse.mssg = sparse_fail;

                write_sparse_image_streamed_init(&g_sparse_state);
                g_sparse_streaming_active = 1;
            }

            sparse_buf_t buf = { .data = (const uint8_t *)pImage, .len = size_in_bytes, .pos = 0 };
            int rc = write_sparse_image_streamed_step(&sparse, &g_sparse_state, &buf, NULL);

            if (rc == SPARSE_OK && sparse_stream_done(&g_sparse_state)) {
                uint64_t bytes_written;
                uint32_t total_blocks;
                sparse_stream_stats(&g_sparse_state, &bytes_written, &total_blocks);

                g_sparse_streaming_active = 0;
                write_rc = EMMC_OK;
            } else if (rc == SPARSE_OK || rc == SPARSE_NEED_MORE) {
                write_rc = EMMC_OK;
            } else {
                write_rc = -1;
                g_sparse_streaming_active = 0;
            }
        } else {
            write_rc = emmc_write_bytes(EMMC_INSTANCE_0, addr_in_bytes, (uint32_t)size_in_bytes, dma_buf);
        }

        rc_val = (write_rc == EMMC_OK) ? RC_SUCCESS : RC_FAILURE;
        memcpy(&p_output[sizeof(h_api_header_t)], &rc_val, sizeof(rc_val));
        return (write_rc == EMMC_OK) ? 0 : -1;
    }

    /* Erase Partition */
    if (service == EMMC_SVC_ERASE) {
        emmc_status_en rc = emmc_erase_bytes(EMMC_INSTANCE_0, addr_in_bytes, size_in_bytes);
        rc_val = (rc == EMMC_OK) ? RC_SUCCESS : RC_FAILURE;
        memcpy(&p_output[sizeof(h_api_header_t)], &rc_val, sizeof(rc_val));
        return (rc == EMMC_OK) ? 0 : -1;
    }

    LOG_ERROR(LOG_MOD_SYSTEM, "EMMC: Unsupported service %u\n", service);
    rc_val = RC_FAILURE;
    memcpy(&p_output[sizeof(h_api_header_t)], &rc_val, sizeof(rc_val));
    return RC_FAILURE;
}

/**
 * \brief Verify and trigger execution of Acore images.
 *
 * Sends the downloaded Acore images for verification and
 * executes the Acore images
 *
 * \param opcode   Opcode identifier.
 * \param p_input  Pointer to input buffer.
 * \param p_output Pointer to output buffer.
 *
 * \return rc
 */
int usb_run_a_core_img(uint8_t opcode, uint8_t *p_input, uint8_t *p_output) {
    int rc;
    verify_msg_t msg = {0};
    h_api_header_t *resp = (h_api_header_t *)p_output;
    msg.image_ptr = g_image_ptr;
    resp->data_length = 4;

    if (g_img_hdr_ptr == NULL || g_image_ptr == NULL) {
        LOG_ERROR(LOG_MOD_SYSTEM, "RUN: image not downloaded\n");
        int rc_err = RC_FAILURE;
        resp->data_length = 4;
        memcpy(&p_output[sizeof(h_api_header_t)], &rc_err, sizeof(rc_err));
        return RC_FAILURE;
    }

    if (g_img_hdr_ptr->Image_ID == IMAGE_ID_UBOOT) {
        msg.image_id    = g_img_hdr_ptr->Image_ID;
        msg.payload_ptr = g_image_ptr + g_img_pos;
    }
    else if (g_img_hdr_ptr->Image_ID == IMAGE_ID_OPTEE_CONTAINER_HEADER) {
        msg.image_id    = g_img_hdr_ptr->Image_ID;
        msg.payload_ptr = g_image_ptr + g_img_pos;
        usb_deinit_if_active();
    }
    else {
        LOG_INFO(LOG_MOD_SYSTEM, "Image type is GPT/RAW");
        msg.image_id    = g_img_hdr_ptr->Image_ID;
        msg.payload_ptr = g_image_ptr;
        usb_deinit_if_active();
    }
    xQueueSend(verify_queue, &msg, portMAX_DELAY);
    if (xSemaphoreTake(verify_done_sem, pdMS_TO_TICKS(10000)) == pdPASS) {
        rc = g_verify_result;
    } else {
        rc = -1;  // timeout error
    }
    memcpy(&p_output[sizeof(h_api_header_t)], &rc, sizeof(rc));
    return rc;
}

/**
 * \brief Write a return code into the xSPI response payload.
 *
 * Writes the 32-bit service return code immediately after the host API
 * response header. This helper centralizes the response payload update used
 * by all xSPI helper handlers.
 *
 * \param p_output Pointer to response buffer.
 * \param rc_val   Return code value to write into the response payload.
 *
 * \return None.
 */
static void xspi_write_rc(uint8_t *p_output, int32_t rc_val)
{
    memcpy(&p_output[sizeof(h_api_header_t)], &rc_val, sizeof(rc_val));
}

/**
 * \brief Get the xSPI NOR flash capacity in bytes.
 *
 * Reads the JEDEC ID from the xSPI NOR flash and derives the total flash
 * capacity from the JEDEC density exponent. The calculated capacity is
 * returned through chip_size_out.
 *
 * The density exponent is validated before use to avoid invalid shifts.
 *
 * \param chip_size_out Pointer to variable that receives the flash capacity
 *                      in bytes.
 *
 * \return RC_SUCCESS on success, RC_FAILURE on failure.
 */
static int xspi_get_flash_capacity_bytes(uint32_t *chip_size_out)
{
    uint32_t jedec_id = 0;
    flash_status_en rc = flash_read_jedec_id(FLASH_INSTANCE_0, 0, &jedec_id);
    if (rc != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: JEDEC ID read failed rc=%d\n", rc);
        return RC_FAILURE;
    }

    uint8_t capacity_byte = (uint8_t)((jedec_id >> 16) & 0xFF);
    if (capacity_byte >= 32U) {
        LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: invalid JEDEC density exponent %u\n", capacity_byte);
        return RC_FAILURE;
    }

    /* TODO: Replace JEDEC density-byte based capacity calculation with SFDP parsing
     * or a supported-device JEDEC ID table to handle vendor-specific encodings. */
    *chip_size_out = (uint32_t)(1UL << capacity_byte);
    return RC_SUCCESS;
}

/**
 * \brief Validate an xSPI NOR flash byte range.
 *
 * Validates that the requested byte range lies within the detected xSPI NOR
 * flash capacity. The flash capacity is determined from the JEDEC ID before
 * checking the requested offset and size.
 *
 * On validation failure, this helper writes RC_FAILURE into the response
 * payload.
 *
 * \param offset   Byte offset into xSPI flash.
 * \param size     Number of bytes in the requested operation.
 * \param p_output Pointer to response buffer.
 *
 * \return RC_SUCCESS if the range is valid, RC_FAILURE otherwise.
 */
static int xspi_validate_range(uint32_t offset, uint32_t size, uint8_t *p_output)
{
    uint32_t chip_size = 0;
    int32_t rc_val = RC_FAILURE;

    if (xspi_get_flash_capacity_bytes(&chip_size) != RC_SUCCESS) {
        xspi_write_rc(p_output, rc_val);
        return RC_FAILURE;
    }

    if (offset >= chip_size) {
        LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: offset out of range (0x%X >= 0x%X)\n",
                    offset, chip_size);
        xspi_write_rc(p_output, rc_val);
        return RC_FAILURE;
    }

    if (size > (chip_size - offset)) {
        LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: range exceeds flash (offset=0x%X size=0x%X cap=0x%X)\n",
                    offset, size, chip_size);
        xspi_write_rc(p_output, rc_val);
        return RC_FAILURE;
    }

    return RC_SUCCESS;
}

/**
 * \brief Handle xSPI NOR flash initialization service.
 *
 * Initializes the xSPI flash controller using flash_init(). Direct mode
 * configuration is intentionally deferred to WRITE so that STIG-based erase
 * operations can run while the controller is still unlocked.
 *
 * \param p_output Pointer to response buffer.
 *
 * \return RC_SUCCESS on success, RC_FAILURE on failure.
 */
static int xspi_handle_init(uint8_t *p_output)
{
    int32_t rc_val = RC_SUCCESS;

    flash_status_en rc = flash_init(FLASH_INSTANCE_0, 0, SPI_NOR);
    if (rc != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: flash_init failed rc=%d\n", rc);
        rc_val = RC_FAILURE;
        xspi_write_rc(p_output, rc_val);
        return RC_FAILURE;
    }

    /* flash_configure_direct_mode() is deferred to XSPI_SVC_WRITE so that
     * the STIG-based erase runs on an unlocked controller. */
    LOG_INFO(LOG_MOD_SYSTEM, "XSPI: INIT OK\n");
    xspi_write_rc(p_output, rc_val);
    return RC_SUCCESS;
}

/**
 * \brief Handle xSPI NOR flash erase service.
 *
 * For images that support dual-partition layout (SM, U-Boot, OP-TEE), erases
 * both partition A and B at offsets resolved from the flash partition table.
 * For all other image types, erases the requested byte range directly.
 *
 * The erase size must be non-zero and 4KB-aligned. The offset must also be
 * 4KB-aligned for non-partitioned images.
 *
 * \param offset   Byte offset into xSPI flash (used for non-partitioned images).
 * \param size     Number of bytes to erase.
 * \param p_output Pointer to response buffer.
 *
 * \return RC_SUCCESS on success, RC_FAILURE on failure.
 */
static int xspi_handle_erase(uint32_t offset, uint32_t size, uint8_t *p_output)
{
    int32_t rc_val = RC_SUCCESS;

    if (size == 0U) {
        LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: ERASE size must be non-zero\n");
        rc_val = RC_FAILURE;
        xspi_write_rc(p_output, rc_val);
        return RC_FAILURE;
    }

    imager_header_t *img_hdr = (imager_header_t *)(&__img_buff_start);
    flash_status_en rc = FLASH_DRIVER_OK;

    if (xspi_is_partitioned_subimage(img_hdr->Image_ID)) {
        /* Partitioned images: erase both A and B at offsets from flash partition table. */
        flash_status_en dm_rc = flash_configure_direct_mode(FLASH_INSTANCE_0);
        if (dm_rc != FLASH_DRIVER_OK) {
            LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: ERASE direct mode failed rc=%d\n", dm_rc);
            rc_val = RC_FAILURE;
            xspi_write_rc(p_output, rc_val);
            return RC_FAILURE;
        }

        if (get_flash_partition_info() != 0) {
            LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: ERASE partition info unavailable\n");
            rc_val = RC_FAILURE;
            xspi_write_rc(p_output, rc_val);
            return RC_FAILURE;
        }

        uint32_t offset_a = get_image_offset_for_partition(0, img_hdr->Image_ID);
        uint32_t offset_b = get_image_offset_for_partition(1, img_hdr->Image_ID);

        if (offset_a == 0 || offset_b == 0) {
            LOG_ERROR(LOG_MOD_SYSTEM,
                      "XSPI: ERASE partition offsets not found for image 0x%X (A=0x%X B=0x%X)\n",
                      img_hdr->Image_ID, offset_a, offset_b);
            rc_val = RC_FAILURE;
            xspi_write_rc(p_output, rc_val);
            return RC_FAILURE;
        }

        LOG_INFO(LOG_MOD_SYSTEM, "XSPI: ERASE partition A image=0x%X offset=0x%X size=0x%X\n",
                 img_hdr->Image_ID, offset_a, size);
        flash_status_en rc_a = flash_erase(FLASH_INSTANCE_0, offset_a, size);

        LOG_INFO(LOG_MOD_SYSTEM, "XSPI: ERASE partition B image=0x%X offset=0x%X size=0x%X\n",
                 img_hdr->Image_ID, offset_b, size);
        flash_status_en rc_b = flash_erase(FLASH_INSTANCE_0, offset_b, size);

        rc = (rc_a != FLASH_DRIVER_OK) ? rc_a :
             (rc_b != FLASH_DRIVER_OK) ? rc_b : FLASH_DRIVER_OK;

        if (rc != FLASH_DRIVER_OK) {
            LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: ERASE failed (rc_a=%d rc_b=%d)\n", rc_a, rc_b);
        }
    } else {
        /* Non-partitioned images: validate alignment and range, then erase directly. */
        if ((offset % XSPI_NOR_ERASE_ALIGN) != 0U || (size % XSPI_NOR_ERASE_ALIGN) != 0U) {
            LOG_ERROR(LOG_MOD_SYSTEM,
                      "XSPI: ERASE requires 4KB-aligned offset/size (off=0x%X size=0x%X)\n",
                      offset, size);
            rc_val = RC_FAILURE;
            xspi_write_rc(p_output, rc_val);
            return RC_FAILURE;
        }

        if (xspi_validate_range(offset, size, p_output) != RC_SUCCESS) {
            return RC_FAILURE;
        }

        LOG_INFO(LOG_MOD_SYSTEM, "XSPI: ERASE keeping requested offset for non-subimage "
                 "header 0x%X offset=0x%X size=0x%X\n", img_hdr->Image_ID, offset, size);

        rc = flash_erase(FLASH_INSTANCE_0, offset, size);
    }

    if (rc != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: flash_erase failed rc=%d\n", rc);
    } else {
        LOG_INFO(LOG_MOD_SYSTEM, "XSPI: ERASE OK\n");
    }

    rc_val = (rc == FLASH_DRIVER_OK) ? RC_SUCCESS : RC_FAILURE;
    xspi_write_rc(p_output, rc_val);
    return (rc == FLASH_DRIVER_OK) ? RC_SUCCESS : RC_FAILURE;
}

/**
 * \brief Handle xSPI NOR flash write service.
 *
 * For images that support dual-partition layout (SM, U-Boot, OP-TEE), writes
 * the downloaded image to both partition A and B at offsets resolved from the
 * flash partition table.
 * For all other image types, writes to the requested byte offset directly.
 *
 * Direct mode is configured before any flash_write() call. The write size
 * must be non-zero and must not exceed the last downloaded image size for
 * non-partitioned writes.
 *
 * \param offset   Byte offset into xSPI flash (used for non-partitioned images).
 * \param size     Number of bytes to write.
 * \param p_output Pointer to response buffer.
 *
 * \return RC_SUCCESS on success, RC_FAILURE on failure.
 */
static int xspi_handle_write(uint32_t offset, uint32_t size, uint8_t *p_output)
{
    int32_t rc_val = RC_SUCCESS;

    if (g_image_ptr == NULL) {
        LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: WRITE with no prior download\n");
        rc_val = RC_FAILURE;
        xspi_write_rc(p_output, rc_val);
        return rc_val;
    }
    uint8_t *pImage = g_image_ptr;

    if (size == 0U) {
        LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: WRITE size must be non-zero\n");
        rc_val = RC_FAILURE;
        xspi_write_rc(p_output, rc_val);
        return RC_FAILURE;
    }

    flash_status_en rc = flash_configure_direct_mode(FLASH_INSTANCE_0);
    if (rc != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: flash_configure_direct_mode failed rc=%d\n", rc);
        rc_val = RC_FAILURE;
        xspi_write_rc(p_output, rc_val);
        return RC_FAILURE;
    }

    imager_header_t *img_hdr = (imager_header_t *)pImage;

    if (xspi_is_partitioned_subimage(img_hdr->Image_ID)) {
        /* Partitioned images: write both A and B at offsets from flash partition table. */
        if (get_flash_partition_info() != 0) {
            LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: WRITE partition info unavailable\n");
            rc_val = RC_FAILURE;
            xspi_write_rc(p_output, rc_val);
            return RC_FAILURE;
        }

        uint32_t offset_a = get_image_offset_for_partition(0, img_hdr->Image_ID);
        uint32_t offset_b = get_image_offset_for_partition(1, img_hdr->Image_ID);

        if (offset_a == 0 || offset_b == 0) {
            LOG_ERROR(LOG_MOD_SYSTEM,
                      "XSPI: WRITE partition offsets not found for image 0x%X (A=0x%X B=0x%X)\n",
                      img_hdr->Image_ID, offset_a, offset_b);
            rc_val = RC_FAILURE;
            xspi_write_rc(p_output, rc_val);
            return RC_FAILURE;
        }

        LOG_INFO(LOG_MOD_SYSTEM, "XSPI: WRITE partition A image=0x%X offset=0x%X size=0x%X\n",
                 img_hdr->Image_ID, offset_a, size);
        flash_status_en rc_a = flash_write(FLASH_INSTANCE_0, offset_a, pImage, size);

        LOG_INFO(LOG_MOD_SYSTEM, "XSPI: WRITE partition B image=0x%X offset=0x%X size=0x%X\n",
                 img_hdr->Image_ID, offset_b, size);
        flash_status_en rc_b = flash_write(FLASH_INSTANCE_0, offset_b, pImage, size);

        rc = (rc_a != FLASH_DRIVER_OK) ? rc_a :
             (rc_b != FLASH_DRIVER_OK) ? rc_b : FLASH_DRIVER_OK;

        if (rc != FLASH_DRIVER_OK) {
            LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: WRITE failed (rc_a=%d rc_b=%d)\n", rc_a, rc_b);
        }
    } else {
        /* Non-partitioned images: validate size against download, then write directly. */
        if (size > g_last_download_size) {
            LOG_ERROR(LOG_MOD_SYSTEM,
                      "XSPI: WRITE exceeds downloaded image size (size=%u downloaded=%u)\n",
                      size, g_last_download_size);
            rc_val = RC_FAILURE;
            xspi_write_rc(p_output, rc_val);
            return RC_FAILURE;
        }

        if (xspi_validate_range(offset, size, p_output) != RC_SUCCESS) {
            return RC_FAILURE;
        }

        LOG_INFO(LOG_MOD_SYSTEM, "XSPI: WRITE keeping requested offset for non-subimage "
                 "header 0x%X offset=0x%X size=0x%X\n", img_hdr->Image_ID, offset, size);

        rc = flash_write(FLASH_INSTANCE_0, offset, pImage, size);
    }

    if (rc != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: flash_write failed rc=%d\n", rc);
    } else {
        LOG_INFO(LOG_MOD_SYSTEM, "XSPI: WRITE OK\n");
    }

    rc_val = (rc == FLASH_DRIVER_OK) ? RC_SUCCESS : RC_FAILURE;
    xspi_write_rc(p_output, rc_val);
    return (rc == FLASH_DRIVER_OK) ? RC_SUCCESS : RC_FAILURE;
}

/**
 * \brief Send xSPI READ acknowledgement to the host.
 *
 * Builds and sends an ACK response before streaming read data to the host.
 * The ACK contains the boot sync bytes, original service/opcode values, and
 * a success return code payload.
 *
 * \param req Pointer to input host API request header.
 *
 * \return RC_SUCCESS on success, RC_FAILURE on failure.
 */
static int xspi_send_read_ack(const h_api_header_t *req)
{
    int32_t rc_val = RC_SUCCESS;
    uint8_t ack_buf[sizeof(h_api_header_t) + sizeof(rc_val)];
    h_api_header_t *hdr = (h_api_header_t *)ack_buf;

    init_response_header(req, hdr);
    hdr->data_length = sizeof(rc_val);
    memcpy(&ack_buf[sizeof(h_api_header_t)], &rc_val, sizeof(rc_val));

    if (raw_send(ack_buf, sizeof(ack_buf)) != HOST_API_RC_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: READ ack failed\n");
        return RC_FAILURE;
    }

    return RC_SUCCESS;
}

static int xspi_send_read_final_status(const h_api_header_t *req, int32_t rc_val)
{
    uint8_t final_buf[sizeof(h_api_header_t) + sizeof(rc_val)];
    h_api_header_t *hdr = (h_api_header_t *)final_buf;

    init_response_header(req, hdr);
    hdr->data_length = sizeof(rc_val);
    memcpy(&final_buf[sizeof(h_api_header_t)], &rc_val, sizeof(rc_val));

    if (raw_send(final_buf, sizeof(final_buf)) != HOST_API_RC_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: READ final status send failed\n");
        return RC_FAILURE;
    }

    return RC_SUCCESS;
}

/**
 * \brief Handle xSPI NOR flash read service.
 *
 * Reads a byte-addressed region from xSPI NOR flash and streams the data to
 * the host in fixed-size chunks. An ACK is sent before the data stream begins.
 *
 * Direct mode is configured before reading. The read size must be non-zero.
 * Chunked streaming avoids loading the full image into RAM and prevents large
 * read buffer overflows.
 *
 * \param req      Pointer to input host API request header.
 * \param resp     Pointer to output host API response header.
 * \param offset   Byte offset into xSPI flash.
 * \param size     Number of bytes to read.
 * \param p_output Pointer to response buffer.
 *
 * \return RC_SUCCESS on success, RC_FAILURE on failure.
 */
static int xspi_handle_read(const h_api_header_t *req, h_api_header_t *resp, uint32_t offset,
                             uint32_t size, uint8_t *p_output)
{
    int32_t rc_val = RC_SUCCESS;
    uint8_t *chunk_buf = (uint8_t *)&__img_buff_start;

    if (size == 0U) {
        LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: READ size must be non-zero\n");
        rc_val = RC_FAILURE;
        xspi_write_rc(p_output, rc_val);
        return RC_FAILURE;
    }
    if (xspi_validate_range(offset, size, p_output) != RC_SUCCESS) {
        return RC_FAILURE;
    }

    LOG_INFO(LOG_MOD_SYSTEM, "XSPI: READ offset=0x%X size=0x%X\n", offset, size);

    flash_status_en dm_rc = flash_configure_direct_mode(FLASH_INSTANCE_0);
    if (dm_rc != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: flash_configure_direct_mode failed rc=%d\n", dm_rc);
        rc_val = RC_FAILURE;
        xspi_write_rc(p_output, rc_val);
        return RC_FAILURE;
    }

    /* Phase 1: ACK tells host data stream is starting. Host may receive this
     * even if a later flash read fails; the final status (phase 2) is the
     * authoritative result. Protocol requires both phases to be sent. */
    if (xspi_send_read_ack(req) != RC_SUCCESS) {
        rc_val = RC_FAILURE;
        xspi_write_rc(p_output, rc_val);
        return RC_FAILURE;
    }

    /* Read flash and stream to host in 64KB chunks. */
    const uint32_t IO_CHUNK = 64 * 1024;
    uint32_t cur_offset = offset;
    uint32_t remaining  = size;

    while (remaining > 0U) {
        uint32_t chunk_sz = (remaining < IO_CHUNK) ? remaining : IO_CHUNK;

        flash_status_en frc = flash_read(FLASH_INSTANCE_0, cur_offset, chunk_buf, chunk_sz);
        if (frc != FLASH_DRIVER_OK) {
            LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: flash_read failed at offset 0x%X rc=%d\n",
                        cur_offset, frc);
            rc_val = RC_FAILURE;
            break;
        }

        if (raw_send(chunk_buf, chunk_sz) != HOST_API_RC_OK) {
            LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: READ send failed at offset 0x%X\n", cur_offset);
            rc_val = RC_FAILURE;
            break;
        }

        if (cur_offset > (UINT32_MAX - chunk_sz)) {
            LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: READ offset overflow\n");
            rc_val = RC_FAILURE;
            break;
        }

        cur_offset += chunk_sz;
        remaining  -= chunk_sz;
    }

    if (rc_val == RC_SUCCESS) {
        LOG_INFO(LOG_MOD_SYSTEM, "XSPI: READ stream OK\n");
    }

    if (xspi_send_read_final_status(req, rc_val) != RC_SUCCESS) {
        LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: READ final status send failed\n");
        rc_val = RC_FAILURE;
    }
    resp->data_length = sizeof(rc_val);
    xspi_write_rc(p_output, rc_val);
    return rc_val;
}

/**
 * \brief Handle xSPI NOR flash JEDEC ID read service.
 *
 * Reads the JEDEC ID from the xSPI NOR flash and returns both the operation
 * status and JEDEC ID in the response payload.
 *
 * Response payload format:
 * - int32_t  rc_val
 * - uint32_t jedec_id
 *
 * \param resp     Pointer to output host API response header.
 * \param p_output Pointer to response buffer.
 *
 * \return RC_SUCCESS on success, RC_FAILURE on failure.
 */
static int xspi_handle_jedec_id(h_api_header_t *resp, uint8_t *p_output)
{
    int32_t rc_val = RC_SUCCESS;
    uint32_t jedec_id = 0;

    flash_status_en rc = flash_read_jedec_id(FLASH_INSTANCE_0, 0, &jedec_id);
    if (rc != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: JEDEC ID read failed rc=%d\n", rc);
        rc_val = RC_FAILURE;
        resp->data_length = sizeof(rc_val);
        xspi_write_rc(p_output, rc_val);
        return RC_FAILURE;
    }

    LOG_INFO(LOG_MOD_SYSTEM, "XSPI: JEDEC ID=0x%06X\n", jedec_id);

    resp->data_length = sizeof(rc_val) + sizeof(jedec_id);
    memcpy(&p_output[sizeof(h_api_header_t)],                  &rc_val,   sizeof(rc_val));
    memcpy(&p_output[sizeof(h_api_header_t) + sizeof(rc_val)], &jedec_id, sizeof(jedec_id));

    return 0;
}

/**
 * \brief Handle xSPI NOR flash chip erase service.
 *
 * Reads the JEDEC ID to determine the flash density, calculates the full chip
 * size, and erases the entire xSPI NOR flash device from offset zero.
 *
 * The density byte is treated as an exponent for calculating chip size. The
 * exponent is validated before use to avoid invalid shifts.
 *
 * \param p_output Pointer to response buffer.
 *
 * \return RC_SUCCESS on success, RC_FAILURE on failure.
 */
static int xspi_handle_chip_erase(uint8_t *p_output)
{
    int32_t rc_val = RC_SUCCESS;
    uint32_t chip_size = 0;
    flash_status_en rc;

    if (xspi_get_flash_capacity_bytes(&chip_size) != RC_SUCCESS) {
        rc_val = RC_FAILURE;
        xspi_write_rc(p_output, rc_val);
        return rc_val;
    }

    LOG_INFO(LOG_MOD_SYSTEM, "XSPI: CHIP_ERASE size=0x%X (%u MB)\n",
             chip_size, chip_size / (1024 * 1024));

    /* No dedicated full-chip erase API is exposed by flash.h for NOR. */
    rc = flash_erase(FLASH_INSTANCE_0, 0, chip_size);
    if (rc != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: CHIP_ERASE failed rc=%d\n", rc);
        rc_val = RC_FAILURE;
    } else {
        LOG_INFO(LOG_MOD_SYSTEM, "XSPI: CHIP_ERASE OK\n");
        rc_val = RC_SUCCESS;
    }

    xspi_write_rc(p_output, rc_val);
    return (rc_val == RC_SUCCESS) ? RC_SUCCESS : RC_FAILURE;
}

/**
 * \brief Handle xSPI NOR flash service operations.
 *
 * Processes xSPI-related commands: initialization, erase, write (raw only),
 * read, JEDEC ID read, and chip erase. Unlike the eMMC handler, addressing is
 * byte-based (no LBA conversion) and sparse images are not supported.
 *
 * On INIT: flash_init() initialises the controller. flash_configure_direct_mode()
 * is deferred to WRITE so the STIG-based erase runs on an unlocked controller.
 *
 * On WRITE: the image must have been previously downloaded to
 * __img_buff_start via OPCODE_DOWNLOAD.
 *
 * \param id       Opcode identifier.
 * \param p_input  Pointer to input command buffer.
 * \param p_output Pointer to response buffer.
 *
 * \return RC_SUCCESS on success, RC_FAILURE on failure.
 */
int usb_xspi_service_handler(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
    (void)id;

    if (!p_input || !p_output) {
        LOG_ERROR(LOG_MOD_SYSTEM, "NULL buffer (in=%p out=%p)\n", p_input, p_output);
        return RC_FAILURE;
    }

    int32_t rc_val = RC_SUCCESS;
    h_api_header_t *req = (h_api_header_t*)p_input;
    uint8_t *payload = &p_input[sizeof(h_api_header_t)];
    flash_hdr32_t fh;
    boot_hdr32_t hdr;
    uint32_t offset  = 0;
    uint32_t size    = 0;
    uint32_t service = 0;

    h_api_header_t *resp = (h_api_header_t*)p_output;

    if (req->data_length < sizeof(boot_hdr32_t)) {
        LOG_ERROR(LOG_MOD_SYSTEM,
                    "XSPI: header payload too small (%u < %u)\n",
                    req->data_length, (uint32_t)sizeof(boot_hdr32_t));
        init_response_header(req, resp);
        rc_val = RC_INVALID_HEADER;
        resp->data_length = sizeof(rc_val);
        xspi_write_rc(p_output, rc_val);
        return RC_FAILURE;
    }

    memcpy(&hdr, payload, sizeof(hdr));
    memset(&fh, 0, sizeof(fh));

    fh.sync1       = hdr.sync1;
    fh.sync2       = hdr.sync2;
    fh.service     = hdr.service;
    fh.opcode      = hdr.opcode;
    fh.placeholder = hdr.placeholder;
    fh.service_num = hdr.num_words1;
    fh.param1      = hdr.num_words2;  /* byte offset into xSPI flash */
    fh.param2      = hdr.im_addr;     /* byte size of the operation  */
    fh.reserved    = 0;

    service = fh.service_num;
    offset  = fh.param1;
    size    = fh.param2;

    init_response_header(req, resp);
    resp->data_length = sizeof(rc_val);

    switch (service) {
    case XSPI_SVC_INIT:
        return xspi_handle_init(p_output);

    case XSPI_SVC_ERASE:
        return xspi_handle_erase(offset, size, p_output);

    case XSPI_SVC_WRITE:
        return xspi_handle_write(offset, size, p_output);

    case XSPI_SVC_READ:
        return xspi_handle_read(req, resp, offset, size, p_output);

    case XSPI_SVC_JEDEC_ID:
        return xspi_handle_jedec_id(resp, p_output);

    case XSPI_SVC_CHIP_ERASE:
        return xspi_handle_chip_erase(p_output);

    default:
        LOG_ERROR(LOG_MOD_SYSTEM, "XSPI: Unsupported service %u\n", service);
        rc_val = RC_FAILURE;
        xspi_write_rc(p_output, rc_val);
        return RC_FAILURE;
    }
}

/**
 * \brief Handle DOWNLOAD opcode (0x12).
 *
 * Receives an image from the host, acknowledges readiness, downloads
 * the image payload to the specified destination address, and prepares
 * it for verification or execution or further operation like flashing.
 *
 * \param id       Opcode identifier.
 * \param p_input  Pointer to input command buffer.
 * \param p_output Pointer to response buffer.
 *
 * \return RC_SUCCESS on success, RC_FAILURE on failure.
 */
int usb_boot_download_opcode(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
    if (!p_input || !p_output) {
        LOG_ERROR(LOG_MOD_SYSTEM, "NULL buffer (in=%p out=%p)",
                    p_input, p_output);
        return RC_FAILURE;
    }

    int32_t rc = RC_SUCCESS;
    h_api_header_t *req = (h_api_header_t*)p_input;
    uint32_t payload_len = req->data_length;
    uint8_t *payload = &p_input[sizeof(h_api_header_t)];
    boot_hdr32_t hdr;
    uint32_t total_size = 0;
    uint32_t dest_addr = 0;
    uint8_t ack_buf[sizeof(h_api_header_t) + 4];
    h_api_header_t *ack_hdr = (h_api_header_t *)ack_buf;
    h_api_header_t *resp = (h_api_header_t*)p_output;
    init_response_header(req, resp);

    if (payload_len < sizeof(boot_hdr32_t)) {
        LOG_ERROR(LOG_MOD_SYSTEM,
                    "ERROR: Header payload too small (%u < %u)",
                    payload_len, sizeof(boot_hdr32_t));

        rc = RC_INVALID_HEADER;
        resp->data_length = sizeof(rc);
        memcpy(&p_output[sizeof(h_api_header_t)], &rc, sizeof(rc));
        return RC_FAILURE;
    }

    memcpy(&hdr, payload, sizeof(hdr));

    total_size = hdr.num_words1;
    dest_addr = hdr.im_addr;

    if (total_size == 0U || total_size > MAX_DOWNLOAD_SIZE) {
        LOG_ERROR(LOG_MOD_SYSTEM, "DOWNLOAD: invalid size %u\n", total_size);
        rc = RC_INVALID_HEADER;
        resp->data_length = sizeof(rc);
        memcpy(&p_output[sizeof(h_api_header_t)], &rc, sizeof(rc));
        return RC_FAILURE;
    }

    memset(ack_buf, 0, sizeof(ack_buf));
    ack_buf[0] = BOOT_SYNC_BYTE1;
    ack_buf[1] = BOOT_SYNC_BYTE2;
    ack_buf[2] = req->service_id;
    ack_buf[3] = req->opcode;

    ack_hdr->data_length = sizeof(rc);
    memcpy(&ack_buf[sizeof(h_api_header_t)], &rc, sizeof(rc));

    if (raw_send(ack_buf, sizeof(ack_buf)) != HOST_API_RC_OK) {
        LOG_ERROR(LOG_MOD_SYSTEM, "Failed to send Ready Ack");
        return SERVICE_USB_BOOT_RC_ERROR;
    }

    if ((dest_addr < MCU_DDR_BASE) || (dest_addr > MCU_DDR_END) ||
        (total_size > (MCU_DDR_END - dest_addr + 1U))) {
        LOG_ERROR(LOG_MOD_SYSTEM, "DOWNLOAD: dest_addr 0x%X size %u out of DDR range\n",
                    dest_addr, total_size);
        rc = RC_MEMORY_OUT_OF_RANGE;
        resp->data_length = sizeof(rc);
        memcpy(&p_output[sizeof(h_api_header_t)], &rc, sizeof(rc));
        return RC_FAILURE;
    }

    if (raw_receive((void *)(uintptr_t)dest_addr, total_size) != HOST_API_RC_OK) {
        rc = RC_RX_INCOMPLETE;
        resp->data_length = sizeof(rc);
        memcpy(&p_output[sizeof(h_api_header_t)], &rc, sizeof(rc));
        return SERVICE_USB_BOOT_RC_ERROR;
    }

    g_image_ptr = (uint8_t *)dest_addr;
    g_last_download_size = total_size;

    if (hdr.img_type == IMAGE_ID_UBOOT) {
        g_img_hdr_ptr = (imager_header_t *)dest_addr;
        g_img_pos = sizeof(uboot_image_t);
    } else if (hdr.img_type == IMAGE_ID_SM) {
        g_img_hdr_ptr = (imager_header_t *)dest_addr;
        g_img_pos = sizeof(imager_header_t);
    } else if (hdr.img_type == IMAGE_ID_OPTEE_CONTAINER_HEADER) {
        g_img_hdr_ptr = (imager_header_t *)dest_addr;
        g_img_pos = sizeof(image_info_header_t);
    } else if (hdr.img_type == IMAGE_ID_KEY ||
                hdr.img_type == IMAGE_ID_FW ||
                hdr.img_type == IMAGE_ID_BOOT) {
        g_img_hdr_ptr = (imager_header_t *)dest_addr;
        g_img_pos = sizeof(generic_header_t);
    }

    resp->data_length = sizeof(rc);
    memcpy(&p_output[sizeof(h_api_header_t)], &rc, sizeof(rc));

    return SERVICE_USB_BOOT_RC_OK;
}
