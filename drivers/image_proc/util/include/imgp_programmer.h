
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

/// @file ip_util.h

#ifndef __IMGP_PROGRAMMER_H__
#define __IMGP_PROGRAMMER_H__

#include <stdio.h>
#include <stdlib.h>
#include <sabre_memmap.h>
#include <gear1_cfg.h>

/* Set register length in odd number to align total memory length to 64bit
   Header(32) + (num_of_registers * 32) => multiple of 64 */
#define LPS_MAX_REG     125
#define CSI_MAX_REG     201
#define JPG_MAX_REG     51
#define RECORD_OFFSET   0x0000FFFF
#define FIELD_INDEX(reg)    ((uint32_t)reg & RECORD_OFFSET) / 4

typedef union PGM_HEADER_s {
    uint32_t u32;
    struct {
        uint32_t destn : 18;
        uint32_t length : 10;
        uint32_t type : 4;
    } h;
} PGM_HEADER_t;
typedef struct PGM_RECORD_s {
    uint32_t header;
    uint32_t val;
} PGM_RECORD_t;

extern PGM_RECORD_t *pgm_record;
static void PGM_WriteReg(reg, val) { 
            do {
                //if ( ((uint32_t)reg & ~RECORD_OFFSET) == MEMMAP_LPS_LPSENSE_REG_BASE ) {
                if ( ((uint32_t)reg & 0xfff00000) == 0xb4800000 ) {
                    pgm_record->header = 0x10040000 | (reg &0xfffff) >> 2;
                    pgm_record->val = val;
                    pgm_record++;
                }
            } while(0);
}
#endif
