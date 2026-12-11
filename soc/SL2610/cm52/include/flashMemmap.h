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
* @file flashMemmap.h
* @brief XSPI Flash Memory layout for Nexus M52 product
* @details	TBD.
* @bug No know bugs.
*/

#ifndef _FLASHMEMMAP_H
#define _FLASHMEMMAP_H

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************
#include <stdint.h>

#define FLASH_IMG_TYPE_MAX 32

/**
 * @struct PT_Data
 * @brief
 * data part of the Partition table structure
 */
typedef struct {
    uint32_t flash_mem_offset;
    uint32_t flash_type;
    uint32_t size;
    uint32_t offset;
} PT_Data;

typedef struct {
	PT_Data pt[FLASH_IMG_TYPE_MAX];
} Flash_Partition_Table;


#define PARTITION_TABLE_OFFSET (0x4000) /* Offset of the partition table in flash memory */

#define BOOT_PARTITION_INDIC_SIZE_IN_BYTES  (4 * 1024)
#define BOOT_PARTITION_ENTRIES_LEN          (BOOT_PARTITION_INDIC_SIZE_IN_BYTES / sizeof(entry_table_t))
#define BOOT_PARTITION_ENTRY_VALID          (0xFFFF)
#define BOOT_PARTITION_A_MAGIC              (0x0000)
#define BOOT_PARTITION_B_MAGIC              (0xFFFF)

#define MAKE_FOURCC(ch0, ch1, ch2, ch3) \
    ((unsigned int)(char)(ch0) | ((unsigned int)(char)(ch1) << 8) | \
    ((unsigned int)(char)(ch2) << 16) | ((unsigned int)(char)(ch3) << 24))

#define IMAGE_CHUNK_ID_BOOTLOADER        MAKE_FOURCC('B', 'T', 'L', 'R')
#define IMAGE_CHUNK_ID_SYSTEM_MANAGER    MAKE_FOURCC('S', 'M', 'G', 'R')
#define IMAGE_CHUNK_ID_TZ_KERNEL         MAKE_FOURCC('T', 'Z', 'K', '*')

#define CMBOOT_IMG_MAGIC        0xE11D
#define NAND_MAGIC_NUMBER       0xD2ADA3F1
#define NOR_FLASH_MAGIC_NUMBER  0x30414C54
#define SI_NAND_BLOCK0_SIZE     0x20000
#define SPI_BOOT_PART_SIZE      0x80000
#define PT_SIZE                 2048
#define SPI_PT_OFFSET           (PT_SIZE)

#define MAX_BOOT_PARTITION_NUM      2
#define MAX_CHUNK_IMAGE_COUNT       3

#define FLASH_ATTRIBUTE_A_OFFSET 0x0000
#define FLASH_ATTRIBUTE_B_OFFSET 0x1000
#define FLASH_ATTRIBUTE_SIZE     0x70

#ifdef __cplusplus
}
#endif

#endif // _FLASHMEMMAP_H

