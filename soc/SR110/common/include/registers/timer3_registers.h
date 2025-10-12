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

#ifndef _TIMER3_REGISTERS_H_
#define _TIMER3_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define TIMER3_S_BASE_ADDRESS                                                       MEMMAP_TIMER3_BASE_ADDRESS
#define TIMER3_S_END_ADDRESS                                                        MEMMAP_TIMER3_END_ADDRESS

#define TIMER3_NS_BASE_ADDRESS                                                      MEMMAP_TIMER3_NS_BASE_ADDRESS
#define TIMER3_NS_END_ADDRESS                                                       MEMMAP_TIMER3_NS_END_ADDRESS

#define TIMER3_BASE_ADDRESS                                                         TIMER3_S_BASE_ADDRESS
#define TIMER3_END_ADDRESS                                                          TIMER3_S_END_ADDRESS


/* Register CNTFRQ*/
#define TIMER3_CNTFRQ_OFFSET                                                 0x010
#define TIMER3_CNTFRQ_SIZE                                                   32
#define TIMER3_CNTFRQ_RESET                                                  0x00000000
/*Fields for register CNTFRQ*/

/* Field CNTFRQ definitions*/
#define TIMER3_CNTFRQ__CNTFRQ_POS                                            0
#define TIMER3_CNTFRQ__CNTFRQ_WIDTH                                          32
#define TIMER3_CNTFRQ__CNTFRQ_MASK                                           (0xffffffff << TIMER3_CNTFRQ__CNTFRQ_POS)
#define TIMER3_CNTFRQ__CNTFRQ_SET(x)                                         (((x) & 0xffffffff ) << TIMER3_CNTFRQ__CNTFRQ_POS)
#define TIMER3_CNTFRQ__CNTFRQ_CLEAR                                          (~TIMER3_CNTFRQ__CNTFRQ_MASK)


/* Register CNTP_CVAL_LOW*/
#define TIMER3_CNTP_CVAL_LOW_OFFSET                                          0x020
#define TIMER3_CNTP_CVAL_LOW_SIZE                                            32
#define TIMER3_CNTP_CVAL_LOW_RESET                                           0x00000000
/*Fields for register CNTP_CVAL_LOW*/

/* Field CNTP_CVAL_LOW definitions*/
#define TIMER3_CNTP_CVAL_LOW__CNTP_CVAL_LOW_POS                              0
#define TIMER3_CNTP_CVAL_LOW__CNTP_CVAL_LOW_WIDTH                            32
#define TIMER3_CNTP_CVAL_LOW__CNTP_CVAL_LOW_MASK                             (0xffffffff << TIMER3_CNTP_CVAL_LOW__CNTP_CVAL_LOW_POS)
#define TIMER3_CNTP_CVAL_LOW__CNTP_CVAL_LOW_SET(x)                           (((x) & 0xffffffff ) << TIMER3_CNTP_CVAL_LOW__CNTP_CVAL_LOW_POS)
#define TIMER3_CNTP_CVAL_LOW__CNTP_CVAL_LOW_CLEAR                            (~TIMER3_CNTP_CVAL_LOW__CNTP_CVAL_LOW_MASK)


/* Register CNTP_CVAL_HIGH*/
#define TIMER3_CNTP_CVAL_HIGH_OFFSET                                         0x024
#define TIMER3_CNTP_CVAL_HIGH_SIZE                                           32
#define TIMER3_CNTP_CVAL_HIGH_RESET                                          0x00000000
/*Fields for register CNTP_CVAL_HIGH*/

/* Field CNTP_CVAL_HIGH definitions*/
#define TIMER3_CNTP_CVAL_HIGH__CNTP_CVAL_HIGH_POS                            0
#define TIMER3_CNTP_CVAL_HIGH__CNTP_CVAL_HIGH_WIDTH                          32
#define TIMER3_CNTP_CVAL_HIGH__CNTP_CVAL_HIGH_MASK                           (0xffffffff << TIMER3_CNTP_CVAL_HIGH__CNTP_CVAL_HIGH_POS)
#define TIMER3_CNTP_CVAL_HIGH__CNTP_CVAL_HIGH_SET(x)                         (((x) & 0xffffffff ) << TIMER3_CNTP_CVAL_HIGH__CNTP_CVAL_HIGH_POS)
#define TIMER3_CNTP_CVAL_HIGH__CNTP_CVAL_HIGH_CLEAR                          (~TIMER3_CNTP_CVAL_HIGH__CNTP_CVAL_HIGH_MASK)


/* Register CNTP_TVAL*/
#define TIMER3_CNTP_TVAL_OFFSET                                   			 0x028
#define TIMER3_CNTP_TVAL_SIZE                                     			 32
#define TIMER3_CNTP_TVAL_RESET                                    			 0x00000000
/*Fields for register CNTP_TVAL*/

/* Field CNTP_TVAL definitions*/
#define TIMER3_CNTP_TVAL__CNTP_TVAL_POS                           			 0
#define TIMER3_CNTP_TVAL__CNTP_TVAL_WIDTH                         			 32
#define TIMER3_CNTP_TVAL__CNTP_TVAL_MASK                          			 (0xffffffff << TIMER3_CNTP_TVAL__CNTP_TVAL_POS)
#define TIMER3_CNTP_TVAL__CNTP_TVAL_SET(x)                        			 (((x) & 0xffffffff ) << TIMER3_CNTP_TVAL__CNTP_TVAL_POS)
#define TIMER3_CNTP_TVAL__CNTP_TVAL_CLEAR                         			 (~TIMER3_CNTP_TVAL__CNTP_TVAL_MASK)


/* Register CNTP_CTL*/
#define TIMER3_CNTP_CTL_OFFSET                                               0x02C
#define TIMER3_CNTP_CTL_SIZE                                                 32
#define TIMER3_CNTP_CTL_RESET                                                0x0
/*Fields for register CNTP_CTL*/

/* Field Reserved_31_3 definitions*/
#define TIMER3_CNTP_CTL__Reserved_31_3_POS                                   Reserved
#define TIMER3_CNTP_CTL__Reserved_31_3_WIDTH                                 29
#define TIMER3_CNTP_CTL__Reserved_31_3_MASK                                  (0xff << TIMER3_CNTP_CTL__Reserved_31_3_POS)
#define TIMER3_CNTP_CTL__Reserved_31_3_SET(x)                                (((x) & 0xf ) << TIMER3_CNTP_CTL__Reserved_31_3_POS)
#define TIMER3_CNTP_CTL__Reserved_31_3_CLEAR                                 (~TIMER3_CNTP_CTL__Reserved_31_3_MASK)

/* Field ISTATUS definitions*/
#define TIMER3_CNTP_CTL__ISTATUS_POS                                         2
#define TIMER3_CNTP_CTL__ISTATUS_WIDTH                                       1
#define TIMER3_CNTP_CTL__ISTATUS_MASK                                        (0x1 << TIMER3_CNTP_CTL__ISTATUS_POS)
#define TIMER3_CNTP_CTL__ISTATUS_SET(x)                                      (((x) & 0x1 ) << TIMER3_CNTP_CTL__ISTATUS_POS)
#define TIMER3_CNTP_CTL__ISTATUS_CLEAR                                       (~TIMER3_CNTP_CTL__ISTATUS_MASK)

/* Field IMASK definitions*/
#define TIMER3_CNTP_CTL__IMASK_POS                                           1
#define TIMER3_CNTP_CTL__IMASK_WIDTH                                         1
#define TIMER3_CNTP_CTL__IMASK_MASK                                          (0x1 << TIMER3_CNTP_CTL__IMASK_POS)
#define TIMER3_CNTP_CTL__IMASK_SET(x)                                        (((x) & 0x1 ) << TIMER3_CNTP_CTL__IMASK_POS)
#define TIMER3_CNTP_CTL__IMASK_CLEAR                                         (~TIMER3_CNTP_CTL__IMASK_MASK)

/* Field ENABLE definitions*/
#define TIMER3_CNTP_CTL__ENABLE_POS                                          0
#define TIMER3_CNTP_CTL__ENABLE_WIDTH                                        1
#define TIMER3_CNTP_CTL__ENABLE_MASK                                         (0x1 << TIMER3_CNTP_CTL__ENABLE_POS)
#define TIMER3_CNTP_CTL__ENABLE_SET(x)                                       (((x) & 0x1 ) << TIMER3_CNTP_CTL__ENABLE_POS)
#define TIMER3_CNTP_CTL__ENABLE_CLEAR                                        (~TIMER3_CNTP_CTL__ENABLE_MASK)


/* Register CNTP_AIVAL_RELOAD*/
#define TIMER3_CNTP_AIVAL_RELOAD_OFFSET                                   	 0x048
#define TIMER3_CNTP_AIVAL_RELOAD_SIZE                                     	 32
#define TIMER3_CNTP_AIVAL_RELOAD_RESET                                    	 0x00000000
/*Fields for register CNTP_AIVAL_RELOAD*/

/* Field CNTP_AIVAL_RELOAD definitions*/
#define TIMER3_CNTP_AIVAL_RELOAD__CNTP_AIVAL_RELOAD_POS                      0
#define TIMER3_CNTP_AIVAL_RELOAD__CNTP_AIVAL_RELOAD_WIDTH                    32
#define TIMER3_CNTP_AIVAL_RELOAD__CNTP_AIVAL_RELOAD_MASK                     (0xffffffff << TIMER3_CNTP_AIVAL_RELOAD__CNTP_AIVAL_RELOAD_POS)
#define TIMER3_CNTP_AIVAL_RELOAD__CNTP_AIVAL_RELOAD_SET(x)                   (((x) & 0xffffffff ) << TIMER3_CNTP_AIVAL_RELOAD__CNTP_AIVAL_RELOAD_POS)
#define TIMER3_CNTP_AIVAL_RELOAD__CNTP_AIVAL_RELOAD_CLEAR                    (~TIMER3_CNTP_AIVAL_RELOAD__CNTP_AIVAL_RELOAD_MASK)


/* Register CNTP_AIVAL_CTL*/
#define TIMER3_CNTP_AIVAL_CTL_OFFSET                                         0x04C
#define TIMER3_CNTP_AIVAL_CTL_SIZE                                           32
#define TIMER3_CNTP_AIVAL_CTL_RESET                                          0x0
/*Fields for register CNTP_AIVAL_CTL*/

/* Field Reserved_31_2 definitions*/
#define TIMER3_CNTP_AIVAL_CTL__Reserved_31_2_POS                             Reserved
#define TIMER3_CNTP_AIVAL_CTL__Reserved_31_2_WIDTH                           30
#define TIMER3_CNTP_AIVAL_CTL__Reserved_31_2_MASK                            (0xff << TIMER3_CNTP_AIVAL_CTL__Reserved_31_2_POS)
#define TIMER3_CNTP_AIVAL_CTL__Reserved_31_2_SET(x)                          (((x) & 0xf ) << TIMER3_CNTP_AIVAL_CTL__Reserved_31_2_POS)
#define TIMER3_CNTP_AIVAL_CTL__Reserved_31_2_CLEAR                           (~TIMER3_CNTP_AIVAL_CTL__Reserved_31_2_MASK)

/* Field CLR definitions*/
#define TIMER3_CNTP_AIVAL_CTL__CLR_POS                                       1
#define TIMER3_CNTP_AIVAL_CTL__CLR_WIDTH                                     1
#define TIMER3_CNTP_AIVAL_CTL__CLR_MASK                                      (0x1 << TIMER3_CNTP_AIVAL_CTL__CLR_POS)
#define TIMER3_CNTP_AIVAL_CTL__CLR_SET(x)                                    (((x) & 0x1 ) << TIMER3_CNTP_AIVAL_CTL__CLR_POS)
#define TIMER3_CNTP_AIVAL_CTL__CLR_CLEAR                                     (~TIMER3_CNTP_AIVAL_CTL__CLR_MASK)

/* Field EN definitions*/
#define TIMER3_CNTP_AIVAL_CTL__EN_POS                                        0
#define TIMER3_CNTP_AIVAL_CTL__EN_WIDTH                                      1
#define TIMER3_CNTP_AIVAL_CTL__EN_MASK                                       (0x1 << TIMER3_CNTP_AIVAL_CTL__EN_POS)
#define TIMER3_CNTP_AIVAL_CTL__EN_SET(x)                                     (((x) & 0x1 ) << TIMER3_CNTP_AIVAL_CTL__EN_POS)
#define TIMER3_CNTP_AIVAL_CTL__EN_CLEAR                                      (~TIMER3_CNTP_AIVAL_CTL__EN_MASK)


#ifdef __cplusplus
}
#endif

#endif // _TIMER3_REGISTERS_H_
