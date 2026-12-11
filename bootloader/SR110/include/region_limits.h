/*
 * Copyright (c) 2018-2022 Arm Limited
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

#ifndef __REGION_LIMITS_H__
#define __REGION_LIMITS_H__

#ifdef __cplusplus
extern "C" {
#endif

/* **************************************************************
 * WARNING: this file is parsed both by the C/C++ compiler
 * and the linker. As a result the syntax must be valid not only
 * for C/C++ but for the linker scripts too.
 * Beware of the following limitations:
 *   - LD (GCC linker) requires white space around operators.
 *   - UL postfix for macros is not suported by the linker script
 ****************************************************************/

/* Secure Code */
#define TOTAL_S_ROM_SIZE        (0x0000F000) /* 60 kB */
#define VM0_START_ADDR          (0x33E80000) /* VM0_START_ADDR */
#define S_ROM_ALIAS				(VM0_START_ADDR)

/* Secure Data */
#define SECURE_HDR_SIZE 		(0x280)
#define TOTAL_S_RAM_SIZE        (0x00004000) /* 16 kB */
#define S_RAM_ALIAS             (S_ROM_ALIAS + TOTAL_S_ROM_SIZE)

/* Secure DDR4 */
#define S_DDR4_ALIAS			(0x70000000) /* DDR4_BLK1_BASE_S */
#define TOTAL_S_DDR4_SIZE       (0x10000000) /* 256 MB */

/* Heap and Stack sizes for secure and nonsecure applications */
#define HEAP_SIZE               (0x00000100) /* 256B */
#define STACK_SIZE              (0x00000800) /* 2 KB */

#ifdef __cplusplus
}
#endif

#endif /* __REGION_LIMITS_H__ */
