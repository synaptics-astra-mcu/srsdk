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

/// @file dhub_util.h

#ifndef __DHUB_UTIL_H__
#define __DHUB_UTIL_H__

#include <stdio.h>
#include <stdlib.h>
#define BCM_ENABLE

// TODO:ethan

enum {
    LOG_LEVEL_NONE = 0, ///<No debug information is output.
    LOG_LEVEL_ERROR ,   ///<Logs all fatal errors.
    LOG_LEVEL_WARNING,  ///<Logs all warnings.
//    LOG_LEVEL_FIXME,    ///<Logs all "fixme" messages.
    LOG_LEVEL_INFO,     ///<Logs all informational messages.
    LOG_LEVEL_DEBUG,    ///<Logs all debug messages.
    LOG_LEVEL_TRACE,    ///<Logs all trace messages.
    LOG_LEVEL_VERBOSE,  ///<Logs all level messages.
};

/**
 * Check if environment variable DHUB_LOG_LEVEL is set or not.
 *      - If DHUB_LOG_LEVEL is set then return $DHUB_LOG_LEVEL as log level
 *      - Else return LOG_LEVEL_ERROR as log level
 * @param[in] void
 * @param[out] log_level - level from env variable DHUB_LOG_LEVEL
*/
// TODO: ethan remove
static inline int isp_log_level() {
    return LOG_LEVEL_ERROR;
}

#define TRACE(level, ...)\
    if(level <= isp_log_level()) LOG_DEBUG(LOG_MOD_CSI, __VA_ARGS__)

    /* helper MACROs */
#ifdef GET_BIT_MASK
#undef GET_BIT_MASK
#endif
#define GET_BIT_MASK(N_BIT)     ( (1<<N_BIT) - 1 )

#ifdef GET_BIT
#undef GET_BIT
#endif
#define GET_BIT(VALUE, BIT_POS, N_BIT)  ( (VALUE & (GET_BIT_MASK(N_BIT) << BIT_POS ) ) >> BIT_POS )

#ifdef SET_BIT
#undef SET_BIT
#endif
#define SET_BIT(VARIABLE, VALUE, BIT_POS, N_BIT)    ( VARIABLE = (VARIABLE & (~(GET_BIT_MASK(N_BIT) << BIT_POS) ) ) | ( (VALUE & GET_BIT_MASK(N_BIT)) << BIT_POS ) )

#define DHUB_READ_REG(reg)             (*(volatile unsigned int*)(reg))

#define DHUB_PRINTF(arg...)            do ( printf("%s:%d:", __func__, __LINE__); printf(arg); ) while(0)
#define DHUB_DEBUG_PRINTF(arg...)      do ( printf("%s:%d:", __func__, __LINE__); printf(arg); ) while(0)
#define DHUB_REG_WRITE32(reg, val)     ((*(volatile unsigned int*)(reg))=val)
#define DHUB_REG_READ32(reg, val)      ((*(volatile unsigned int*)(val))=(*(volatile unsigned int*)(reg)))

#ifndef DHUB_BCMBUF_Write
#define DHUB_BCMBUF_Write(pBcm, reg, val) do { \
    (void)(pBcm);                               \
    DHUB_REG_WRITE32((reg), (val));            \
} while (0)
#endif

#ifdef BCM_ENABLE
#ifdef PGM_ENABLE
#define DHUB_WriteReg(pBcm, reg, val)       {DHUB_BCMBUF_Write(pBcm, reg, val); PGM_WriteReg(reg, val);}
#else
#define DHUB_WriteReg                     DHUB_BCMBUF_Write
#endif
#else
#define DHUB_WriteReg(pBcm, reg, val)     DHUB_REG_WRITE32((reg), (val))
//#define DHUB_WriteReg(pBcm, reg, val)     do {((*(volatile unsigned int*)(reg))=val); printf("reg:0x%x val:0x%x\n", reg, val); } while(0);
#endif
#define DHUB_ReadReg(reg)                 DHUB_READ_REG(reg)

#define DHUB_REG_BLOCK_WRITE32(pdata, len) do { \
    int i;                              \
    UINT32 *regValPair = pdata;         \
    for(i=0;i<len;i+=8) {               \
        int addr, val;                  \
        val  = *regValPair++;           \
        addr = *regValPair++;           \
        DHUB_REG_WRITE32(addr, val);   \
    }                                   \
} while(0)

#define CPCB_1 0

#endif
