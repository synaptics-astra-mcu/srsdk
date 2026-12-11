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

#ifndef _IMAGE_PARSER_H_
#define _IMAGE_PARSER_H_

#ifdef __cplusplus
extern "C" {
#endif

/*----------------------------------------------------------------------------
Include files
*---------------------------------------------------------------------------*/
#include <stdint.h>
#include "flashMemmap.h"

#define IMAGE_TRAILER_MAGIC 0xDEADC0DE

#define IMAGE_ID_BL                             (0x00000011)
#define IMAGE_ID_SM                             (0x00000012)
#define IMAGE_ID_ATF                            (0x00020013)
#define IMAGE_ID_OPTEE_CONTAINER_HEADER         (0x00020014)
#define IMAGE_ID_OPTEE                          (0x00020015)
#define IMAGE_ID_TEE_BOOT_PARAMETER             (0x00020016)
#define IMAGE_ID_UBOOT                          (0x00020017)

#define PREPEND_IMAGE_INFO_SIZE sizeof(struct img_info)

#define ENTRIES_BUF_LEN               (32)

/*----------------------------------------------------------------------------
 Misc partition A/B boot control metadata (misc:bootctrl)
 *---------------------------------------------------------------------------*/

#ifndef IMAGE_PARSER_SYNA_SPACE_OFFSET_IN_MISC
#define IMAGE_PARSER_SYNA_SPACE_OFFSET_IN_MISC   (4096U)
#endif

#ifndef IMAGE_PARSER_MISC_BOOTCTRL_MAGIC
#define IMAGE_PARSER_MISC_BOOTCTRL_MAGIC         (0x42424100U) /* '\0ABB' */
#endif

#ifndef IMAGE_PARSER_MISC_BOOTCTRL_VERSION
#define IMAGE_PARSER_MISC_BOOTCTRL_VERSION       (2U)
#endif

typedef struct {
    uint8_t priority;
    uint8_t tries_remaining;
    uint8_t successful_boot;
    uint8_t verity_corrupted;
    uint8_t reserved;
} image_parser_misc_slot_metadata_t;

typedef struct {
    uint32_t magic;
    uint8_t version;
    uint8_t recovery_tries_remaining;
    image_parser_misc_slot_metadata_t slot_info[2];
    uint8_t reserved[16];
} image_parser_misc_boot_ctrl_t;

typedef enum {
    IMAGE_PARSER_BOOT_SLOT_A = 0,
    IMAGE_PARSER_BOOT_SLOT_B = 1,
    IMAGE_PARSER_BOOT_SLOT_INVALID = -1,
} image_parser_boot_slot_t;

/**
 * @struct
 * @brief Image Header of Image
 *
 */
typedef struct {
    uint32_t            Image_ID;
    uint32_t            Image_Format_Version;
    uint32_t            Length;
    uint8_t             IV[16];
    uint8_t             Checksum[64];
    uint32_t            SegID;
    uint32_t            Version;
    uint32_t            Production_Image_Flag;
    uint32_t            RFU;
    uint32_t            Destination_address;
    uint32_t            image_entry_point;
    uint8_t             Signature[512];
} imager_header_t;

typedef struct {
    uint16_t type; // Section type(ITCM,DTCM,DDR, FLASH, etc.)
    uint16_t needs_copy; // whether explicit copy of these section needed
    uint32_t offset; // Offset in the image binary
    uint32_t length; // Length of the section
    uint32_t load_address; // Address where this section should be loaded
} segment_info_t;

typedef struct {
    uint32_t magic; /* 0xDEADC0DE */
    //segment_info_t segments[]; // C99 LEGAL (FAM)
    uint32_t segment_count; /* Number of segments */
} image_trailer_t;

typedef struct {
    uint32_t Reserved_1;
    uint32_t SPK_Boot_Index_Partition;
    uint32_t MCU_Boot_Index_Partition;
    uint32_t Partition_Table_A_Offset;
    uint32_t Partition_Table_B_Offset;
    uint32_t Partition_table_AP_partA_offset;
    uint32_t Partition_table_AP_partB_offset;
    uint32_t Partition_enties;
} flash_attr_ext_st;

typedef struct {
    flash_attr_ext_st *p_flash_attr;
    uint32_t flash_attr_A_offset;
    uint32_t flash_attr_B_offset;
    Flash_Partition_Table *flash_layout[MAX_BOOT_PARTITION_NUM];
    uint8_t flash_attr_offset;
    uint32_t flash_magic_number;
    uint32_t curr_partition;
} flash_image_info_st;

/* Version structure: 8 bytes (NOT 16!) */
struct version_t {
    union {
        struct {
            uint32_t minor_version;
            uint32_t major_version;
        };
        uint64_t version;
    };
} __packed __aligned(4);

/* Version table entry: 68 bytes total */
struct ver_table_entry_t {
    char name[16];
    struct version_t part1_version;
    uint32_t part1_start_blkind;
    uint32_t part1_blks;
    struct version_t part2_version;
    uint32_t part2_start_blkind;
    uint32_t part2_blks;
    uint32_t write_protect_flag;
    char part_type[16];
} __packed __aligned(4);

/* Version table header */
struct version_table_t {
    uint32_t magic;                       /* 4 bytes */
    uint32_t ou_status;                   /* 4 bytes */
    uint32_t num_entries;                 /* 4 bytes */
    struct ver_table_entry_t table[];     /* Flexible array */
} __packed __aligned(4);

/* NAND CMBoot image header */
struct img_info {
    unsigned int    version;
    unsigned short  magic;
    unsigned char   reserved1[2];
    unsigned int    image_size;
    unsigned int    image_offset;
    unsigned char   reserved2[48];
}__packed __aligned(4);

struct chunk_param {
    uint32_t id;
    uint32_t offset;
    uint32_t size;
    uint32_t attr0;
    uint64_t dest_start;
    uint32_t dest_size;
    uint32_t attr1;
}__packed __aligned(4);

struct img_header {
    uint32_t header_magic_num;
    uint32_t header_size;
    uint32_t header_version;
    uint32_t header_reserved;
    char     image_name[32];
    uint32_t image_version;
    uint32_t reserved[2];
    uint32_t chunk_num;
    struct chunk_param chunk[];
}__packed __aligned(4);

/*----------------------------------------------------------------------------
 Function Prototypes
 *---------------------------------------------------------------------------*/
int32_t load_image_on_memory(uint8_t *pImage, uint32_t length);
uint32_t get_nand_skip_blks(void);
int32_t get_nand_partition_info(void);
int32_t get_flash_partition_info(void);
uint32_t get_image_offset_for_partition(uint32_t partition_idx, uint32_t image_id);
int32_t nand_read_image(uint32_t image_id, uint8_t **pImage);
int32_t flash_read_image(uint32_t image_id, uint8_t **pImage);
int32_t flash_read_image_from_partition(uint32_t partition_idx, uint32_t image_id, uint8_t **pImage);
int32_t nand_read_image_from_cmboot(const char *cmboot_name, uint32_t image_id, uint8_t **pImage);
int32_t image_parser_get_boot_slot_from_misc(image_parser_boot_slot_t *slot);
int32_t image_parser_init_abmode_from_misc(image_parser_boot_slot_t default_slot);
int32_t image_parser_try_abmode_from_misc(image_parser_boot_slot_t slot);

#ifdef __cplusplus
}
#endif

#endif /* _IMAGE_PARSER_H_ */
