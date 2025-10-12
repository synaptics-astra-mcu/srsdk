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

#ifndef _SYSCOUNT_CTRL_REGISTERS_H_
#define _SYSCOUNT_CTRL_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define SYSCOUNT_CTRL_S_BASE_ADDRESS                                              MEMMAP_SYSCOUNT_CTRL_S_BASE_ADDRESS
#define SYSCOUNT_CTRL_S_END_ADDRESS                                               MEMMAP_SYSCOUNT_CTRL_S_END_ADDRESS

	// This is required since Driver SW already is using following defines in the code
#define SYSCOUNT_CTRL_BASE_ADDRESS                                                  SYSCOUNT_CTRL_S_BASE_ADDRESS
#define SYSCOUNT_CTRL_END_ADDRESS                                                   SYSCOUNT_CTRL_S_END_ADDRESS


/* Register CNTCR*/
#define SYSCOUNT_CTRL_CNTCR_OFFSET                                                  0x000
#define SYSCOUNT_CTRL_CNTCR_SIZE                                                    32
#define SYSCOUNT_CTRL_CNTCR_RESET                                                   0x0
/*Fields for register CNTCR*/

/* Field Reserved_31_6 definitions*/
#define SYSCOUNT_CTRL_CNTCR__Reserved_31_6_POS                                      Reserved
#define SYSCOUNT_CTRL_CNTCR__Reserved_31_6_WIDTH                                    26
#define SYSCOUNT_CTRL_CNTCR__Reserved_31_6_MASK                                     (0xff << SYSCOUNT_CTRL_CNTCR__Reserved_31_6_POS)
#define SYSCOUNT_CTRL_CNTCR__Reserved_31_6_SET(x)                                   (((x) & 0xf ) << SYSCOUNT_CTRL_CNTCR__Reserved_31_6_POS)
#define SYSCOUNT_CTRL_CNTCR__Reserved_31_6_CLEAR                                    (~SYSCOUNT_CTRL_CNTCR__Reserved_31_6_MASK)

/* Field INTRCLR definitions*/
#define SYSCOUNT_CTRL_CNTCR__INTRCLR_POS                                            5
#define SYSCOUNT_CTRL_CNTCR__INTRCLR_WIDTH                                          1
#define SYSCOUNT_CTRL_CNTCR__INTRCLR_MASK                                           (0x1 << SYSCOUNT_CTRL_CNTCR__INTRCLR_POS)
#define SYSCOUNT_CTRL_CNTCR__INTRCLR_SET(x)                                         (((x) & 0x1 ) << SYSCOUNT_CTRL_CNTCR__INTRCLR_POS)
#define SYSCOUNT_CTRL_CNTCR__INTRCLR_CLEAR                                          (~SYSCOUNT_CTRL_CNTCR__INTRCLR_MASK)

/* Field PSLVERRDIS definitions*/
#define SYSCOUNT_CTRL_CNTCR__PSLVERRDIS_POS                                         4
#define SYSCOUNT_CTRL_CNTCR__PSLVERRDIS_WIDTH                                       1
#define SYSCOUNT_CTRL_CNTCR__PSLVERRDIS_MASK                                        (0x1 << SYSCOUNT_CTRL_CNTCR__PSLVERRDIS_POS)
#define SYSCOUNT_CTRL_CNTCR__PSLVERRDIS_SET(x)                                      (((x) & 0x1 ) << SYSCOUNT_CTRL_CNTCR__PSLVERRDIS_POS)
#define SYSCOUNT_CTRL_CNTCR__PSLVERRDIS_CLEAR                                       (~SYSCOUNT_CTRL_CNTCR__PSLVERRDIS_MASK)

/* Field INTRMASK definitions*/
#define SYSCOUNT_CTRL_CNTCR__INTRMASK_POS                                           3
#define SYSCOUNT_CTRL_CNTCR__INTRMASK_WIDTH                                         1
#define SYSCOUNT_CTRL_CNTCR__INTRMASK_MASK                                          (0x1 << SYSCOUNT_CTRL_CNTCR__INTRMASK_POS)
#define SYSCOUNT_CTRL_CNTCR__INTRMASK_SET(x)                                        (((x) & 0x1 ) << SYSCOUNT_CTRL_CNTCR__INTRMASK_POS)
#define SYSCOUNT_CTRL_CNTCR__INTRMASK_CLEAR                                         (~SYSCOUNT_CTRL_CNTCR__INTRMASK_MASK)

/* Field SCEN definitions*/
#define SYSCOUNT_CTRL_CNTCR__SCEN_POS                                               2
#define SYSCOUNT_CTRL_CNTCR__SCEN_WIDTH                                             1
#define SYSCOUNT_CTRL_CNTCR__SCEN_MASK                                              (0x1 << SYSCOUNT_CTRL_CNTCR__SCEN_POS)
#define SYSCOUNT_CTRL_CNTCR__SCEN_SET(x)                                            (((x) & 0x1 ) << SYSCOUNT_CTRL_CNTCR__SCEN_POS)
#define SYSCOUNT_CTRL_CNTCR__SCEN_CLEAR                                             (~SYSCOUNT_CTRL_CNTCR__SCEN_MASK)

/* Field HDBG definitions*/
#define SYSCOUNT_CTRL_CNTCR__HDBG_POS                                               1
#define SYSCOUNT_CTRL_CNTCR__HDBG_WIDTH                                             1
#define SYSCOUNT_CTRL_CNTCR__HDBG_MASK                                              (0x1 << SYSCOUNT_CTRL_CNTCR__HDBG_POS)
#define SYSCOUNT_CTRL_CNTCR__HDBG_SET(x)                                            (((x) & 0x1 ) << SYSCOUNT_CTRL_CNTCR__HDBG_POS)
#define SYSCOUNT_CTRL_CNTCR__HDBG_CLEAR                                             (~SYSCOUNT_CTRL_CNTCR__HDBG_MASK)

/* Field EN definitions*/
#define SYSCOUNT_CTRL_CNTCR__EN_POS                                                 0
#define SYSCOUNT_CTRL_CNTCR__EN_WIDTH                                               1
#define SYSCOUNT_CTRL_CNTCR__EN_MASK                                                (0x1 << SYSCOUNT_CTRL_CNTCR__EN_POS)
#define SYSCOUNT_CTRL_CNTCR__EN_SET(x)                                              (((x) & 0x1 ) << SYSCOUNT_CTRL_CNTCR__EN_POS)
#define SYSCOUNT_CTRL_CNTCR__EN_CLEAR                                               (~SYSCOUNT_CTRL_CNTCR__EN_MASK)


/* Register CNTCV_LOW*/
#define SYSCOUNT_CTRL_CNTCV_LOW_OFFSET                                              0x008
#define SYSCOUNT_CTRL_CNTCV_LOW_SIZE                                                32
#define SYSCOUNT_CTRL_CNTCV_LOW_RESET                                               0x00000000
/*Fields for register CNTCV_LOW*/

/* Field CNTCV_LOW definitions*/
#define SYSCOUNT_CTRL_CNTCV_LOW__CNTCV_LOW_POS                                      0
#define SYSCOUNT_CTRL_CNTCV_LOW__CNTCV_LOW_WIDTH                                    32
#define SYSCOUNT_CTRL_CNTCV_LOW__CNTCV_LOW_MASK                                     (0xffffffff << SYSCOUNT_CTRL_CNTCV_LOW__CNTCV_LOW_POS)
#define SYSCOUNT_CTRL_CNTCV_LOW__CNTCV_LOW_SET(x)                                   (((x) & 0xffffffff ) << SYSCOUNT_CTRL_CNTCV_LOW__CNTCV_LOW_POS)
#define SYSCOUNT_CTRL_CNTCV_LOW__CNTCV_LOW_CLEAR                                    (~SYSCOUNT_CTRL_CNTCV_LOW__CNTCV_LOW_MASK)


/* Register CNTCV_HIGH*/
#define SYSCOUNT_CTRL_CNTCV_HIGH_OFFSET                                             0x00C
#define SYSCOUNT_CTRL_CNTCV_HIGH_SIZE                                               32
#define SYSCOUNT_CTRL_CNTCV_HIGH_RESET                                              0x00000000
/*Fields for register CNTCV_HIGH*/

/* Field CNTCV_HIGH definitions*/
#define SYSCOUNT_CTRL_CNTCV_HIGH__CNTCV_HIGH_POS                                    0
#define SYSCOUNT_CTRL_CNTCV_HIGH__CNTCV_HIGH_WIDTH                                  32
#define SYSCOUNT_CTRL_CNTCV_HIGH__CNTCV_HIGH_MASK                                   (0xffffffff << SYSCOUNT_CTRL_CNTCV_HIGH__CNTCV_HIGH_POS)
#define SYSCOUNT_CTRL_CNTCV_HIGH__CNTCV_HIGH_SET(x)                                 (((x) & 0xffffffff ) << SYSCOUNT_CTRL_CNTCV_HIGH__CNTCV_HIGH_POS)
#define SYSCOUNT_CTRL_CNTCV_HIGH__CNTCV_HIGH_CLEAR                                  (~SYSCOUNT_CTRL_CNTCV_HIGH__CNTCV_HIGH_MASK)


#ifdef __cplusplus
}
#endif

#endif // _SYSCOUNT_CTRL_REGISTERS_H_
