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

/// @file imgproc_bcmbuf_debug.h
#ifndef _BCMBUF_H_
#define _BCMBUF_H_

#include "OSAL_api.h"
//#include "amp_shm.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * convert BCMBUF into raw pointers
 * @param[in] *pbcmbuf - pointer to the BCMBUF
 *         *start - pointer to the start of the BCM buffer
 *         *size - pointer to the size of the BCM buffer in bytes
 * NOTE: this API is only called for debug purpose
 */
INT IMGP_BCMBUF_To_Raw(BCMBUF *pbcmbuf, UINT32 **start, INT32 *size);

/**
 * Do direct register write from raw pointer
 * @param[in] *pdata - pointer to the (val,addr) register address/value pair
 *         length - size of the register address/value pair buffer in bytes
 * NOTE: this API is only called for debug purpose
 */
INT IMGP_BCMBUF_Raw_DirectWrite(UINT32 *pdata, UINT32 length);
/**
 * Do direct register write from BCMBUF
 * @param[in] *pbcmbuf- pointer to the BCMBUF containing (val,addr) register address/value pair
 * NOTE: this API is only called for debug purpose
 */
INT IMGP_BCMBUF_DirectWrite(BCMBUF *pbcmbuf);
/**
 * Do direct register write from CFGQ
 * @param[in] *pCfgQ - pointer to the pCfgQ containing (val,addr) register address/value pair
 * NOTE: this API is only called for debug purpose
 */
INT IMGP_CFGQ_DirectWrite(DHUB_CFGQ *pCfgQ);

/**
 * log the register address/value pair stored in  raw pointer
 * @param[in] *pdata - pointer to the (val,addr) register address/value pair
 *         length - size of the register address/value pair buffer in bytes
 * NOTE: this API is only called for debug purpose
 */
INT IMGP_BCMBUF_Raw_LogPrint(UINT32 *pdata, UINT32 length);
/**
 * log the register address/value pair stored in BCMBUF
 * @param[in] *pbcmbuf- pointer to the BCMBUF containing (val,addr) register address/value pair
 * NOTE: this API is only called for debug purpose
 */
INT IMGP_BCMBUF_LogPrint(BCMBUF *pbcmbuf);
/**
 * log the register address/value pair stored in CFGQ
 * @param[in] *pCfgQ - pointer to the pCfgQ containing (val,addr) register address/value pair
 * NOTE: this API is only called for debug purpose
 */
INT IMGP_CFGQ_LogPrint(DHUB_CFGQ *pCfgQ);

/**
 * Allocate BCMBUF and perform BCM test for the given triplet (addr, setVal, GetVal)
 * @param[in] *ProgramRegVal - pointer to the triplet (addr, setVal, GetVal)
 * NOTE: this API is only called for debug purpose
 */
INT IMGP_BCMBUF_BCMTest(UINT32 ProgramRegVal[][3], UINT32 nRegs);
/**
 * wrapper to the BCM unit test function - construct the buffer and invoke the BCM unit test function
 * @param[in] startAddr - start address of the register to be used for BCM unit test
           nRegs - Number of register to be unit tested in BCM unit test
 * NOTE: this API is only called for debug purpose
 */
INT IMGP_BCMBUF_BCMTest_UnitTest(UINT32 startAddr, UINT32 nRegs);


#ifdef __cplusplus
}
#endif

#endif

