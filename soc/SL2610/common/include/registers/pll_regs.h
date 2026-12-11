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

#ifndef _PLL_REGS_H_
#define _PLL_REGS_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Register MCU_PLL_CFG_CTRLA */
#define MCU_PLL_CFG_CTRLA_OFFSET                           0x00000000UL
#define MCU_PLL_CFG_CTRLA_SIZE                             32
#define MCU_PLL_CFG_CTRLA__RESET_POS                       0
#define MCU_PLL_CFG_CTRLA__RESET_WIDTH                     1
#define MCU_PLL_CFG_CTRLA__RESET_MASK                      (0x1 << MCU_PLL_CFG_CTRLA__RESET_POS)
#define MCU_PLL_CFG_CTRLA__RESET_SET(x)                    (((x) & 0x1) << MCU_PLL_CFG_CTRLA__RESET_POS)
#define MCU_PLL_CFG_CTRLA__RESET_CLEAR                     (~MCU_PLL_CFG_CTRLA__RESET_MASK)
#define MCU_PLL_CFG_CTRLA__RESET_RESET                     0x0

#define MCU_PLL_CFG_CTRLA__BYPASS_POS                      1
#define MCU_PLL_CFG_CTRLA__BYPASS_WIDTH                    1
#define MCU_PLL_CFG_CTRLA__BYPASS_MASK                     (0x1 << MCU_PLL_CFG_CTRLA__BYPASS_POS)
#define MCU_PLL_CFG_CTRLA__BYPASS_SET(x)                   (((x) & 0x1) << MCU_PLL_CFG_CTRLA__BYPASS_POS)
#define MCU_PLL_CFG_CTRLA__BYPASS_CLEAR                    (~MCU_PLL_CFG_CTRLA__BYPASS_MASK)
#define MCU_PLL_CFG_CTRLA__BYPASS_RESET                    0x0

#define MCU_PLL_CFG_CTRLA__NEWDIV_POS                      2
#define MCU_PLL_CFG_CTRLA__NEWDIV_WIDTH                    1
#define MCU_PLL_CFG_CTRLA__NEWDIV_MASK                     (0x1 << MCU_PLL_CFG_CTRLA__NEWDIV_POS)
#define MCU_PLL_CFG_CTRLA__NEWDIV_SET(x)                   (((x) & 0x1) << MCU_PLL_CFG_CTRLA__NEWDIV_POS)
#define MCU_PLL_CFG_CTRLA__NEWDIV_CLEAR                    (~MCU_PLL_CFG_CTRLA__NEWDIV_MASK)
#define MCU_PLL_CFG_CTRLA__NEWDIV_RESET                    0x0

#define MCU_PLL_CFG_CTRLA__RANGE_POS                       3
#define MCU_PLL_CFG_CTRLA__RANGE_WIDTH                     3
#define MCU_PLL_CFG_CTRLA__RANGE_MASK                      (0x7 << MCU_PLL_CFG_CTRLA__RANGE_POS)
#define MCU_PLL_CFG_CTRLA__RANGE_SET(x)                    (((x) & 0x7) << MCU_PLL_CFG_CTRLA__RANGE_POS)
#define MCU_PLL_CFG_CTRLA__RANGE_CLEAR                     (~MCU_PLL_CFG_CTRLA__RANGE_MASK)
#define MCU_PLL_CFG_CTRLA__RANGE_RESET                     0x3


/* Register MCU_PLL_CFG_CTRLB */
#define MCU_PLL_CFG_CTRLB_OFFSET                           0x00000004UL
#define MCU_PLL_CFG_CTRLB_SIZE                             32
#define MCU_PLL_CFG_CTRLB__SSMF_POS                        0
#define MCU_PLL_CFG_CTRLB__SSMF_WIDTH                      4
#define MCU_PLL_CFG_CTRLB__SSMF_MASK                       (0xF << MCU_PLL_CFG_CTRLB__SSMF_POS)
#define MCU_PLL_CFG_CTRLB__SSMF_SET(x)                     (((x) & 0xF) << MCU_PLL_CFG_CTRLB__SSMF_POS)
#define MCU_PLL_CFG_CTRLB__SSMF_CLEAR                      (~MCU_PLL_CFG_CTRLB__SSMF_MASK)
#define MCU_PLL_CFG_CTRLB__SSMF_RESET                      0x0

#define MCU_PLL_CFG_CTRLB__SSMD_POS                        4
#define MCU_PLL_CFG_CTRLB__SSMD_WIDTH                      3
#define MCU_PLL_CFG_CTRLB__SSMD_MASK                       (0x7 << MCU_PLL_CFG_CTRLB__SSMD_POS)
#define MCU_PLL_CFG_CTRLB__SSMD_SET(x)                     (((x) & 0x7) << MCU_PLL_CFG_CTRLB__SSMD_POS)
#define MCU_PLL_CFG_CTRLB__SSMD_CLEAR                      (~MCU_PLL_CFG_CTRLB__SSMD_MASK)
#define MCU_PLL_CFG_CTRLB__SSMD_RESET                      0x0

#define MCU_PLL_CFG_CTRLB__SSE_RSVD_POS                    7
#define MCU_PLL_CFG_CTRLB__SSE_RSVD_WIDTH                  1
#define MCU_PLL_CFG_CTRLB__SSE_RSVD_MASK                   (0x1 << MCU_PLL_CFG_CTRLB__SSE_RSVD_POS)
#define MCU_PLL_CFG_CTRLB__SSE_RSVD_SET(x)                 (((x) & 0x1) << MCU_PLL_CFG_CTRLB__SSE_RSVD_POS)
#define MCU_PLL_CFG_CTRLB__SSE_RSVD_CLEAR                  (~MCU_PLL_CFG_CTRLB__SSE_RSVD_MASK)
#define MCU_PLL_CFG_CTRLB__SSE_RSVD_RESET                  0x0

#define MCU_PLL_CFG_CTRLB__SSE_POS                         8
#define MCU_PLL_CFG_CTRLB__SSE_WIDTH                       1
#define MCU_PLL_CFG_CTRLB__SSE_MASK                        (0x1 << MCU_PLL_CFG_CTRLB__SSE_POS)
#define MCU_PLL_CFG_CTRLB__SSE_SET(x)                      (((x) & 0x1) << MCU_PLL_CFG_CTRLB__SSE_POS)
#define MCU_PLL_CFG_CTRLB__SSE_CLEAR                       (~MCU_PLL_CFG_CTRLB__SSE_MASK)
#define MCU_PLL_CFG_CTRLB__SSE_RESET                       0x0

#define MCU_PLL_CFG_CTRLB__SSDS_POS                        9
#define MCU_PLL_CFG_CTRLB__SSDS_WIDTH                      1
#define MCU_PLL_CFG_CTRLB__SSDS_MASK                       (0x1 << MCU_PLL_CFG_CTRLB__SSDS_POS)
#define MCU_PLL_CFG_CTRLB__SSDS_SET(x)                     (((x) & 0x1) << MCU_PLL_CFG_CTRLB__SSDS_POS)
#define MCU_PLL_CFG_CTRLB__SSDS_CLEAR                      (~MCU_PLL_CFG_CTRLB__SSDS_MASK)
#define MCU_PLL_CFG_CTRLB__SSDS_RESET                      0x0


/* Register MCU_PLL_CFG_CTRLC */
#define MCU_PLL_CFG_CTRLC_OFFSET                           0x00000008UL
#define MCU_PLL_CFG_CTRLC_SIZE                             32
#define MCU_PLL_CFG_CTRLC__DIVR_POS                        0
#define MCU_PLL_CFG_CTRLC__DIVR_WIDTH                      6
#define MCU_PLL_CFG_CTRLC__DIVR_MASK                       (0x3F << MCU_PLL_CFG_CTRLC__DIVR_POS)
#define MCU_PLL_CFG_CTRLC__DIVR_SET(x)                     (((x) & 0x3F) << MCU_PLL_CFG_CTRLC__DIVR_POS)
#define MCU_PLL_CFG_CTRLC__DIVR_CLEAR                      (~MCU_PLL_CFG_CTRLC__DIVR_MASK)
#define MCU_PLL_CFG_CTRLC__DIVR_RESET                      0x0


/* Register MCU_PLL_CFG_CTRLD */
#define MCU_PLL_CFG_CTRLD_OFFSET                           0x0000000CUL
#define MCU_PLL_CFG_CTRLD_SIZE                             32
#define MCU_PLL_CFG_CTRLD__DIVFI_POS                       0
#define MCU_PLL_CFG_CTRLD__DIVFI_WIDTH                     9
#define MCU_PLL_CFG_CTRLD__DIVFI_MASK                      (0x1FF << MCU_PLL_CFG_CTRLD__DIVFI_POS)
#define MCU_PLL_CFG_CTRLD__DIVFI_SET(x)                    (((x) & 0x1FF) << MCU_PLL_CFG_CTRLD__DIVFI_POS)
#define MCU_PLL_CFG_CTRLD__DIVFI_CLEAR                     (~MCU_PLL_CFG_CTRLD__DIVFI_MASK)
#define MCU_PLL_CFG_CTRLD__DIVFI_RESET                     0xB


/* Register MCU_PLL_CFG_CTRLE */
#define MCU_PLL_CFG_CTRLE_OFFSET                           0x00000010UL
#define MCU_PLL_CFG_CTRLE_SIZE                             32
#define MCU_PLL_CFG_CTRLE__DIVFF_POS                       0
#define MCU_PLL_CFG_CTRLE__DIVFF_WIDTH                     24
#define MCU_PLL_CFG_CTRLE__DIVFF_MASK                      (0xFFFFFF << MCU_PLL_CFG_CTRLE__DIVFF_POS)
#define MCU_PLL_CFG_CTRLE__DIVFF_SET(x)                    (((x) & 0xFFFFFF) << MCU_PLL_CFG_CTRLE__DIVFF_POS)
#define MCU_PLL_CFG_CTRLE__DIVFF_CLEAR                     (~MCU_PLL_CFG_CTRLE__DIVFF_MASK)
#define MCU_PLL_CFG_CTRLE__DIVFF_RESET                     0x0


/* Register MCU_PLL_CFG_CTRLF */
#define MCU_PLL_CFG_CTRLF_OFFSET                           0x00000014UL
#define MCU_PLL_CFG_CTRLF_SIZE                             32
#define MCU_PLL_CFG_CTRLF__DIVQ_POS                        0
#define MCU_PLL_CFG_CTRLF__DIVQ_WIDTH                      5
#define MCU_PLL_CFG_CTRLF__DIVQ_MASK                       (0x1F << MCU_PLL_CFG_CTRLF__DIVQ_POS)
#define MCU_PLL_CFG_CTRLF__DIVQ_SET(x)                     (((x) & 0x1F) << MCU_PLL_CFG_CTRLF__DIVQ_POS)
#define MCU_PLL_CFG_CTRLF__DIVQ_CLEAR                      (~MCU_PLL_CFG_CTRLF__DIVQ_MASK)
#define MCU_PLL_CFG_CTRLF__DIVQ_RESET                      0x1


/* Register MCU_PLL_CFG_CTRLG */
#define MCU_PLL_CFG_CTRLG_OFFSET                           0x00000018UL
#define MCU_PLL_CFG_CTRLG_SIZE                             32
#define MCU_PLL_CFG_CTRLG__DIVQF_POS                       0
#define MCU_PLL_CFG_CTRLG__DIVQF_WIDTH                     3
#define MCU_PLL_CFG_CTRLG__DIVQF_MASK                      (0x7 << MCU_PLL_CFG_CTRLG__DIVQF_POS)
#define MCU_PLL_CFG_CTRLG__DIVQF_SET(x)                    (((x) & 0x7) << MCU_PLL_CFG_CTRLG__DIVQF_POS)
#define MCU_PLL_CFG_CTRLG__DIVQF_CLEAR                     (~MCU_PLL_CFG_CTRLG__DIVQF_MASK)
#define MCU_PLL_CFG_CTRLG__DIVQF_RESET                     0x2


/* Register MCU_PLL_CFG_STATUS */
#define MCU_PLL_CFG_STATUS_OFFSET                          0x0000001CUL
#define MCU_PLL_CFG_STATUS_SIZE                            32
#define MCU_PLL_CFG_STATUS__LOCK_POS                       0
#define MCU_PLL_CFG_STATUS__LOCK_WIDTH                     1
#define MCU_PLL_CFG_STATUS__LOCK_MASK                      (0x1 << MCU_PLL_CFG_STATUS__LOCK_POS)
#define MCU_PLL_CFG_STATUS__LOCK_SET(x)                    (((x) & 0x1) << MCU_PLL_CFG_STATUS__LOCK_POS)
#define MCU_PLL_CFG_STATUS__LOCK_CLEAR                     (~MCU_PLL_CFG_STATUS__LOCK_MASK)
#define MCU_PLL_CFG_STATUS__LOCK_RESET                     0x0

#define MCU_PLL_CFG_STATUS__DIVACK_POS                     1
#define MCU_PLL_CFG_STATUS__DIVACK_WIDTH                   1
#define MCU_PLL_CFG_STATUS__DIVACK_MASK                    (0x1 << MCU_PLL_CFG_STATUS__DIVACK_POS)
#define MCU_PLL_CFG_STATUS__DIVACK_SET(x)                  (((x) & 0x1) << MCU_PLL_CFG_STATUS__DIVACK_POS)
#define MCU_PLL_CFG_STATUS__DIVACK_CLEAR                   (~MCU_PLL_CFG_STATUS__DIVACK_MASK)
#define MCU_PLL_CFG_STATUS__DIVACK_RESET                   0x0

#ifdef __cplusplus
}
#endif

#endif //_PLL_REGS_H_
