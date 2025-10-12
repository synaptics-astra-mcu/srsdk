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

#ifndef  __IMGP_DHUB_INTR_H__
#define  __IMGP_DHUB_INTR_H__

#include "imgproc_dhub_drv.h"

//Enable debug log in the DHUB ISR and other modules
#define IS_IMGP_DEBUG_LATE_INTR_CLEAR(flag)        (flag&0x01)
#define IS_IMGP_DEBUG_LOG_ENABLE(flag, module)     (flag&(0x01<<module))
#define IS_IMGP_DEBUG_LOG_REG_ENABLE(flag, module) (flag&(0x10000<<module))
#define _IS_IMGP_DEBUG_LATE_INTR_CLEAR()           IS_IMGP_DEBUG_LATE_INTR_CLEAR(g_ispssDhubContext.clearAfterIntHandlerFlag)
#define _IS_IMGP_DEBUG_LOG_REG_ENABLE(module)      IS_IMGP_DEBUG_LOG_REG_ENABLE(g_ispssDhubContext.clearAfterIntHandlerFlag, module)
#define _IS_IMGP_DEBUG_LOG_REG_PROCESS(module)     if(_IS_IMGP_DEBUG_LOG_REG_ENABLE(module)) { IMGP_DhubIntrLogToReg(module); }

#ifdef IMGP_DEBUG_LOG_MODULE_DHUB_ENABLE
#define IMGP_DEBUG_LOG_DHUB(...)                   do { if(IS_IMGP_DEBUG_LOG_ENABLE(1, 0))  { printf("%s:%d: ", __func__, __LINE__); printf(__VA_ARGS__); } \
                                                         _IS_IMGP_DEBUG_LOG_REG_PROCESS(IMGP_DEBUG_LOG_MODULE_DHUB); } while(0)

#else //IMGP_DEBUG_LOG_MODULE_DHUB_ENABLE
#define IMGP_DEBUG_LOG_DHUB(...)
#endif //IMGP_DEBUG_LOG_MODULE_DHUB_ENABLE


//DHUB Channel interrupt types
#define IMGP_DHUB_CHAN_INTR_MASK_EMPTY_NDX         0
#define IMGP_DHUB_CHAN_INTR_MASK_FULL_NDX          1
#define IMGP_DHUB_CHAN_INTR_MASK_ALMOSTEMPTY_NDX   2
#define IMGP_DHUB_CHAN_INTR_MASK_ALMOSTFULL_NDX    3
//Get mask DHUB Channel interrupt type
#define IMGP_DHUB_CHAN_INTR_MASK_GETMASK(NDX)      (0x1<<NDX)
//Check DHUB Channel interrupt type mask
#define IMGP_DHUB_CHAN_INTR_MASK_EMPTY_FLAG(mask)       \
        ((mask&(IMGP_DHUB_CHAN_INTR_MASK_GETMASK(IMGP_DHUB_CHAN_INTR_MASK_EMPTY_NDX)))?1:0)
#define IMGP_DHUB_CHAN_INTR_MASK_FULL_FLAG(mask)        \
        ((mask&(IMGP_DHUB_CHAN_INTR_MASK_GETMASK(IMGP_DHUB_CHAN_INTR_MASK_FULL_NDX)))?1:0)
#define IMGP_DHUB_CHAN_INTR_MASK_ALMOSTEMPTY_FLAG(mask) \
        ((mask&(IMGP_DHUB_CHAN_INTR_MASK_GETMASK(IMGP_DHUB_CHAN_INTR_MASK_ALMOSTEMPTY_NDX)))?1:0)
#define IMGP_DHUB_CHAN_INTR_MASK_ALMOSTFULL_FLAG(mask)  \
        ((mask&(IMGP_DHUB_CHAN_INTR_MASK_GETMASK(IMGP_DHUB_CHAN_INTR_MASK_ALMOSTFULL_NDX)))?1:0)

typedef void (*IMGP_DhubIntrAllFunc)(HDL_dhub2d *pdhubHandle);

void IMGP_DhubIntrAllEnable(HDL_dhub2d *pdhubHandle,int intr, int enable);
int IMGP_DhubIntrAllCheckStatus(HDL_dhub2d *pdhubHandle, int intr);
void IMGP_DhubIntrAllClearStatus(void);
void IMGP_DhubIntrAllUpdateStatus(void);
void IMGP_DhubIntrAllDumpStatus(void);


void IMGP_DhubIntrEnable(HDL_dhub2d *pdhubHandle,int intr, int enable);
int IMGP_DhubIntrCheckStatus(HDL_dhub2d *pdhubHandle, int intr);

void IMGP_DhubIntrRegisterHandler(HDL_dhub2d *pdhubHandle, int intr, void *pArgs, IMGP_DHUB_INTR_HANDLER intrHandler);
void IMGP_DhubIntrHandler(HDL_dhub2d *pdhubHandle, UINT32 instat,HDL_dhub2d *pdhubHandle1, UINT32 instat1);

void IMGP_DhubIntrLogToReg(int module);

#endif // __IMGP_DHUB_INTR_H__
