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

#ifndef _IMG_BCM_REGISTERS_H_
#define _IMG_BCM_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       6P4

#define IMG_BCM_S_BASE_ADDRESS                                                      MEMMAP_IMG_BCM_BASE_ADDRESS
#define IMG_BCM_S_END_ADDRESS                                                       MEMMAP_IMG_BCM_END_ADDRESS

#define IMG_BCM_NS_BASE_ADDRESS                                                     MEMMAP_IMG_BCM_NS_BASE_ADDRESS
#define IMG_BCM_NS_END_ADDRESS                                                      MEMMAP_IMG_BCM_NS_END_ADDRESS

#define IMG_BCM_BASE_ADDRESS                                                        IMG_BCM_S_BASE_ADDRESS
#define IMG_BCM_END_ADDRESS                                                         IMG_BCM_S_END_ADDRESS


/* Register IMAGEPROC_MEM*/
#define IMG_BCM_IMAGEPROC_MEM_OFFSET                                                0x0
#define IMG_BCM_IMAGEPROC_MEM_SIZE                                                  32
#define IMG_BCM_IMAGEPROC_MEM_RESET                                                 0x0

/* Fields for register IMAGEPROC_MEM */

/* Field MEMORY definitions */
#define IMG_BCM_IMAGEPROC_MEM__MEMORY_POS                                           0
#define IMG_BCM_IMAGEPROC_MEM__MEMORY_WIDTH                                         32
#define IMG_BCM_IMAGEPROC_MEM__MEMORY_MASK                                          (0xffffffff << IMG_BCM_IMAGEPROC_MEM__MEMORY_POS)
#define IMG_BCM_IMAGEPROC_MEM__MEMORY_SET(x)                                        (((x) & 0xffffffff ) << IMG_BCM_IMAGEPROC_MEM__MEMORY_POS)
#define IMG_BCM_IMAGEPROC_MEM__MEMORY_CLEAR                                         (~IMG_BCM_IMAGEPROC_MEM__MEMORY_MASK)
#define IMG_BCM_IMAGEPROC_MEM__MEMORY_RESET                                         0x0


/* Register IMAGEPROC_BCM_Q0*/
#define IMG_BCM_IMAGEPROC_BCM_Q0_OFFSET                                             0x100
#define IMG_BCM_IMAGEPROC_BCM_Q0_SIZE                                               32
#define IMG_BCM_IMAGEPROC_BCM_Q0_RESET                                              0x1f

/* Fields for register IMAGEPROC_BCM_Q0 */

/* Field MUX definitions */
#define IMG_BCM_IMAGEPROC_BCM_Q0__MUX_POS                                           0
#define IMG_BCM_IMAGEPROC_BCM_Q0__MUX_WIDTH                                         5
#define IMG_BCM_IMAGEPROC_BCM_Q0__MUX_MASK                                          (0x1f << IMG_BCM_IMAGEPROC_BCM_Q0__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q0__MUX_SET(x)                                        (((x) & 0x1f ) << IMG_BCM_IMAGEPROC_BCM_Q0__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q0__MUX_CLEAR                                         (~IMG_BCM_IMAGEPROC_BCM_Q0__MUX_MASK)
#define IMG_BCM_IMAGEPROC_BCM_Q0__MUX_RESET                                         0x1F


/* Register IMAGEPROC_BCM_Q1*/
#define IMG_BCM_IMAGEPROC_BCM_Q1_OFFSET                                             0x104
#define IMG_BCM_IMAGEPROC_BCM_Q1_SIZE                                               32
#define IMG_BCM_IMAGEPROC_BCM_Q1_RESET                                              0x1f

/* Fields for register IMAGEPROC_BCM_Q1 */

/* Field MUX definitions */
#define IMG_BCM_IMAGEPROC_BCM_Q1__MUX_POS                                           0
#define IMG_BCM_IMAGEPROC_BCM_Q1__MUX_WIDTH                                         5
#define IMG_BCM_IMAGEPROC_BCM_Q1__MUX_MASK                                          (0x1f << IMG_BCM_IMAGEPROC_BCM_Q1__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q1__MUX_SET(x)                                        (((x) & 0x1f ) << IMG_BCM_IMAGEPROC_BCM_Q1__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q1__MUX_CLEAR                                         (~IMG_BCM_IMAGEPROC_BCM_Q1__MUX_MASK)
#define IMG_BCM_IMAGEPROC_BCM_Q1__MUX_RESET                                         0x1F


/* Register IMAGEPROC_BCM_Q2*/
#define IMG_BCM_IMAGEPROC_BCM_Q2_OFFSET                                             0x108
#define IMG_BCM_IMAGEPROC_BCM_Q2_SIZE                                               32
#define IMG_BCM_IMAGEPROC_BCM_Q2_RESET                                              0x1f

/* Fields for register IMAGEPROC_BCM_Q2 */

/* Field MUX definitions */
#define IMG_BCM_IMAGEPROC_BCM_Q2__MUX_POS                                           0
#define IMG_BCM_IMAGEPROC_BCM_Q2__MUX_WIDTH                                         5
#define IMG_BCM_IMAGEPROC_BCM_Q2__MUX_MASK                                          (0x1f << IMG_BCM_IMAGEPROC_BCM_Q2__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q2__MUX_SET(x)                                        (((x) & 0x1f ) << IMG_BCM_IMAGEPROC_BCM_Q2__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q2__MUX_CLEAR                                         (~IMG_BCM_IMAGEPROC_BCM_Q2__MUX_MASK)
#define IMG_BCM_IMAGEPROC_BCM_Q2__MUX_RESET                                         0x1F


/* Register IMAGEPROC_BCM_Q3*/
#define IMG_BCM_IMAGEPROC_BCM_Q3_OFFSET                                             0x10C
#define IMG_BCM_IMAGEPROC_BCM_Q3_SIZE                                               32
#define IMG_BCM_IMAGEPROC_BCM_Q3_RESET                                              0x1f

/* Fields for register IMAGEPROC_BCM_Q3 */

/* Field MUX definitions */
#define IMG_BCM_IMAGEPROC_BCM_Q3__MUX_POS                                           0
#define IMG_BCM_IMAGEPROC_BCM_Q3__MUX_WIDTH                                         5
#define IMG_BCM_IMAGEPROC_BCM_Q3__MUX_MASK                                          (0x1f << IMG_BCM_IMAGEPROC_BCM_Q3__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q3__MUX_SET(x)                                        (((x) & 0x1f ) << IMG_BCM_IMAGEPROC_BCM_Q3__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q3__MUX_CLEAR                                         (~IMG_BCM_IMAGEPROC_BCM_Q3__MUX_MASK)
#define IMG_BCM_IMAGEPROC_BCM_Q3__MUX_RESET                                         0x1F


/* Register IMAGEPROC_BCM_Q4*/
#define IMG_BCM_IMAGEPROC_BCM_Q4_OFFSET                                             0x110
#define IMG_BCM_IMAGEPROC_BCM_Q4_SIZE                                               32
#define IMG_BCM_IMAGEPROC_BCM_Q4_RESET                                              0x1f

/* Fields for register IMAGEPROC_BCM_Q4 */

/* Field MUX definitions */
#define IMG_BCM_IMAGEPROC_BCM_Q4__MUX_POS                                           0
#define IMG_BCM_IMAGEPROC_BCM_Q4__MUX_WIDTH                                         5
#define IMG_BCM_IMAGEPROC_BCM_Q4__MUX_MASK                                          (0x1f << IMG_BCM_IMAGEPROC_BCM_Q4__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q4__MUX_SET(x)                                        (((x) & 0x1f ) << IMG_BCM_IMAGEPROC_BCM_Q4__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q4__MUX_CLEAR                                         (~IMG_BCM_IMAGEPROC_BCM_Q4__MUX_MASK)
#define IMG_BCM_IMAGEPROC_BCM_Q4__MUX_RESET                                         0x1F


/* Register IMAGEPROC_BCM_Q5*/
#define IMG_BCM_IMAGEPROC_BCM_Q5_OFFSET                                             0x114
#define IMG_BCM_IMAGEPROC_BCM_Q5_SIZE                                               32
#define IMG_BCM_IMAGEPROC_BCM_Q5_RESET                                              0x1f

/* Fields for register IMAGEPROC_BCM_Q5 */

/* Field MUX definitions */
#define IMG_BCM_IMAGEPROC_BCM_Q5__MUX_POS                                           0
#define IMG_BCM_IMAGEPROC_BCM_Q5__MUX_WIDTH                                         5
#define IMG_BCM_IMAGEPROC_BCM_Q5__MUX_MASK                                          (0x1f << IMG_BCM_IMAGEPROC_BCM_Q5__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q5__MUX_SET(x)                                        (((x) & 0x1f ) << IMG_BCM_IMAGEPROC_BCM_Q5__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q5__MUX_CLEAR                                         (~IMG_BCM_IMAGEPROC_BCM_Q5__MUX_MASK)
#define IMG_BCM_IMAGEPROC_BCM_Q5__MUX_RESET                                         0x1F


/* Register IMAGEPROC_BCM_Q6*/
#define IMG_BCM_IMAGEPROC_BCM_Q6_OFFSET                                             0x118
#define IMG_BCM_IMAGEPROC_BCM_Q6_SIZE                                               32
#define IMG_BCM_IMAGEPROC_BCM_Q6_RESET                                              0x1f

/* Fields for register IMAGEPROC_BCM_Q6 */

/* Field MUX definitions */
#define IMG_BCM_IMAGEPROC_BCM_Q6__MUX_POS                                           0
#define IMG_BCM_IMAGEPROC_BCM_Q6__MUX_WIDTH                                         5
#define IMG_BCM_IMAGEPROC_BCM_Q6__MUX_MASK                                          (0x1f << IMG_BCM_IMAGEPROC_BCM_Q6__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q6__MUX_SET(x)                                        (((x) & 0x1f ) << IMG_BCM_IMAGEPROC_BCM_Q6__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q6__MUX_CLEAR                                         (~IMG_BCM_IMAGEPROC_BCM_Q6__MUX_MASK)
#define IMG_BCM_IMAGEPROC_BCM_Q6__MUX_RESET                                         0x1F


/* Register IMAGEPROC_BCM_Q7*/
#define IMG_BCM_IMAGEPROC_BCM_Q7_OFFSET                                             0x11C
#define IMG_BCM_IMAGEPROC_BCM_Q7_SIZE                                               32
#define IMG_BCM_IMAGEPROC_BCM_Q7_RESET                                              0x1f

/* Fields for register IMAGEPROC_BCM_Q7 */

/* Field MUX definitions */
#define IMG_BCM_IMAGEPROC_BCM_Q7__MUX_POS                                           0
#define IMG_BCM_IMAGEPROC_BCM_Q7__MUX_WIDTH                                         5
#define IMG_BCM_IMAGEPROC_BCM_Q7__MUX_MASK                                          (0x1f << IMG_BCM_IMAGEPROC_BCM_Q7__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q7__MUX_SET(x)                                        (((x) & 0x1f ) << IMG_BCM_IMAGEPROC_BCM_Q7__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q7__MUX_CLEAR                                         (~IMG_BCM_IMAGEPROC_BCM_Q7__MUX_MASK)
#define IMG_BCM_IMAGEPROC_BCM_Q7__MUX_RESET                                         0x1F


/* Register IMAGEPROC_BCM_Q8*/
#define IMG_BCM_IMAGEPROC_BCM_Q8_OFFSET                                             0x120
#define IMG_BCM_IMAGEPROC_BCM_Q8_SIZE                                               32
#define IMG_BCM_IMAGEPROC_BCM_Q8_RESET                                              0x1f

/* Fields for register IMAGEPROC_BCM_Q8 */

/* Field MUX definitions */
#define IMG_BCM_IMAGEPROC_BCM_Q8__MUX_POS                                           0
#define IMG_BCM_IMAGEPROC_BCM_Q8__MUX_WIDTH                                         5
#define IMG_BCM_IMAGEPROC_BCM_Q8__MUX_MASK                                          (0x1f << IMG_BCM_IMAGEPROC_BCM_Q8__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q8__MUX_SET(x)                                        (((x) & 0x1f ) << IMG_BCM_IMAGEPROC_BCM_Q8__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q8__MUX_CLEAR                                         (~IMG_BCM_IMAGEPROC_BCM_Q8__MUX_MASK)
#define IMG_BCM_IMAGEPROC_BCM_Q8__MUX_RESET                                         0x1F


/* Register IMAGEPROC_BCM_Q9*/
#define IMG_BCM_IMAGEPROC_BCM_Q9_OFFSET                                             0x124
#define IMG_BCM_IMAGEPROC_BCM_Q9_SIZE                                               32
#define IMG_BCM_IMAGEPROC_BCM_Q9_RESET                                              0x1f

/* Fields for register IMAGEPROC_BCM_Q9 */

/* Field MUX definitions */
#define IMG_BCM_IMAGEPROC_BCM_Q9__MUX_POS                                           0
#define IMG_BCM_IMAGEPROC_BCM_Q9__MUX_WIDTH                                         5
#define IMG_BCM_IMAGEPROC_BCM_Q9__MUX_MASK                                          (0x1f << IMG_BCM_IMAGEPROC_BCM_Q9__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q9__MUX_SET(x)                                        (((x) & 0x1f ) << IMG_BCM_IMAGEPROC_BCM_Q9__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q9__MUX_CLEAR                                         (~IMG_BCM_IMAGEPROC_BCM_Q9__MUX_MASK)
#define IMG_BCM_IMAGEPROC_BCM_Q9__MUX_RESET                                         0x1F


/* Register IMAGEPROC_BCM_Q10*/
#define IMG_BCM_IMAGEPROC_BCM_Q10_OFFSET                                            0x128
#define IMG_BCM_IMAGEPROC_BCM_Q10_SIZE                                              32
#define IMG_BCM_IMAGEPROC_BCM_Q10_RESET                                             0x1f

/* Fields for register IMAGEPROC_BCM_Q10 */

/* Field MUX definitions */
#define IMG_BCM_IMAGEPROC_BCM_Q10__MUX_POS                                          0
#define IMG_BCM_IMAGEPROC_BCM_Q10__MUX_WIDTH                                        5
#define IMG_BCM_IMAGEPROC_BCM_Q10__MUX_MASK                                         (0x1f << IMG_BCM_IMAGEPROC_BCM_Q10__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q10__MUX_SET(x)                                       (((x) & 0x1f ) << IMG_BCM_IMAGEPROC_BCM_Q10__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q10__MUX_CLEAR                                        (~IMG_BCM_IMAGEPROC_BCM_Q10__MUX_MASK)
#define IMG_BCM_IMAGEPROC_BCM_Q10__MUX_RESET                                        0x1F


/* Register IMAGEPROC_BCM_Q11*/
#define IMG_BCM_IMAGEPROC_BCM_Q11_OFFSET                                            0x12C
#define IMG_BCM_IMAGEPROC_BCM_Q11_SIZE                                              32
#define IMG_BCM_IMAGEPROC_BCM_Q11_RESET                                             0x1f

/* Fields for register IMAGEPROC_BCM_Q11 */

/* Field MUX definitions */
#define IMG_BCM_IMAGEPROC_BCM_Q11__MUX_POS                                          0
#define IMG_BCM_IMAGEPROC_BCM_Q11__MUX_WIDTH                                        5
#define IMG_BCM_IMAGEPROC_BCM_Q11__MUX_MASK                                         (0x1f << IMG_BCM_IMAGEPROC_BCM_Q11__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q11__MUX_SET(x)                                       (((x) & 0x1f ) << IMG_BCM_IMAGEPROC_BCM_Q11__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q11__MUX_CLEAR                                        (~IMG_BCM_IMAGEPROC_BCM_Q11__MUX_MASK)
#define IMG_BCM_IMAGEPROC_BCM_Q11__MUX_RESET                                        0x1F


/* Register IMAGEPROC_BCM_Q14*/
#define IMG_BCM_IMAGEPROC_BCM_Q14_OFFSET                                            0x130
#define IMG_BCM_IMAGEPROC_BCM_Q14_SIZE                                              32
#define IMG_BCM_IMAGEPROC_BCM_Q14_RESET                                             0x1f

/* Fields for register IMAGEPROC_BCM_Q14 */

/* Field MUX definitions */
#define IMG_BCM_IMAGEPROC_BCM_Q14__MUX_POS                                          0
#define IMG_BCM_IMAGEPROC_BCM_Q14__MUX_WIDTH                                        5
#define IMG_BCM_IMAGEPROC_BCM_Q14__MUX_MASK                                         (0x1f << IMG_BCM_IMAGEPROC_BCM_Q14__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q14__MUX_SET(x)                                       (((x) & 0x1f ) << IMG_BCM_IMAGEPROC_BCM_Q14__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q14__MUX_CLEAR                                        (~IMG_BCM_IMAGEPROC_BCM_Q14__MUX_MASK)
#define IMG_BCM_IMAGEPROC_BCM_Q14__MUX_RESET                                        0x1F


/* Register IMAGEPROC_BCM_Q15*/
#define IMG_BCM_IMAGEPROC_BCM_Q15_OFFSET                                            0x134
#define IMG_BCM_IMAGEPROC_BCM_Q15_SIZE                                              32
#define IMG_BCM_IMAGEPROC_BCM_Q15_RESET                                             0x1f

/* Fields for register IMAGEPROC_BCM_Q15 */

/* Field MUX definitions */
#define IMG_BCM_IMAGEPROC_BCM_Q15__MUX_POS                                          0
#define IMG_BCM_IMAGEPROC_BCM_Q15__MUX_WIDTH                                        5
#define IMG_BCM_IMAGEPROC_BCM_Q15__MUX_MASK                                         (0x1f << IMG_BCM_IMAGEPROC_BCM_Q15__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q15__MUX_SET(x)                                       (((x) & 0x1f ) << IMG_BCM_IMAGEPROC_BCM_Q15__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q15__MUX_CLEAR                                        (~IMG_BCM_IMAGEPROC_BCM_Q15__MUX_MASK)
#define IMG_BCM_IMAGEPROC_BCM_Q15__MUX_RESET                                        0x1F


/* Register IMAGEPROC_BCM_Q16*/
#define IMG_BCM_IMAGEPROC_BCM_Q16_OFFSET                                            0x138
#define IMG_BCM_IMAGEPROC_BCM_Q16_SIZE                                              32
#define IMG_BCM_IMAGEPROC_BCM_Q16_RESET                                             0x1f

/* Fields for register IMAGEPROC_BCM_Q16 */

/* Field MUX definitions */
#define IMG_BCM_IMAGEPROC_BCM_Q16__MUX_POS                                          0
#define IMG_BCM_IMAGEPROC_BCM_Q16__MUX_WIDTH                                        5
#define IMG_BCM_IMAGEPROC_BCM_Q16__MUX_MASK                                         (0x1f << IMG_BCM_IMAGEPROC_BCM_Q16__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q16__MUX_SET(x)                                       (((x) & 0x1f ) << IMG_BCM_IMAGEPROC_BCM_Q16__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q16__MUX_CLEAR                                        (~IMG_BCM_IMAGEPROC_BCM_Q16__MUX_MASK)
#define IMG_BCM_IMAGEPROC_BCM_Q16__MUX_RESET                                        0x1F


/* Register IMAGEPROC_BCM_Q17*/
#define IMG_BCM_IMAGEPROC_BCM_Q17_OFFSET                                            0x13C
#define IMG_BCM_IMAGEPROC_BCM_Q17_SIZE                                              32
#define IMG_BCM_IMAGEPROC_BCM_Q17_RESET                                             0x1f

/* Fields for register IMAGEPROC_BCM_Q17 */

/* Field MUX definitions */
#define IMG_BCM_IMAGEPROC_BCM_Q17__MUX_POS                                          0
#define IMG_BCM_IMAGEPROC_BCM_Q17__MUX_WIDTH                                        5
#define IMG_BCM_IMAGEPROC_BCM_Q17__MUX_MASK                                         (0x1f << IMG_BCM_IMAGEPROC_BCM_Q17__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q17__MUX_SET(x)                                       (((x) & 0x1f ) << IMG_BCM_IMAGEPROC_BCM_Q17__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q17__MUX_CLEAR                                        (~IMG_BCM_IMAGEPROC_BCM_Q17__MUX_MASK)
#define IMG_BCM_IMAGEPROC_BCM_Q17__MUX_RESET                                        0x1F


/* Register IMAGEPROC_BCM_Q18*/
#define IMG_BCM_IMAGEPROC_BCM_Q18_OFFSET                                            0x140
#define IMG_BCM_IMAGEPROC_BCM_Q18_SIZE                                              32
#define IMG_BCM_IMAGEPROC_BCM_Q18_RESET                                             0x1f

/* Fields for register IMAGEPROC_BCM_Q18 */

/* Field MUX definitions */
#define IMG_BCM_IMAGEPROC_BCM_Q18__MUX_POS                                          0
#define IMG_BCM_IMAGEPROC_BCM_Q18__MUX_WIDTH                                        5
#define IMG_BCM_IMAGEPROC_BCM_Q18__MUX_MASK                                         (0x1f << IMG_BCM_IMAGEPROC_BCM_Q18__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q18__MUX_SET(x)                                       (((x) & 0x1f ) << IMG_BCM_IMAGEPROC_BCM_Q18__MUX_POS)
#define IMG_BCM_IMAGEPROC_BCM_Q18__MUX_CLEAR                                        (~IMG_BCM_IMAGEPROC_BCM_Q18__MUX_MASK)
#define IMG_BCM_IMAGEPROC_BCM_Q18__MUX_RESET                                        0x1F


/* Register IMAGEPROC_BCM_FULL_STS*/
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_OFFSET                                       0x144
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_SIZE                                         32
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_RESET                                        0x0

/* Fields for register IMAGEPROC_BCM_FULL_STS */

/* Field Q0 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q0_POS                                      0
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q0_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q0_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q0_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q0_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q0_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q0_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q0_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q0_RESET                                    0x0

/* Field Q1 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q1_POS                                      1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q1_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q1_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q1_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q1_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q1_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q1_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q1_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q1_RESET                                    0x0

/* Field Q2 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q2_POS                                      2
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q2_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q2_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q2_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q2_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q2_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q2_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q2_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q2_RESET                                    0x0

/* Field Q3 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q3_POS                                      3
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q3_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q3_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q3_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q3_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q3_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q3_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q3_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q3_RESET                                    0x0

/* Field Q4 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q4_POS                                      4
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q4_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q4_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q4_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q4_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q4_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q4_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q4_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q4_RESET                                    0x0

/* Field Q5 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q5_POS                                      5
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q5_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q5_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q5_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q5_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q5_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q5_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q5_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q5_RESET                                    0x0

/* Field Q6 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q6_POS                                      6
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q6_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q6_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q6_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q6_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q6_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q6_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q6_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q6_RESET                                    0x0

/* Field Q7 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q7_POS                                      7
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q7_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q7_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q7_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q7_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q7_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q7_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q7_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q7_RESET                                    0x0

/* Field Q8 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q8_POS                                      8
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q8_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q8_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q8_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q8_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q8_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q8_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q8_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q8_RESET                                    0x0

/* Field Q9 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q9_POS                                      9
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q9_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q9_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q9_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q9_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q9_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q9_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q9_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q9_RESET                                    0x0

/* Field Q10 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q10_POS                                     10
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q10_WIDTH                                   1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q10_MASK                                    (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q10_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q10_SET(x)                                  (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q10_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q10_CLEAR                                   (~IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q10_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q10_RESET                                   0x0

/* Field Q11 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q11_POS                                     11
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q11_WIDTH                                   1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q11_MASK                                    (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q11_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q11_SET(x)                                  (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q11_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q11_CLEAR                                   (~IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q11_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q11_RESET                                   0x0

/* Field Q12 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q12_POS                                     12
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q12_WIDTH                                   1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q12_MASK                                    (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q12_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q12_SET(x)                                  (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q12_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q12_CLEAR                                   (~IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q12_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q12_RESET                                   0x0

/* Field Q13 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q13_POS                                     13
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q13_WIDTH                                   1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q13_MASK                                    (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q13_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q13_SET(x)                                  (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q13_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q13_CLEAR                                   (~IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q13_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q13_RESET                                   0x0

/* Field Q14 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q14_POS                                     14
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q14_WIDTH                                   1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q14_MASK                                    (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q14_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q14_SET(x)                                  (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q14_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q14_CLEAR                                   (~IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q14_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q14_RESET                                   0x0

/* Field Q15 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q15_POS                                     15
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q15_WIDTH                                   1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q15_MASK                                    (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q15_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q15_SET(x)                                  (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q15_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q15_CLEAR                                   (~IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q15_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q15_RESET                                   0x0

/* Field Q16 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q16_POS                                     16
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q16_WIDTH                                   1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q16_MASK                                    (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q16_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q16_SET(x)                                  (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q16_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q16_CLEAR                                   (~IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q16_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q16_RESET                                   0x0

/* Field Q17 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q17_POS                                     17
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q17_WIDTH                                   1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q17_MASK                                    (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q17_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q17_SET(x)                                  (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q17_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q17_CLEAR                                   (~IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q17_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q17_RESET                                   0x0

/* Field Q18 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q18_POS                                     18
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q18_WIDTH                                   1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q18_MASK                                    (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q18_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q18_SET(x)                                  (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q18_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q18_CLEAR                                   (~IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q18_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q18_RESET                                   0x0

/* Field Q31 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q31_POS                                     19
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q31_WIDTH                                   1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q31_MASK                                    (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q31_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q31_SET(x)                                  (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q31_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q31_CLEAR                                   (~IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q31_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS__Q31_RESET                                   0x0


/* Register IMAGEPROC_BCM_EMP_STS*/
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS_OFFSET                                        0x148
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS_SIZE                                          32
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS_RESET                                         0x0

/* Fields for register IMAGEPROC_BCM_EMP_STS */

/* Field Q0 definitions */
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q0_POS                                       0
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q0_WIDTH                                     1
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q0_MASK                                      (0x1 << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q0_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q0_SET(x)                                    (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q0_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q0_CLEAR                                     (~IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q0_MASK)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q0_RESET                                     0x0

/* Field Q1 definitions */
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q1_POS                                       1
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q1_WIDTH                                     1
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q1_MASK                                      (0x1 << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q1_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q1_SET(x)                                    (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q1_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q1_CLEAR                                     (~IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q1_MASK)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q1_RESET                                     0x0

/* Field Q2 definitions */
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q2_POS                                       2
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q2_WIDTH                                     1
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q2_MASK                                      (0x1 << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q2_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q2_SET(x)                                    (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q2_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q2_CLEAR                                     (~IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q2_MASK)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q2_RESET                                     0x0

/* Field Q3 definitions */
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q3_POS                                       3
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q3_WIDTH                                     1
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q3_MASK                                      (0x1 << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q3_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q3_SET(x)                                    (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q3_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q3_CLEAR                                     (~IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q3_MASK)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q3_RESET                                     0x0

/* Field Q4 definitions */
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q4_POS                                       4
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q4_WIDTH                                     1
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q4_MASK                                      (0x1 << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q4_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q4_SET(x)                                    (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q4_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q4_CLEAR                                     (~IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q4_MASK)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q4_RESET                                     0x0

/* Field Q5 definitions */
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q5_POS                                       5
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q5_WIDTH                                     1
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q5_MASK                                      (0x1 << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q5_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q5_SET(x)                                    (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q5_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q5_CLEAR                                     (~IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q5_MASK)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q5_RESET                                     0x0

/* Field Q6 definitions */
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q6_POS                                       6
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q6_WIDTH                                     1
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q6_MASK                                      (0x1 << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q6_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q6_SET(x)                                    (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q6_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q6_CLEAR                                     (~IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q6_MASK)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q6_RESET                                     0x0

/* Field Q7 definitions */
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q7_POS                                       7
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q7_WIDTH                                     1
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q7_MASK                                      (0x1 << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q7_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q7_SET(x)                                    (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q7_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q7_CLEAR                                     (~IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q7_MASK)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q7_RESET                                     0x0

/* Field Q8 definitions */
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q8_POS                                       8
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q8_WIDTH                                     1
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q8_MASK                                      (0x1 << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q8_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q8_SET(x)                                    (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q8_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q8_CLEAR                                     (~IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q8_MASK)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q8_RESET                                     0x0

/* Field Q9 definitions */
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q9_POS                                       9
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q9_WIDTH                                     1
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q9_MASK                                      (0x1 << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q9_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q9_SET(x)                                    (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q9_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q9_CLEAR                                     (~IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q9_MASK)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q9_RESET                                     0x0

/* Field Q10 definitions */
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q10_POS                                      10
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q10_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q10_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q10_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q10_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q10_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q10_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q10_MASK)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q10_RESET                                    0x0

/* Field Q11 definitions */
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q11_POS                                      11
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q11_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q11_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q11_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q11_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q11_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q11_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q11_MASK)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q11_RESET                                    0x0

/* Field Q12 definitions */
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q12_POS                                      12
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q12_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q12_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q12_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q12_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q12_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q12_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q12_MASK)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q12_RESET                                    0x0

/* Field Q13 definitions */
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q13_POS                                      13
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q13_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q13_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q13_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q13_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q13_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q13_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q13_MASK)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q13_RESET                                    0x0

/* Field Q14 definitions */
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q14_POS                                      14
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q14_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q14_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q14_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q14_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q14_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q14_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q14_MASK)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q14_RESET                                    0x0

/* Field Q15 definitions */
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q15_POS                                      15
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q15_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q15_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q15_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q15_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q15_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q15_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q15_MASK)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q15_RESET                                    0x0

/* Field Q16 definitions */
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q16_POS                                      16
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q16_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q16_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q16_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q16_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q16_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q16_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q16_MASK)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q16_RESET                                    0x0

/* Field Q17 definitions */
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q17_POS                                      17
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q17_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q17_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q17_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q17_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q17_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q17_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q17_MASK)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q17_RESET                                    0x0

/* Field Q18 definitions */
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q18_POS                                      18
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q18_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q18_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q18_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q18_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q18_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q18_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q18_MASK)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q18_RESET                                    0x0

/* Field Q31 definitions */
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q31_POS                                      19
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q31_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q31_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q31_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q31_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q31_POS)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q31_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q31_MASK)
#define IMG_BCM_IMAGEPROC_BCM_EMP_STS__Q31_RESET                                    0x0


/* Register IMAGEPROC_BCM_FLUSH*/
#define IMG_BCM_IMAGEPROC_BCM_FLUSH_OFFSET                                          0x14C
#define IMG_BCM_IMAGEPROC_BCM_FLUSH_SIZE                                            32
#define IMG_BCM_IMAGEPROC_BCM_FLUSH_RESET                                           0x0

/* Fields for register IMAGEPROC_BCM_FLUSH */

/* Field Q0 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q0_POS                                         0
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q0_WIDTH                                       1
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q0_MASK                                        (0x1 << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q0_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q0_SET(x)                                      (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q0_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q0_CLEAR                                       (~IMG_BCM_IMAGEPROC_BCM_FLUSH__Q0_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q0_RESET                                       0x0

/* Field Q1 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q1_POS                                         1
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q1_WIDTH                                       1
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q1_MASK                                        (0x1 << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q1_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q1_SET(x)                                      (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q1_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q1_CLEAR                                       (~IMG_BCM_IMAGEPROC_BCM_FLUSH__Q1_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q1_RESET                                       0x0

/* Field Q2 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q2_POS                                         2
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q2_WIDTH                                       1
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q2_MASK                                        (0x1 << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q2_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q2_SET(x)                                      (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q2_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q2_CLEAR                                       (~IMG_BCM_IMAGEPROC_BCM_FLUSH__Q2_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q2_RESET                                       0x0

/* Field Q3 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q3_POS                                         3
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q3_WIDTH                                       1
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q3_MASK                                        (0x1 << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q3_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q3_SET(x)                                      (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q3_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q3_CLEAR                                       (~IMG_BCM_IMAGEPROC_BCM_FLUSH__Q3_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q3_RESET                                       0x0

/* Field Q4 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q4_POS                                         4
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q4_WIDTH                                       1
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q4_MASK                                        (0x1 << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q4_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q4_SET(x)                                      (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q4_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q4_CLEAR                                       (~IMG_BCM_IMAGEPROC_BCM_FLUSH__Q4_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q4_RESET                                       0x0

/* Field Q5 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q5_POS                                         5
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q5_WIDTH                                       1
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q5_MASK                                        (0x1 << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q5_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q5_SET(x)                                      (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q5_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q5_CLEAR                                       (~IMG_BCM_IMAGEPROC_BCM_FLUSH__Q5_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q5_RESET                                       0x0

/* Field Q6 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q6_POS                                         6
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q6_WIDTH                                       1
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q6_MASK                                        (0x1 << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q6_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q6_SET(x)                                      (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q6_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q6_CLEAR                                       (~IMG_BCM_IMAGEPROC_BCM_FLUSH__Q6_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q6_RESET                                       0x0

/* Field Q7 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q7_POS                                         7
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q7_WIDTH                                       1
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q7_MASK                                        (0x1 << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q7_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q7_SET(x)                                      (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q7_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q7_CLEAR                                       (~IMG_BCM_IMAGEPROC_BCM_FLUSH__Q7_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q7_RESET                                       0x0

/* Field Q8 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q8_POS                                         8
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q8_WIDTH                                       1
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q8_MASK                                        (0x1 << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q8_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q8_SET(x)                                      (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q8_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q8_CLEAR                                       (~IMG_BCM_IMAGEPROC_BCM_FLUSH__Q8_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q8_RESET                                       0x0

/* Field Q9 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q9_POS                                         9
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q9_WIDTH                                       1
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q9_MASK                                        (0x1 << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q9_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q9_SET(x)                                      (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q9_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q9_CLEAR                                       (~IMG_BCM_IMAGEPROC_BCM_FLUSH__Q9_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q9_RESET                                       0x0

/* Field Q10 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q10_POS                                        10
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q10_WIDTH                                      1
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q10_MASK                                       (0x1 << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q10_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q10_SET(x)                                     (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q10_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q10_CLEAR                                      (~IMG_BCM_IMAGEPROC_BCM_FLUSH__Q10_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q10_RESET                                      0x0

/* Field Q11 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q11_POS                                        11
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q11_WIDTH                                      1
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q11_MASK                                       (0x1 << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q11_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q11_SET(x)                                     (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q11_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q11_CLEAR                                      (~IMG_BCM_IMAGEPROC_BCM_FLUSH__Q11_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q11_RESET                                      0x0

/* Field Q12 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q12_POS                                        12
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q12_WIDTH                                      1
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q12_MASK                                       (0x1 << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q12_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q12_SET(x)                                     (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q12_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q12_CLEAR                                      (~IMG_BCM_IMAGEPROC_BCM_FLUSH__Q12_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q12_RESET                                      0x0

/* Field Q13 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q13_POS                                        13
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q13_WIDTH                                      1
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q13_MASK                                       (0x1 << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q13_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q13_SET(x)                                     (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q13_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q13_CLEAR                                      (~IMG_BCM_IMAGEPROC_BCM_FLUSH__Q13_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q13_RESET                                      0x0

/* Field Q14 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q14_POS                                        14
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q14_WIDTH                                      1
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q14_MASK                                       (0x1 << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q14_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q14_SET(x)                                     (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q14_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q14_CLEAR                                      (~IMG_BCM_IMAGEPROC_BCM_FLUSH__Q14_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q14_RESET                                      0x0

/* Field Q15 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q15_POS                                        15
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q15_WIDTH                                      1
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q15_MASK                                       (0x1 << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q15_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q15_SET(x)                                     (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q15_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q15_CLEAR                                      (~IMG_BCM_IMAGEPROC_BCM_FLUSH__Q15_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q15_RESET                                      0x0

/* Field Q16 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q16_POS                                        16
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q16_WIDTH                                      1
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q16_MASK                                       (0x1 << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q16_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q16_SET(x)                                     (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q16_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q16_CLEAR                                      (~IMG_BCM_IMAGEPROC_BCM_FLUSH__Q16_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q16_RESET                                      0x0

/* Field Q17 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q17_POS                                        17
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q17_WIDTH                                      1
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q17_MASK                                       (0x1 << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q17_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q17_SET(x)                                     (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q17_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q17_CLEAR                                      (~IMG_BCM_IMAGEPROC_BCM_FLUSH__Q17_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q17_RESET                                      0x0

/* Field Q18 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q18_POS                                        18
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q18_WIDTH                                      1
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q18_MASK                                       (0x1 << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q18_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q18_SET(x)                                     (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q18_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q18_CLEAR                                      (~IMG_BCM_IMAGEPROC_BCM_FLUSH__Q18_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q18_RESET                                      0x0

/* Field Q31 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q31_POS                                        19
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q31_WIDTH                                      1
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q31_MASK                                       (0x1 << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q31_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q31_SET(x)                                     (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FLUSH__Q31_POS)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q31_CLEAR                                      (~IMG_BCM_IMAGEPROC_BCM_FLUSH__Q31_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FLUSH__Q31_RESET                                      0x0


/* Register IMAGEPROC_BCM_AUTOPUSH_CNT*/
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH_CNT_OFFSET                                   0x150
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH_CNT_SIZE                                     32
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH_CNT_RESET                                    0x0

/* Fields for register IMAGEPROC_BCM_AUTOPUSH_CNT */

/* Field OCCURENCE definitions */
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH_CNT__OCCURENCE_POS                           0
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH_CNT__OCCURENCE_WIDTH                         32
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH_CNT__OCCURENCE_MASK                          (0xffffffff << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH_CNT__OCCURENCE_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH_CNT__OCCURENCE_SET(x)                        (((x) & 0xffffffff ) << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH_CNT__OCCURENCE_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH_CNT__OCCURENCE_CLEAR                         (~IMG_BCM_IMAGEPROC_BCM_AUTOPUSH_CNT__OCCURENCE_MASK)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH_CNT__OCCURENCE_RESET                         0x0


/* Register IMAGEPROC_Q0_REG*/
#define IMG_BCM_IMAGEPROC_Q0_REG_OFFSET                                             0x154
#define IMG_BCM_IMAGEPROC_Q0_REG_SIZE                                               32
#define IMG_BCM_IMAGEPROC_Q0_REG_RESET                                              0x0

/* Fields for register IMAGEPROC_Q0_REG */

/* Field AUTO_PUSH_CNT definitions */
#define IMG_BCM_IMAGEPROC_Q0_REG__AUTO_PUSH_CNT_POS                                 0
#define IMG_BCM_IMAGEPROC_Q0_REG__AUTO_PUSH_CNT_WIDTH                               8
#define IMG_BCM_IMAGEPROC_Q0_REG__AUTO_PUSH_CNT_MASK                                (0xff << IMG_BCM_IMAGEPROC_Q0_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q0_REG__AUTO_PUSH_CNT_SET(x)                              (((x) & 0xff ) << IMG_BCM_IMAGEPROC_Q0_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q0_REG__AUTO_PUSH_CNT_CLEAR                               (~IMG_BCM_IMAGEPROC_Q0_REG__AUTO_PUSH_CNT_MASK)
#define IMG_BCM_IMAGEPROC_Q0_REG__AUTO_PUSH_CNT_RESET                               0x0


/* Register IMAGEPROC_Q1_REG*/
#define IMG_BCM_IMAGEPROC_Q1_REG_OFFSET                                             0x158
#define IMG_BCM_IMAGEPROC_Q1_REG_SIZE                                               32
#define IMG_BCM_IMAGEPROC_Q1_REG_RESET                                              0x0

/* Fields for register IMAGEPROC_Q1_REG */

/* Field AUTO_PUSH_CNT definitions */
#define IMG_BCM_IMAGEPROC_Q1_REG__AUTO_PUSH_CNT_POS                                 0
#define IMG_BCM_IMAGEPROC_Q1_REG__AUTO_PUSH_CNT_WIDTH                               8
#define IMG_BCM_IMAGEPROC_Q1_REG__AUTO_PUSH_CNT_MASK                                (0xff << IMG_BCM_IMAGEPROC_Q1_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q1_REG__AUTO_PUSH_CNT_SET(x)                              (((x) & 0xff ) << IMG_BCM_IMAGEPROC_Q1_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q1_REG__AUTO_PUSH_CNT_CLEAR                               (~IMG_BCM_IMAGEPROC_Q1_REG__AUTO_PUSH_CNT_MASK)
#define IMG_BCM_IMAGEPROC_Q1_REG__AUTO_PUSH_CNT_RESET                               0x0


/* Register IMAGEPROC_Q2_REG*/
#define IMG_BCM_IMAGEPROC_Q2_REG_OFFSET                                             0x15C
#define IMG_BCM_IMAGEPROC_Q2_REG_SIZE                                               32
#define IMG_BCM_IMAGEPROC_Q2_REG_RESET                                              0x0

/* Fields for register IMAGEPROC_Q2_REG */

/* Field AUTO_PUSH_CNT definitions */
#define IMG_BCM_IMAGEPROC_Q2_REG__AUTO_PUSH_CNT_POS                                 0
#define IMG_BCM_IMAGEPROC_Q2_REG__AUTO_PUSH_CNT_WIDTH                               8
#define IMG_BCM_IMAGEPROC_Q2_REG__AUTO_PUSH_CNT_MASK                                (0xff << IMG_BCM_IMAGEPROC_Q2_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q2_REG__AUTO_PUSH_CNT_SET(x)                              (((x) & 0xff ) << IMG_BCM_IMAGEPROC_Q2_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q2_REG__AUTO_PUSH_CNT_CLEAR                               (~IMG_BCM_IMAGEPROC_Q2_REG__AUTO_PUSH_CNT_MASK)
#define IMG_BCM_IMAGEPROC_Q2_REG__AUTO_PUSH_CNT_RESET                               0x0


/* Register IMAGEPROC_Q3_REG*/
#define IMG_BCM_IMAGEPROC_Q3_REG_OFFSET                                             0x160
#define IMG_BCM_IMAGEPROC_Q3_REG_SIZE                                               32
#define IMG_BCM_IMAGEPROC_Q3_REG_RESET                                              0x0

/* Fields for register IMAGEPROC_Q3_REG */

/* Field AUTO_PUSH_CNT definitions */
#define IMG_BCM_IMAGEPROC_Q3_REG__AUTO_PUSH_CNT_POS                                 0
#define IMG_BCM_IMAGEPROC_Q3_REG__AUTO_PUSH_CNT_WIDTH                               8
#define IMG_BCM_IMAGEPROC_Q3_REG__AUTO_PUSH_CNT_MASK                                (0xff << IMG_BCM_IMAGEPROC_Q3_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q3_REG__AUTO_PUSH_CNT_SET(x)                              (((x) & 0xff ) << IMG_BCM_IMAGEPROC_Q3_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q3_REG__AUTO_PUSH_CNT_CLEAR                               (~IMG_BCM_IMAGEPROC_Q3_REG__AUTO_PUSH_CNT_MASK)
#define IMG_BCM_IMAGEPROC_Q3_REG__AUTO_PUSH_CNT_RESET                               0x0


/* Register IMAGEPROC_Q4_REG*/
#define IMG_BCM_IMAGEPROC_Q4_REG_OFFSET                                             0x164
#define IMG_BCM_IMAGEPROC_Q4_REG_SIZE                                               32
#define IMG_BCM_IMAGEPROC_Q4_REG_RESET                                              0x0

/* Fields for register IMAGEPROC_Q4_REG */

/* Field AUTO_PUSH_CNT definitions */
#define IMG_BCM_IMAGEPROC_Q4_REG__AUTO_PUSH_CNT_POS                                 0
#define IMG_BCM_IMAGEPROC_Q4_REG__AUTO_PUSH_CNT_WIDTH                               8
#define IMG_BCM_IMAGEPROC_Q4_REG__AUTO_PUSH_CNT_MASK                                (0xff << IMG_BCM_IMAGEPROC_Q4_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q4_REG__AUTO_PUSH_CNT_SET(x)                              (((x) & 0xff ) << IMG_BCM_IMAGEPROC_Q4_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q4_REG__AUTO_PUSH_CNT_CLEAR                               (~IMG_BCM_IMAGEPROC_Q4_REG__AUTO_PUSH_CNT_MASK)
#define IMG_BCM_IMAGEPROC_Q4_REG__AUTO_PUSH_CNT_RESET                               0x0


/* Register IMAGEPROC_Q5_REG*/
#define IMG_BCM_IMAGEPROC_Q5_REG_OFFSET                                             0x168
#define IMG_BCM_IMAGEPROC_Q5_REG_SIZE                                               32
#define IMG_BCM_IMAGEPROC_Q5_REG_RESET                                              0x0

/* Fields for register IMAGEPROC_Q5_REG */

/* Field AUTO_PUSH_CNT definitions */
#define IMG_BCM_IMAGEPROC_Q5_REG__AUTO_PUSH_CNT_POS                                 0
#define IMG_BCM_IMAGEPROC_Q5_REG__AUTO_PUSH_CNT_WIDTH                               8
#define IMG_BCM_IMAGEPROC_Q5_REG__AUTO_PUSH_CNT_MASK                                (0xff << IMG_BCM_IMAGEPROC_Q5_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q5_REG__AUTO_PUSH_CNT_SET(x)                              (((x) & 0xff ) << IMG_BCM_IMAGEPROC_Q5_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q5_REG__AUTO_PUSH_CNT_CLEAR                               (~IMG_BCM_IMAGEPROC_Q5_REG__AUTO_PUSH_CNT_MASK)
#define IMG_BCM_IMAGEPROC_Q5_REG__AUTO_PUSH_CNT_RESET                               0x0


/* Register IMAGEPROC_Q6_REG*/
#define IMG_BCM_IMAGEPROC_Q6_REG_OFFSET                                             0x16C
#define IMG_BCM_IMAGEPROC_Q6_REG_SIZE                                               32
#define IMG_BCM_IMAGEPROC_Q6_REG_RESET                                              0x0

/* Fields for register IMAGEPROC_Q6_REG */

/* Field AUTO_PUSH_CNT definitions */
#define IMG_BCM_IMAGEPROC_Q6_REG__AUTO_PUSH_CNT_POS                                 0
#define IMG_BCM_IMAGEPROC_Q6_REG__AUTO_PUSH_CNT_WIDTH                               8
#define IMG_BCM_IMAGEPROC_Q6_REG__AUTO_PUSH_CNT_MASK                                (0xff << IMG_BCM_IMAGEPROC_Q6_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q6_REG__AUTO_PUSH_CNT_SET(x)                              (((x) & 0xff ) << IMG_BCM_IMAGEPROC_Q6_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q6_REG__AUTO_PUSH_CNT_CLEAR                               (~IMG_BCM_IMAGEPROC_Q6_REG__AUTO_PUSH_CNT_MASK)
#define IMG_BCM_IMAGEPROC_Q6_REG__AUTO_PUSH_CNT_RESET                               0x0


/* Register IMAGEPROC_Q7_REG*/
#define IMG_BCM_IMAGEPROC_Q7_REG_OFFSET                                             0x170
#define IMG_BCM_IMAGEPROC_Q7_REG_SIZE                                               32
#define IMG_BCM_IMAGEPROC_Q7_REG_RESET                                              0x0

/* Fields for register IMAGEPROC_Q7_REG */

/* Field AUTO_PUSH_CNT definitions */
#define IMG_BCM_IMAGEPROC_Q7_REG__AUTO_PUSH_CNT_POS                                 0
#define IMG_BCM_IMAGEPROC_Q7_REG__AUTO_PUSH_CNT_WIDTH                               8
#define IMG_BCM_IMAGEPROC_Q7_REG__AUTO_PUSH_CNT_MASK                                (0xff << IMG_BCM_IMAGEPROC_Q7_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q7_REG__AUTO_PUSH_CNT_SET(x)                              (((x) & 0xff ) << IMG_BCM_IMAGEPROC_Q7_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q7_REG__AUTO_PUSH_CNT_CLEAR                               (~IMG_BCM_IMAGEPROC_Q7_REG__AUTO_PUSH_CNT_MASK)
#define IMG_BCM_IMAGEPROC_Q7_REG__AUTO_PUSH_CNT_RESET                               0x0


/* Register IMAGEPROC_Q8_REG*/
#define IMG_BCM_IMAGEPROC_Q8_REG_OFFSET                                             0x174
#define IMG_BCM_IMAGEPROC_Q8_REG_SIZE                                               32
#define IMG_BCM_IMAGEPROC_Q8_REG_RESET                                              0x0

/* Fields for register IMAGEPROC_Q8_REG */

/* Field AUTO_PUSH_CNT definitions */
#define IMG_BCM_IMAGEPROC_Q8_REG__AUTO_PUSH_CNT_POS                                 0
#define IMG_BCM_IMAGEPROC_Q8_REG__AUTO_PUSH_CNT_WIDTH                               8
#define IMG_BCM_IMAGEPROC_Q8_REG__AUTO_PUSH_CNT_MASK                                (0xff << IMG_BCM_IMAGEPROC_Q8_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q8_REG__AUTO_PUSH_CNT_SET(x)                              (((x) & 0xff ) << IMG_BCM_IMAGEPROC_Q8_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q8_REG__AUTO_PUSH_CNT_CLEAR                               (~IMG_BCM_IMAGEPROC_Q8_REG__AUTO_PUSH_CNT_MASK)
#define IMG_BCM_IMAGEPROC_Q8_REG__AUTO_PUSH_CNT_RESET                               0x0


/* Register IMAGEPROC_Q9_REG*/
#define IMG_BCM_IMAGEPROC_Q9_REG_OFFSET                                             0x178
#define IMG_BCM_IMAGEPROC_Q9_REG_SIZE                                               32
#define IMG_BCM_IMAGEPROC_Q9_REG_RESET                                              0x0

/* Fields for register IMAGEPROC_Q9_REG */

/* Field AUTO_PUSH_CNT definitions */
#define IMG_BCM_IMAGEPROC_Q9_REG__AUTO_PUSH_CNT_POS                                 0
#define IMG_BCM_IMAGEPROC_Q9_REG__AUTO_PUSH_CNT_WIDTH                               8
#define IMG_BCM_IMAGEPROC_Q9_REG__AUTO_PUSH_CNT_MASK                                (0xff << IMG_BCM_IMAGEPROC_Q9_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q9_REG__AUTO_PUSH_CNT_SET(x)                              (((x) & 0xff ) << IMG_BCM_IMAGEPROC_Q9_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q9_REG__AUTO_PUSH_CNT_CLEAR                               (~IMG_BCM_IMAGEPROC_Q9_REG__AUTO_PUSH_CNT_MASK)
#define IMG_BCM_IMAGEPROC_Q9_REG__AUTO_PUSH_CNT_RESET                               0x0


/* Register IMAGEPROC_Q10_REG*/
#define IMG_BCM_IMAGEPROC_Q10_REG_OFFSET                                            0x17C
#define IMG_BCM_IMAGEPROC_Q10_REG_SIZE                                              32
#define IMG_BCM_IMAGEPROC_Q10_REG_RESET                                             0x0

/* Fields for register IMAGEPROC_Q10_REG */

/* Field AUTO_PUSH_CNT definitions */
#define IMG_BCM_IMAGEPROC_Q10_REG__AUTO_PUSH_CNT_POS                                0
#define IMG_BCM_IMAGEPROC_Q10_REG__AUTO_PUSH_CNT_WIDTH                              8
#define IMG_BCM_IMAGEPROC_Q10_REG__AUTO_PUSH_CNT_MASK                               (0xff << IMG_BCM_IMAGEPROC_Q10_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q10_REG__AUTO_PUSH_CNT_SET(x)                             (((x) & 0xff ) << IMG_BCM_IMAGEPROC_Q10_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q10_REG__AUTO_PUSH_CNT_CLEAR                              (~IMG_BCM_IMAGEPROC_Q10_REG__AUTO_PUSH_CNT_MASK)
#define IMG_BCM_IMAGEPROC_Q10_REG__AUTO_PUSH_CNT_RESET                              0x0


/* Register IMAGEPROC_Q11_REG*/
#define IMG_BCM_IMAGEPROC_Q11_REG_OFFSET                                            0x180
#define IMG_BCM_IMAGEPROC_Q11_REG_SIZE                                              32
#define IMG_BCM_IMAGEPROC_Q11_REG_RESET                                             0x0

/* Fields for register IMAGEPROC_Q11_REG */

/* Field AUTO_PUSH_CNT definitions */
#define IMG_BCM_IMAGEPROC_Q11_REG__AUTO_PUSH_CNT_POS                                0
#define IMG_BCM_IMAGEPROC_Q11_REG__AUTO_PUSH_CNT_WIDTH                              8
#define IMG_BCM_IMAGEPROC_Q11_REG__AUTO_PUSH_CNT_MASK                               (0xff << IMG_BCM_IMAGEPROC_Q11_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q11_REG__AUTO_PUSH_CNT_SET(x)                             (((x) & 0xff ) << IMG_BCM_IMAGEPROC_Q11_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q11_REG__AUTO_PUSH_CNT_CLEAR                              (~IMG_BCM_IMAGEPROC_Q11_REG__AUTO_PUSH_CNT_MASK)
#define IMG_BCM_IMAGEPROC_Q11_REG__AUTO_PUSH_CNT_RESET                              0x0


/* Register IMAGEPROC_Q14_REG*/
#define IMG_BCM_IMAGEPROC_Q14_REG_OFFSET                                            0x184
#define IMG_BCM_IMAGEPROC_Q14_REG_SIZE                                              32
#define IMG_BCM_IMAGEPROC_Q14_REG_RESET                                             0x0

/* Fields for register IMAGEPROC_Q14_REG */

/* Field AUTO_PUSH_CNT definitions */
#define IMG_BCM_IMAGEPROC_Q14_REG__AUTO_PUSH_CNT_POS                                0
#define IMG_BCM_IMAGEPROC_Q14_REG__AUTO_PUSH_CNT_WIDTH                              8
#define IMG_BCM_IMAGEPROC_Q14_REG__AUTO_PUSH_CNT_MASK                               (0xff << IMG_BCM_IMAGEPROC_Q14_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q14_REG__AUTO_PUSH_CNT_SET(x)                             (((x) & 0xff ) << IMG_BCM_IMAGEPROC_Q14_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q14_REG__AUTO_PUSH_CNT_CLEAR                              (~IMG_BCM_IMAGEPROC_Q14_REG__AUTO_PUSH_CNT_MASK)
#define IMG_BCM_IMAGEPROC_Q14_REG__AUTO_PUSH_CNT_RESET                              0x0


/* Register IMAGEPROC_Q15_REG*/
#define IMG_BCM_IMAGEPROC_Q15_REG_OFFSET                                            0x188
#define IMG_BCM_IMAGEPROC_Q15_REG_SIZE                                              32
#define IMG_BCM_IMAGEPROC_Q15_REG_RESET                                             0x0

/* Fields for register IMAGEPROC_Q15_REG */

/* Field AUTO_PUSH_CNT definitions */
#define IMG_BCM_IMAGEPROC_Q15_REG__AUTO_PUSH_CNT_POS                                0
#define IMG_BCM_IMAGEPROC_Q15_REG__AUTO_PUSH_CNT_WIDTH                              8
#define IMG_BCM_IMAGEPROC_Q15_REG__AUTO_PUSH_CNT_MASK                               (0xff << IMG_BCM_IMAGEPROC_Q15_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q15_REG__AUTO_PUSH_CNT_SET(x)                             (((x) & 0xff ) << IMG_BCM_IMAGEPROC_Q15_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q15_REG__AUTO_PUSH_CNT_CLEAR                              (~IMG_BCM_IMAGEPROC_Q15_REG__AUTO_PUSH_CNT_MASK)
#define IMG_BCM_IMAGEPROC_Q15_REG__AUTO_PUSH_CNT_RESET                              0x0


/* Register IMAGEPROC_Q16_REG*/
#define IMG_BCM_IMAGEPROC_Q16_REG_OFFSET                                            0x18C
#define IMG_BCM_IMAGEPROC_Q16_REG_SIZE                                              32
#define IMG_BCM_IMAGEPROC_Q16_REG_RESET                                             0x0

/* Fields for register IMAGEPROC_Q16_REG */

/* Field AUTO_PUSH_CNT definitions */
#define IMG_BCM_IMAGEPROC_Q16_REG__AUTO_PUSH_CNT_POS                                0
#define IMG_BCM_IMAGEPROC_Q16_REG__AUTO_PUSH_CNT_WIDTH                              8
#define IMG_BCM_IMAGEPROC_Q16_REG__AUTO_PUSH_CNT_MASK                               (0xff << IMG_BCM_IMAGEPROC_Q16_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q16_REG__AUTO_PUSH_CNT_SET(x)                             (((x) & 0xff ) << IMG_BCM_IMAGEPROC_Q16_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q16_REG__AUTO_PUSH_CNT_CLEAR                              (~IMG_BCM_IMAGEPROC_Q16_REG__AUTO_PUSH_CNT_MASK)
#define IMG_BCM_IMAGEPROC_Q16_REG__AUTO_PUSH_CNT_RESET                              0x0


/* Register IMAGEPROC_Q17_REG*/
#define IMG_BCM_IMAGEPROC_Q17_REG_OFFSET                                            0x190
#define IMG_BCM_IMAGEPROC_Q17_REG_SIZE                                              32
#define IMG_BCM_IMAGEPROC_Q17_REG_RESET                                             0x0

/* Fields for register IMAGEPROC_Q17_REG */

/* Field AUTO_PUSH_CNT definitions */
#define IMG_BCM_IMAGEPROC_Q17_REG__AUTO_PUSH_CNT_POS                                0
#define IMG_BCM_IMAGEPROC_Q17_REG__AUTO_PUSH_CNT_WIDTH                              8
#define IMG_BCM_IMAGEPROC_Q17_REG__AUTO_PUSH_CNT_MASK                               (0xff << IMG_BCM_IMAGEPROC_Q17_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q17_REG__AUTO_PUSH_CNT_SET(x)                             (((x) & 0xff ) << IMG_BCM_IMAGEPROC_Q17_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q17_REG__AUTO_PUSH_CNT_CLEAR                              (~IMG_BCM_IMAGEPROC_Q17_REG__AUTO_PUSH_CNT_MASK)
#define IMG_BCM_IMAGEPROC_Q17_REG__AUTO_PUSH_CNT_RESET                              0x0


/* Register IMAGEPROC_Q18_REG*/
#define IMG_BCM_IMAGEPROC_Q18_REG_OFFSET                                            0x194
#define IMG_BCM_IMAGEPROC_Q18_REG_SIZE                                              32
#define IMG_BCM_IMAGEPROC_Q18_REG_RESET                                             0x0

/* Fields for register IMAGEPROC_Q18_REG */

/* Field AUTO_PUSH_CNT definitions */
#define IMG_BCM_IMAGEPROC_Q18_REG__AUTO_PUSH_CNT_POS                                0
#define IMG_BCM_IMAGEPROC_Q18_REG__AUTO_PUSH_CNT_WIDTH                              8
#define IMG_BCM_IMAGEPROC_Q18_REG__AUTO_PUSH_CNT_MASK                               (0xff << IMG_BCM_IMAGEPROC_Q18_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q18_REG__AUTO_PUSH_CNT_SET(x)                             (((x) & 0xff ) << IMG_BCM_IMAGEPROC_Q18_REG__AUTO_PUSH_CNT_POS)
#define IMG_BCM_IMAGEPROC_Q18_REG__AUTO_PUSH_CNT_CLEAR                              (~IMG_BCM_IMAGEPROC_Q18_REG__AUTO_PUSH_CNT_MASK)
#define IMG_BCM_IMAGEPROC_Q18_REG__AUTO_PUSH_CNT_RESET                              0x0


/* Register IMAGEPROC_BCM_AUTOPUSH*/
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH_OFFSET                                       0x198
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH_SIZE                                         32
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH_RESET                                        0x0

/* Fields for register IMAGEPROC_BCM_AUTOPUSH */

/* Field Q0 definitions */
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q0_POS                                      0
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q0_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q0_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q0_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q0_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q0_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q0_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q0_MASK)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q0_RESET                                    0x0

/* Field Q1 definitions */
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q1_POS                                      1
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q1_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q1_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q1_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q1_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q1_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q1_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q1_MASK)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q1_RESET                                    0x0

/* Field Q2 definitions */
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q2_POS                                      2
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q2_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q2_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q2_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q2_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q2_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q2_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q2_MASK)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q2_RESET                                    0x0

/* Field Q3 definitions */
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q3_POS                                      3
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q3_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q3_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q3_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q3_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q3_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q3_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q3_MASK)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q3_RESET                                    0x0

/* Field Q4 definitions */
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q4_POS                                      4
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q4_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q4_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q4_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q4_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q4_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q4_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q4_MASK)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q4_RESET                                    0x0

/* Field Q5 definitions */
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q5_POS                                      5
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q5_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q5_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q5_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q5_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q5_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q5_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q5_MASK)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q5_RESET                                    0x0

/* Field Q6 definitions */
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q6_POS                                      6
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q6_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q6_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q6_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q6_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q6_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q6_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q6_MASK)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q6_RESET                                    0x0

/* Field Q7 definitions */
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q7_POS                                      7
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q7_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q7_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q7_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q7_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q7_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q7_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q7_MASK)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q7_RESET                                    0x0

/* Field Q8 definitions */
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q8_POS                                      8
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q8_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q8_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q8_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q8_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q8_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q8_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q8_MASK)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q8_RESET                                    0x0

/* Field Q9 definitions */
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q9_POS                                      9
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q9_WIDTH                                    1
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q9_MASK                                     (0x1 << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q9_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q9_SET(x)                                   (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q9_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q9_CLEAR                                    (~IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q9_MASK)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q9_RESET                                    0x0

/* Field Q10 definitions */
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q10_POS                                     10
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q10_WIDTH                                   1
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q10_MASK                                    (0x1 << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q10_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q10_SET(x)                                  (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q10_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q10_CLEAR                                   (~IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q10_MASK)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q10_RESET                                   0x0

/* Field Q11 definitions */
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q11_POS                                     11
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q11_WIDTH                                   1
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q11_MASK                                    (0x1 << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q11_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q11_SET(x)                                  (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q11_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q11_CLEAR                                   (~IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q11_MASK)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q11_RESET                                   0x0

/* Field Q12 definitions */
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q12_POS                                     12
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q12_WIDTH                                   1
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q12_MASK                                    (0x1 << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q12_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q12_SET(x)                                  (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q12_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q12_CLEAR                                   (~IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q12_MASK)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q12_RESET                                   0x0

/* Field Q13 definitions */
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q13_POS                                     13
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q13_WIDTH                                   1
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q13_MASK                                    (0x1 << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q13_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q13_SET(x)                                  (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q13_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q13_CLEAR                                   (~IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q13_MASK)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q13_RESET                                   0x0

/* Field Q14 definitions */
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q14_POS                                     14
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q14_WIDTH                                   1
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q14_MASK                                    (0x1 << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q14_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q14_SET(x)                                  (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q14_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q14_CLEAR                                   (~IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q14_MASK)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q14_RESET                                   0x0

/* Field Q15 definitions */
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q15_POS                                     15
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q15_WIDTH                                   1
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q15_MASK                                    (0x1 << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q15_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q15_SET(x)                                  (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q15_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q15_CLEAR                                   (~IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q15_MASK)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q15_RESET                                   0x0

/* Field Q16 definitions */
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q16_POS                                     16
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q16_WIDTH                                   1
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q16_MASK                                    (0x1 << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q16_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q16_SET(x)                                  (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q16_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q16_CLEAR                                   (~IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q16_MASK)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q16_RESET                                   0x0

/* Field Q17 definitions */
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q17_POS                                     17
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q17_WIDTH                                   1
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q17_MASK                                    (0x1 << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q17_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q17_SET(x)                                  (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q17_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q17_CLEAR                                   (~IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q17_MASK)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q17_RESET                                   0x0

/* Field Q18 definitions */
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q18_POS                                     18
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q18_WIDTH                                   1
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q18_MASK                                    (0x1 << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q18_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q18_SET(x)                                  (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q18_POS)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q18_CLEAR                                   (~IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q18_MASK)
#define IMG_BCM_IMAGEPROC_BCM_AUTOPUSH__Q18_RESET                                   0x0


/* Register IMAGEPROC_BCM_FULL_STS_STICKY*/
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY_OFFSET                                0x19C
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY_SIZE                                  32
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY_RESET                                 0x0

/* Fields for register IMAGEPROC_BCM_FULL_STS_STICKY */

/* Field Q0 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q0_POS                               0
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q0_WIDTH                             1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q0_MASK                              (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q0_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q0_SET(x)                            (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q0_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q0_CLEAR                             (~IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q0_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q0_RESET                             0x0

/* Field Q1 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q1_POS                               1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q1_WIDTH                             1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q1_MASK                              (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q1_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q1_SET(x)                            (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q1_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q1_CLEAR                             (~IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q1_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q1_RESET                             0x0

/* Field Q2 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q2_POS                               2
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q2_WIDTH                             1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q2_MASK                              (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q2_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q2_SET(x)                            (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q2_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q2_CLEAR                             (~IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q2_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q2_RESET                             0x0

/* Field Q3 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q3_POS                               3
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q3_WIDTH                             1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q3_MASK                              (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q3_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q3_SET(x)                            (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q3_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q3_CLEAR                             (~IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q3_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q3_RESET                             0x0

/* Field Q4 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q4_POS                               4
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q4_WIDTH                             1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q4_MASK                              (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q4_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q4_SET(x)                            (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q4_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q4_CLEAR                             (~IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q4_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q4_RESET                             0x0

/* Field Q5 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q5_POS                               5
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q5_WIDTH                             1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q5_MASK                              (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q5_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q5_SET(x)                            (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q5_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q5_CLEAR                             (~IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q5_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q5_RESET                             0x0

/* Field Q6 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q6_POS                               6
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q6_WIDTH                             1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q6_MASK                              (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q6_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q6_SET(x)                            (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q6_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q6_CLEAR                             (~IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q6_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q6_RESET                             0x0

/* Field Q7 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q7_POS                               7
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q7_WIDTH                             1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q7_MASK                              (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q7_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q7_SET(x)                            (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q7_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q7_CLEAR                             (~IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q7_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q7_RESET                             0x0

/* Field Q8 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q8_POS                               8
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q8_WIDTH                             1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q8_MASK                              (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q8_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q8_SET(x)                            (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q8_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q8_CLEAR                             (~IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q8_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q8_RESET                             0x0

/* Field Q9 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q9_POS                               9
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q9_WIDTH                             1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q9_MASK                              (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q9_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q9_SET(x)                            (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q9_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q9_CLEAR                             (~IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q9_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q9_RESET                             0x0

/* Field Q10 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q10_POS                              10
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q10_WIDTH                            1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q10_MASK                             (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q10_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q10_SET(x)                           (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q10_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q10_CLEAR                            (~IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q10_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q10_RESET                            0x0

/* Field Q11 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q11_POS                              11
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q11_WIDTH                            1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q11_MASK                             (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q11_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q11_SET(x)                           (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q11_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q11_CLEAR                            (~IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q11_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q11_RESET                            0x0

/* Field Q12 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q12_POS                              12
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q12_WIDTH                            1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q12_MASK                             (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q12_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q12_SET(x)                           (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q12_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q12_CLEAR                            (~IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q12_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q12_RESET                            0x0

/* Field Q13 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q13_POS                              13
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q13_WIDTH                            1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q13_MASK                             (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q13_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q13_SET(x)                           (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q13_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q13_CLEAR                            (~IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q13_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q13_RESET                            0x0

/* Field Q14 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q14_POS                              14
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q14_WIDTH                            1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q14_MASK                             (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q14_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q14_SET(x)                           (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q14_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q14_CLEAR                            (~IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q14_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q14_RESET                            0x0

/* Field Q15 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q15_POS                              15
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q15_WIDTH                            1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q15_MASK                             (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q15_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q15_SET(x)                           (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q15_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q15_CLEAR                            (~IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q15_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q15_RESET                            0x0

/* Field Q16 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q16_POS                              16
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q16_WIDTH                            1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q16_MASK                             (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q16_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q16_SET(x)                           (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q16_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q16_CLEAR                            (~IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q16_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q16_RESET                            0x0

/* Field Q17 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q17_POS                              17
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q17_WIDTH                            1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q17_MASK                             (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q17_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q17_SET(x)                           (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q17_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q17_CLEAR                            (~IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q17_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q17_RESET                            0x0

/* Field Q18 definitions */
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q18_POS                              18
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q18_WIDTH                            1
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q18_MASK                             (0x1 << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q18_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q18_SET(x)                           (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q18_POS)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q18_CLEAR                            (~IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q18_MASK)
#define IMG_BCM_IMAGEPROC_BCM_FULL_STS_STICKY__Q18_RESET                            0x0


/* Register IMAGEPROC_BCM_ERROR*/
#define IMG_BCM_IMAGEPROC_BCM_ERROR_OFFSET                                          0x1A0
#define IMG_BCM_IMAGEPROC_BCM_ERROR_SIZE                                            32
#define IMG_BCM_IMAGEPROC_BCM_ERROR_RESET                                           0x0

/* Fields for register IMAGEPROC_BCM_ERROR */

/* Field ERR definitions */
#define IMG_BCM_IMAGEPROC_BCM_ERROR__ERR_POS                                        0
#define IMG_BCM_IMAGEPROC_BCM_ERROR__ERR_WIDTH                                      1
#define IMG_BCM_IMAGEPROC_BCM_ERROR__ERR_MASK                                       (0x1 << IMG_BCM_IMAGEPROC_BCM_ERROR__ERR_POS)
#define IMG_BCM_IMAGEPROC_BCM_ERROR__ERR_SET(x)                                     (((x) & 0x1 ) << IMG_BCM_IMAGEPROC_BCM_ERROR__ERR_POS)
#define IMG_BCM_IMAGEPROC_BCM_ERROR__ERR_CLEAR                                      (~IMG_BCM_IMAGEPROC_BCM_ERROR__ERR_MASK)
#define IMG_BCM_IMAGEPROC_BCM_ERROR__ERR_RESET                                      0x0


/* Register IMAGEPROC_BCM_LOG_ADDR*/
#define IMG_BCM_IMAGEPROC_BCM_LOG_ADDR_OFFSET                                       0x1A4
#define IMG_BCM_IMAGEPROC_BCM_LOG_ADDR_SIZE                                         32
#define IMG_BCM_IMAGEPROC_BCM_LOG_ADDR_RESET                                        0x0

/* Fields for register IMAGEPROC_BCM_LOG_ADDR */

/* Field ADDR definitions */
#define IMG_BCM_IMAGEPROC_BCM_LOG_ADDR__ADDR_POS                                    0
#define IMG_BCM_IMAGEPROC_BCM_LOG_ADDR__ADDR_WIDTH                                  32
#define IMG_BCM_IMAGEPROC_BCM_LOG_ADDR__ADDR_MASK                                   (0xffffffff << IMG_BCM_IMAGEPROC_BCM_LOG_ADDR__ADDR_POS)
#define IMG_BCM_IMAGEPROC_BCM_LOG_ADDR__ADDR_SET(x)                                 (((x) & 0xffffffff ) << IMG_BCM_IMAGEPROC_BCM_LOG_ADDR__ADDR_POS)
#define IMG_BCM_IMAGEPROC_BCM_LOG_ADDR__ADDR_CLEAR                                  (~IMG_BCM_IMAGEPROC_BCM_LOG_ADDR__ADDR_MASK)
#define IMG_BCM_IMAGEPROC_BCM_LOG_ADDR__ADDR_RESET                                  0x0


/* Register IMAGEPROC_BCM_ERROR_DATA*/
#define IMG_BCM_IMAGEPROC_BCM_ERROR_DATA_OFFSET                                     0x1A8
#define IMG_BCM_IMAGEPROC_BCM_ERROR_DATA_SIZE                                       32
#define IMG_BCM_IMAGEPROC_BCM_ERROR_DATA_RESET                                      0x0

/* Fields for register IMAGEPROC_BCM_ERROR_DATA */

/* Field DATA definitions */
#define IMG_BCM_IMAGEPROC_BCM_ERROR_DATA__DATA_POS                                  0
#define IMG_BCM_IMAGEPROC_BCM_ERROR_DATA__DATA_WIDTH                                32
#define IMG_BCM_IMAGEPROC_BCM_ERROR_DATA__DATA_MASK                                 (0xffffffff << IMG_BCM_IMAGEPROC_BCM_ERROR_DATA__DATA_POS)
#define IMG_BCM_IMAGEPROC_BCM_ERROR_DATA__DATA_SET(x)                               (((x) & 0xffffffff ) << IMG_BCM_IMAGEPROC_BCM_ERROR_DATA__DATA_POS)
#define IMG_BCM_IMAGEPROC_BCM_ERROR_DATA__DATA_CLEAR                                (~IMG_BCM_IMAGEPROC_BCM_ERROR_DATA__DATA_MASK)
#define IMG_BCM_IMAGEPROC_BCM_ERROR_DATA__DATA_RESET                                0x0


#ifdef __cplusplus
}
#endif

#endif // _IMG_BCM_REGISTERS_H_
