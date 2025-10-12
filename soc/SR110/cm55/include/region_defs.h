/*
 * Copyright (c) 2016-2022 Arm Limited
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
#define NS_ROM_ALIAS              (MEMMAP_ITCM_NS_BASE_ADDRESS) /* ITCM_BASE_NS */ 
#define TOTAL_NS_ROM_SIZE         (0x00020000)                  /* 128 kB */

/* Non Secure Data */
#define NS_RAM_ALIAS              (MEMMAP_DTCM_NS_BASE_ADDRESS) /* DTCM_BASE_NS */ 
#define TOTAL_NS_RAM_SIZE         (0x00020000)                  /* 128 kB */

/* NS Secure SRAM */
#define NS_VM0_ALIAS              (MEMMAP_VM0_NS_BASE_ADDRESS) /* NS_VM0_BASE */ 
#define TOTAL_NS_VM0_SIZE         (0x00080000)                 /* 512KB */

/* NS Secure SRAM */
#define NS_VM1_ALIAS              (MEMMAP_VM1_NS_BASE_ADDRESS) /* NS_VM1_BASE */ 
#define TOTAL_NS_VM1_SIZE         (0x00100000)                 /* 1 MB */

/* Secure Code */
#define S_ROM_ALIAS               (MEMMAP_ITCM_BASE_ADDRESS) /* ITCM_BASE_S */ 
#define TOTAL_S_ROM_SIZE          (0x00020000)               /* 128 kB */

/* Secure Data */
#define S_RAM_ALIAS               (MEMMAP_DTCM_BASE_ADDRESS) /* DTCM_BASE_S */ 
#define TOTAL_S_RAM_SIZE          (0x00020000)               /* 128 kB */

/* Secure SRAM */
#define S_VM0_ALIAS               (MEMMAP_VM0_BASE_ADDRESS)     /* VM0_BASE */ 
#define TOTAL_S_VM0_SIZE          (0x00080000)                  /* 512KB */

/* Secure SRAM */
#define S_VM1_ALIAS               (MEMMAP_VM1_BASE_ADDRESS)     /*VM1_BASE*/ 
#define TOTAL_S_VM1_SIZE          (0x00100000)                  /*1 MB*/

/* Secure SRAM */
#define S_LP_MEMA                 (MEMMAP_LP_MEMA_BASE_ADDRESS) /*LP_MEMA*/ 
#if CONFIG_MODULE_M4_ACTIVATED == 1
#define TOTAL_S_LP_MEMA           (0x0)                         /*1 MB*/
#else
#define TOTAL_S_LP_MEMA           (0x00100000)                  /*1 MB*/
#endif

/* Secure SRAM */
#define S_LP_MEMB                 (MEMMAP_LP_MEMB_BASE_ADDRESS) /*LP_MEMB */ 
#if CONFIG_MODULE_M4_ACTIVATED == 1
#define TOTAL_S_LP_MEMB           (0x0)                         /*448 KB*/
#else
#define TOTAL_S_LP_MEMB           (0x00070000)                  /*448 KB*/
#endif


/* Heap and Stack sizes for secure and nonsecure applications */
#define HEAP_SIZE                 (0x00008000) /* 32 KiB */
#define STACK_SIZE                (0x00001000) /* 4 KiB */
#define VM0_HEAP_SIZE             (0x00001000) /* 4 KiB */


/* LP Sense memory */
#define LPSENSE_MEMORY_ALIAS		  (MEMMAP_LPS_MEM_BASE_ADDRESS) 
#define TOTAL_LPSENSE_MEMORY_SIZE     (630*1024) /*630 KB*/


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

#define S_VM0_START      ( S_VM0_ALIAS )
#define S_FW_START       ( S_VM0_ALIAS + BOOTLOADER_CODE_SIZE + BOOTLOADER_DATA_SIZE )
#define S_VM0_SIZE       ( TOTAL_S_VM0_SIZE )
#define S_VM0_LIMIT      ( S_VM0_START + S_VM0_SIZE )

#define S_VM1_START      ( S_VM1_ALIAS )
#define S_VM1_SIZE       ( TOTAL_S_VM1_SIZE )
#define S_VM1_LIMIT      ( S_VM1_START + S_VM1_SIZE )

/* Non-secure regions */
#define NS_VM0_START      ( NS_VM0_ALIAS )
#define NS_VM0_SIZE       ( TOTAL_NS_VM0_SIZE )
#define NS_VM0_LIMIT      ( NS_VM0_START + NS_VM0_SIZE )

#define NS_VM1_START      ( NS_VM1_ALIAS )
#define NS_VM1_SIZE       ( TOTAL_NS_VM1_SIZE )
#define NS_VM1_LIMIT      ( NS_VM1_START + NS_VM1_SIZE )

#define NS_VM1_START      ( NS_VM1_ALIAS )
#define NS_VM1_SIZE       ( TOTAL_NS_VM1_SIZE )
#define NS_VM1_LIMIT      ( NS_VM1_START + NS_VM1_SIZE )

/* LP Sense memory */
#define LPSENSE_MEMORY_START  ( LPSENSE_MEMORY_ALIAS )
#define LPSENSE_MEMORY_SIZE   ( TOTAL_LPSENSE_MEMORY_SIZE )
#define LPSENSE_MEMORY_LIMIT  ( LPSENSE_MEMORY_ALIAS + TOTAL_LPSENSE_MEMORY_SIZE )


#endif /* __REGION_DEFS_H__ */
