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

#ifndef _SERVICE_USB_BOOT_OPCODES_H_
#define _SERVICE_USB_BOOT_OPCODES_H_

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
 *                              Include files
 *******************************************************************************/

#include <stdint.h>
#include "host_api.h"
#include "dma.h"

/*******************************************************************************
 *                               Macro definitions
 *******************************************************************************/

/** \brief USB Boot service return codes */
#define SERVICE_USB_BOOT_RC_OK      0
#define SERVICE_USB_BOOT_RC_ERROR   1

/** \brief USB Boot service identifier */
#define SERVICE_ID                  0x33

/** \brief Supported opcode identifiers */
#define OPCODE_READ_VERSION         0x0A
#define OPCODE_DOWNLOAD             0x12
#define OPCODE_RUN_A_CORE           0x0C
#define OPCODE_XSPI_SERVICE         0x0E
#define OPCODE_EMMC_SERVICE         0x0F

/** \brief eMMC service sub-command identifiers */
#define EMMC_SVC_INIT               0
#define EMMC_SVC_SWITCH_PART        2
#define EMMC_SVC_READ               3
#define EMMC_SVC_WRITE              4
#define EMMC_SVC_ERASE              5
#define EMMC_SVC_BOOT_PT            6

/** \brief xSPI service sub-command identifiers */
#define XSPI_SVC_INIT               0
#define XSPI_SVC_ERASE              1
#define XSPI_SVC_WRITE              2
#define XSPI_SVC_READ               3
#define XSPI_SVC_JEDEC_ID           4
#define XSPI_SVC_CHIP_ERASE         5

/**
 * \brief Sparse image magic number.
 */
#define SPARSE_HEADER_MAGIC 0xed26ff3a

/**
 * \brief Sparse chunk types.
 */
#define CHUNK_TYPE_RAW          0xCAC1
#define CHUNK_TYPE_FILL         0xCAC2
#define CHUNK_TYPE_DONT_CARE    0xCAC3
#define CHUNK_TYPE_CRC32        0xCAC4

#define FASTBOOT_MAX_BLK_WRITE 16384
#define IV_SZ 16
#define CHKSUM_SZ 64
#define SIGN_SZ 512

/*******************************************************************************
 *                              Type Definitions
 *******************************************************************************/

/**
 * \brief Logical block address type.
 *
 * 64-bit block addressing is used to support large storage devices.
 */
typedef uint64_t lbaint_t;

/**
 * \brief Sparse image file header structure.
 *
 * Describes global information about the sparse image including
 * total blocks and chunk count.
 */
typedef struct sparse_header {
  uint32_t  magic;          /* 0xed26ff3a */
  uint16_t  major_version;  /* (0x1) - reject images with higher major versions */
  uint16_t  minor_version;  /* (0x0) - allow images with higer minor versions */
  uint16_t  file_hdr_sz;    /* 28 bytes for first revision of the file format */
  uint16_t  chunk_hdr_sz;   /* 12 bytes for first revision of the file format */
  uint32_t  blk_sz;         /* block size in bytes */
  uint32_t  total_blks;     /* total blocks in the non-sparse output image */
  uint32_t  total_chunks;   /* total chunks in the sparse input image */
  uint32_t  image_checksum; /* CRC32 checksum of the original data, counting "don't care" */
} sparse_header_t;

/**
 * \brief Sparse image chunk header.
 *
 * Each chunk defines a region of data or reserved blocks.
 */
typedef struct chunk_header {
  uint16_t  chunk_type; /* 0xCAC1 -> raw; 0xCAC2 -> fill; 0xCAC3 -> don't care */
  uint16_t  reserved;
  uint32_t  chunk_sz;   /* in blocks in output image */
  uint32_t  total_sz;   /* in bytes of chunk input file including chunk header and data */
} chunk_header_t;

/**
 * \brief Sparse storage interface abstraction.
 *
 * Provides write and reserve callbacks used by the sparse
 * image streaming engine.
 */
struct sparse_storage {
    lbaint_t    blksz;      /* Block size (usually 512) */
    lbaint_t    start;      /* Start LBA of the partition */
    lbaint_t    size;       /* Size of the partition in blocks */
    void        *priv;      /* Private data (context) */

    lbaint_t    (*write)(struct sparse_storage *info, lbaint_t blk,
                         lbaint_t blkcnt, const void *buffer);

    lbaint_t    (*write_fill)(struct sparse_storage *info, lbaint_t blk,
                              lbaint_t blkcnt, const void *buffer);

    lbaint_t    (*reserve)(struct sparse_storage *info, lbaint_t blk,
                           lbaint_t blkcnt);

    void        (*mssg)(const char *str, char *response);
};

/**
 * \brief Partition information structure used for sparse write operations.
 */
struct pt_info {
     uint64_t part;
     uint64_t start_lba;
     uint64_t cnt;
};

/**
 * \brief USB boot command header (host to device).
 */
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

/**
 * \brief Generic ACore image header
 */
typedef struct {
    uint32_t image_id;
    uint32_t image_format_version;
    uint32_t length;
    uint8_t iv[IV_SZ];
    uint8_t checksum[CHKSUM_SZ];
    uint32_t seg_id;
    uint32_t version;
    uint32_t production_image_flag;
    uint32_t rfu;
    uint32_t destination_address;
    uint32_t image_entry_point;
    uint8_t signature[SIGN_SZ];
} generic_header_t;

/**
 * \brief USB flash service header.
 */
typedef struct __attribute__((packed)) {
    uint8_t  sync1;
    uint8_t  sync2;
    uint8_t  service;
    uint8_t  opcode;
    uint32_t placeholder;
    uint32_t service_num;
    uint32_t param1;
    uint32_t param2;
    uint32_t param3;
    uint32_t param4;
    uint32_t reserved;
} flash_hdr32_t;

/**
 * \brief Version response payload.
 *
 * Returned during READ_VERSION opcode.
 */
typedef struct __attribute__((packed)) {
    uint32_t version;
    uint32_t image_id;
} version_payload_t;

/**
 * \brief Communication interface abstraction.
 *
 * Used for USB transport layer abstraction.
 */
typedef struct communication_interface
{
    int32_t active;
    int32_t (*send)     (const void *data, uint32_t num);
    int32_t (*receive)  (      void *data, uint32_t num);
} communication_interface_t;

extern communication_interface_t interface;

/*******************************************************************************
 *                           Function Declarations
 *******************************************************************************/

/*******************************************************************************
 * Function Name: usb_boot_download_opcode
 *******************************************************************************
 *
 * Handles the DOWNLOAD opcode.
 *
 * Receives an image from the host, acknowledges readiness,
 * stores the payload at the specified memory location,
 * and prepares it for verification or execution or flashing on eMMC.
 *
 * \param[in] opcode
 * Opcode identifier.
 *
 * \param[in] p_input
 * Pointer to input buffer containing boot header.
 *
 * \param[out] p_output
 * Pointer to output response buffer.
 *
 * \return
 * SERVICE_USB_BOOT_RC_OK on success,
 * SERVICE_USB_BOOT_RC_ERROR on failure.
 *
 *******************************************************************************/
int usb_boot_download_opcode(uint8_t opcode, uint8_t* p_input, uint8_t* p_output);

/*******************************************************************************
 * Function Name: usb_boot_read_version
 *******************************************************************************
 *
 * Handles the READ_VERSION opcode.
 *
 * Returns firmware version and supported image ID.
 *
 * \param[in] opcode
 * Opcode identifier.
 *
 * \param[in] p_input
 * Pointer to input buffer.
 *
 * \param[out] p_output
 * Pointer to output response buffer.
 *
 * \return 0 on success.
 *
 *******************************************************************************/
int usb_boot_read_version(uint8_t opcode, uint8_t *p_input, uint8_t *p_output);

/*******************************************************************************
 * Function Name: usb_run_a_core_img
 *******************************************************************************
 *
 * Verify and trigger execution of Acore images.
 *
 * Sends the downloaded Acore images for verification and
 * executes the Acore images
 *
 * \param[in] opcode
 * Opcode identifier.
 *
 * \param[in] p_input
 * Pointer to input buffer.
 *
 * \param[out] p_output
 * Pointer to output response buffer.
 *
 *******************************************************************************/
int usb_run_a_core_img(uint8_t opcode, uint8_t *p_input, uint8_t *p_output);

/*******************************************************************************
 * Function Name: usb_emmc_service_handler
 *******************************************************************************
 *
 * Handles eMMC service operations.
 *
 * Supports:
 * - Initialization
 * - Partition switching
 * - Read
 * - Write (raw or sparse)
 * - Erase
 *
 * \param[in] opcode
 * Opcode identifier.
 *
 * \param[in] p_input
 * Pointer to input command buffer.
 *
 * \param[out] p_output
 * Pointer to response buffer.
 *
 * \return 0 on success, negative value on failure.
 *
 *******************************************************************************/
int usb_emmc_service_handler(uint8_t opcode, uint8_t *p_input, uint8_t *p_output);

/*******************************************************************************
 * Function Name: usb_xspi_service_handler
 *******************************************************************************
 *
 * Handles xSPI NOR flash service operations.
 *
 * Supports:
 * - Initialization
 * - Erase (sector-granular, byte-offset addressed)
 * - Write (raw binary only, no sparse)
 * - Read
 *
 * \param[in] opcode
 * Opcode identifier.
 *
 * \param[in] p_input
 * Pointer to input command buffer.
 *
 * \param[out] p_output
 * Pointer to response buffer.
 *
 * \return 0 on success, negative value on failure.
 *
 *******************************************************************************/
int usb_xspi_service_handler(uint8_t opcode, uint8_t *p_input, uint8_t *p_output);

#ifdef __cplusplus
}
#endif

#endif /* _SERVICE_USB_BOOT_OPCODES_H_ */
