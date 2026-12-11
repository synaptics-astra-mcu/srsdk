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

#ifndef __REGION_DEFS_H__
#define __REGION_DEFS_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

/* **************************************************************
 * WARNING: this file is parsed both by the C/C++ compiler
 * and the linker. As a result the syntax must be valid not only
 * for C/C++ but for the linker scripts too.
 * Beware of the following limitations:
 *   - LD (GCC linker) requires white space around operators.
 *   - UL postfix for macros is not suported by the linker script
 ****************************************************************/

/* Non Secure Code */
#define NS_ROM_ALIAS              (MEMMAP_MCU_ITCM_NSC_BASE_ADDRESS) /* ITCM_BASE_NS */
#define TOTAL_NS_ROM_SIZE         (0x00040000)                  /* 256 kB */

/* Non Secure Data */
#define NS_RAM_ALIAS              (MEMMAP_MCU_DTCM_NS_BASE_ADDRESS) /* DTCM_BASE_NS */
#define TOTAL_NS_RAM_SIZE         (0x00040000)                  /* 256 kB */

/* Secure Code */
#define S_ROM_ALIAS               (MEMMAP_MCU_ITCM_SC_BASE_ADDRESS) /* ITCM_BASE_S */
#define TOTAL_S_ROM_SIZE          (0x00040000)               /* 256 kB */

/* Secure Data */
#define S_RAM_ALIAS               (MEMMAP_MCU_DTCM_S_BASE_ADDRESS) /* DTCM_BASE_S */
#define TOTAL_S_RAM_SIZE          (0x00040000)               /* 256 kB */


/* Heap and Stack sizes for secure and nonsecure applications */
#define HEAP_SIZE                 (0x00020000) /* 128 KiB */
#define HEAP_MEM_SIZE             (0x00000000) /* 0 KiB */

/* BOOTLOADER CODE / DATA should sync on any size change */
/* BOOTLOADER Code Size*/
#define BOOTLOADER_CODE_SIZE             (64*1024)

/* BOOTLOADER Data Size*/
#define BOOTLOADER_DATA_SIZE             (12*1024)

/* Secure regions */
#define S_CODE_START     ( S_ROM_ALIAS )
#define S_CODE_SIZE      ( TOTAL_S_ROM_SIZE )
#define S_CODE_LIMIT     ( S_CODE_START + S_CODE_SIZE )

#define S_DATA_START     ( S_RAM_ALIAS )
#define S_DATA_SIZE      ( TOTAL_S_RAM_SIZE )
#define S_DATA_LIMIT     ( S_DATA_START + S_DATA_SIZE )


#ifdef __cplusplus
}
#endif

#endif /* __REGION_DEFS_H__ */
