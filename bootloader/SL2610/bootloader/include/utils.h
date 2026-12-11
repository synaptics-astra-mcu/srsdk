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

/**
 * @file	utils.h
 *
 * @brief	This file contains definitions, variable and function declarations
 * 		 	of the utilities
 *
 * @details
 */

#ifndef _UTILS_H_
#define _UTILS_H_

#ifdef __cplusplus
extern "C" {
#endif

/*----------------------------------------------------------------------------
Include files
*---------------------------------------------------------------------------*/
#include <stdint.h>
#include <string.h>

/*----------------------------------------------------------------------------
 Type Definitions
 *---------------------------------------------------------------------------*/
// Return codes
#define APBL_RC_OK 		(0)
#define APBL_RC_FAIL 	(1)

/* LENGTHOF macro. Use in order to get number of items in array. */
#define LENGTHOF(x) 	(sizeof(x) / sizeof((x)[0]))

#define ARRAY_NUM(a)            ((int)(sizeof(a)/sizeof(a[0])))
#define ARRAY_SIZE(a)           ((int)(sizeof(a)/sizeof(a[0])))


#define ROUND_UP_A_DIV_B(a, b) (((a - 1) / b) + 1)

#ifndef UNUSED
#define UNUSED(x)           (void)(x)
#endif
#define InvalidParam(a)        (((unsigned int)(a) == (unsigned int)-1) ? 1:0)

#if defined(AARCH64)
#define GET_VALUE(a)                (*(volatile unsigned int*)((unsigned long)(a)))
#define SET_VALUE(a, v)             ((*(volatile unsigned int*)((unsigned long)(a))) = (v))
#define SET_VALUE_MASK(a, v, m)     SET_VALUE(a, (GET_VALUE(a)&(~(m))) | ((v)&(m)))
#else

#define GET_VALUE(a)                (*(volatile unsigned int*)((a)))
#define SET_VALUE(a, v)             ((*(volatile unsigned int*)((a))) = (v))
#define SET_VALUE_MASK(a, v, m)     SET_VALUE(a, (GET_VALUE(a)&(~(m))) | ((v)&(m)))
#endif

/*----------------------------------------------------------------------------
 Function Prototypes
 *---------------------------------------------------------------------------*/
void p_utils_dbg_msg(const char *msg, ...);
void p_utils_wait_nop(uint32_t num_nop);
void p_utils_enable_gpio(uint32_t gpio_num, uint8_t direction);
void p_utils_toggle_gpio(uint32_t gpio_num);
void p_utils_set_gpio(uint32_t gpio_num);
void p_utils_clr_gpio(uint32_t gpio_num);
void p_utils_init_sys_counter(void);
uint32_t p_utils_get_sys_count(void);
void p_utils_dbg_if_init(void);

//#define print p_utils_dbg_msg
#define print do { } while (0);

#ifdef __cplusplus
}
#endif

#endif /* _UTILS_H_ */
