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

/// @file imgproc_bcmbuf.h 

#ifndef _BCMBUF_H_
#define _BCMBUF_H_

#include "OSAL_api.h"
//#include "amp_shm.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct DHUB_CFGQ_T {
    UINT32 handle;
    INT32 shm_offset;
    UINT *addr;
    INT len;
    UINT32 *phy_addr;
} DHUB_CFGQ;

/* structure of a buffer descriptor */
/* a buffer descriptor contains the pointers of the entire buffer and sub-buffers */
typedef struct BCMBUF_T {
    /*Note: Ensure the following order matches the order of hal_dhub.c:VIP_BCMBUF
     * 'writer' is updated inside hal_dhub.c:clear functions */
    unsigned int *head;          // head of total BCM buffer
    unsigned int *tail;          // tail of the buffer, used for checking wrap around
    unsigned int *writer;        // write pointer of queue, update with shadow_tail with commit
    int size;                    // size of total BCM buffer
    UINT32 handle;
    INT32 shm_offset;
    unsigned int *dv1_head;      // head of BCM sub-buffer used for CPCB0
    unsigned int *dv2_head;      // head of BCM sub-buffer used for CPCB1
    unsigned int *dv3_head;      // head of BCM sub-buffer used for CPCB2
    int subID;                   // sub-buffer ID currently in use
    INT32 *phy_addr;
} BCMBUF;

/******* register programming buffer APIs **************/
/**
 * allocate register programming buffer
 * @param[in] *buf - pointer to a register programming buffer
 *       : size - size of the buffer to allocate
 *       :      - (should be a multiple of 4)
 * @param[out]:  1 - succeed
 *          0 - failed to initialize a BCM buffer
 */
int IMGP_BCMBUF_Create(BCMBUF *pbcmbuf,int size);

/**
 * free register programming buffer
 * @param[in] *buf - pointer to a register programming buffer
 * @param[out]:  1 - succeed
 *          0 - failed to initialize a BCM buffer
 */
int IMGP_BCMBUF_Destroy(BCMBUF *pbcmbuf);

/**
 * reset a register programming buffer
 * @param[in] *buf - pointer to a register programming buffer
 * @param[out]:  1 - succeed
 *          0 - failed to initialize a BCM buffer
 */
int IMGP_BCMBUF_Reset(BCMBUF *pbcmbuf);

/**
 * selest BCM sub-buffer to use
 * @param[in] *buf - pointer to the buffer descriptor
 *         subID - DV_1, DV_2, DV_3
 */
void IMGP_BCMBUF_Select(BCMBUF *pbcmbuf, int subID);

/**
 * write register address (4bytes) and value (4bytes) to the buffer
 * @param[in] *buf - pointer to the buffer descriptor
 *               address - address of the register to be set
 *               value - the value to be written into the register
 * @param[out]: 1 - succeed
 *               0 - register programming buffer is full
 */
int IMGP_BCMBUF_Write(BCMBUF *pbcmbuf, unsigned int address, unsigned int value);

/**
 * write a block of data to BCM buffer
 * @param[in] *buf - pointer to the buffer descriptor
 *               *pdata - pointer to the data
 *               length - the length of the data to be written to BCM buffer
 * @param[out]: 1 - succeed
 *               0 - register programming buffer is full
 */
int IMGP_BCMBUF_WriteBlock(BCMBUF *pbcmbuf, unsigned int *pdata, unsigned int length);

/**
 * do the hardware transmission
 * @param[in] block - 0: return without waiting for transaction finishing
 *                 1: return after waiting for transaction finishing
 */
void IMGP_BCMBUF_HardwareTrans(BCMBUF *pbcmbuf, int block);

/**
 * do the hardware transaction
 * @param[in] pdata - pointer to the data block
 *               length - data length for transaction
 */
void IMGP_BCMBUF_HardwareTransBlock(const unsigned int *pdata, unsigned int length, int block);

/**
 * commit cfgQ which contains BCM DHUB programming info to interrupt service routine
 * @param[in] *cfgQ - cfgQ
 *         cpcbID - cpcb ID which this cmdQ belongs to
 *         intrType - interrupt type which this cmdQ belongs to: 0 - VBI, 1 - VDE
 * NOTE: this API is only called from VBI/VDE ISR.
 */
int IMGP_BCMDHUB_CFGQ_Commit(DHUB_CFGQ *cfgQ, int cpcbID, int intrType);

/**
 * commit cfgQ which contains DMA dhub programming info to VBI interrupt service routine
 * @param[in] *cfgQ - cfgQ
 *         cpcbID - cpcb ID which this cmdQ belongs to
 * NOTE: this API is only called from VBI/VDE ISR.
 */
int IMGP_DMADHUB_CFGQ_Commit(DHUB_CFGQ *cfgQ, int cpcbID);

/**
 * send a BCM BUF info info to a BCM cfgQ
 * @param[in] *pbcmbuf - pointer to the BCMBUF
 *         *cfgQ - target BCM cfgQ
 * NOTE: this API is only called from VBI/VDE ISR.
 */
int IMGP_BCMBUF_To_CFGQ(BCMBUF *pbcmbuf, DHUB_CFGQ *cfgQ);

/**
 * send a raw BCM BUF info to a BCM cfgQ
 * @param[in] pdata - pointer to the data block
 *         length - data length for transaction
 *         *cfgQ - target BCM cfgQ
 * NOTE: this API is only called from VBI/VDE ISR.
 */
int IMGP_BCMBUF_Raw_To_CFGQ(const UINT32 *pdata, UINT32 length, DHUB_CFGQ *cfgQ);

/**
 * send a BCM cfgQ info to a BCM cfgQ
 * @param[in] src_cfgQ - pointer to the source BCM cfgQ
 *         *cfgQ - target BCM cfgQ
 * NOTE: this API is only called from VBI/VDE ISR.
 */
int IMGP_CFGQ_To_CFGQ(DHUB_CFGQ *src_cfgQ, DHUB_CFGQ *cfgQ);

int IMGP_CFGQ_Create(DHUB_CFGQ *pCfgQ, int size);

int IMGP_CFGQ_Destroy(DHUB_CFGQ *pCfgQ);

int IMGP_CFGQ_To_BCMBUF(DHUB_CFGQ *pCfgQ, BCMBUF *pbcmbuf);

#ifdef __cplusplus
}
#endif

#endif

