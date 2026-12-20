/*----------------------------------------------------------------------------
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
 *---------------------------------------------------------------------------*/

/**
 * @file	ddr_params.h
 *
 * @brief	DDR Parameters
 *
 * @details	This header provides the DDR parameters for DDR memory initialization
 *		and management using the DHL library.
 */

#ifndef _DDR_PARAMS_H_
#define _DDR_PARAMS_H_

#ifdef __cplusplus
extern "C" {
#endif

#if CONFIG_DDR_TYPE == 0
#include "ddr3/init_ddr3_2x8_pek_1866.bin.h"
#elif CONFIG_DDR_TYPE == 1
/* Include all DDR4 tables so runtime strap selection can choose the right one. */
#include "ddr4/init_ddr4_2x8_pek_3200.bin.h"
#include "ddr4/init_ddr4_2x8_pek_1600.bin.h"
#include "ddr4/init_ddr4_1x16_c81_3200.bin.h"
#include "ddr4/init_ddr4_1x16_c82_3200.bin.h"
#include "ddr4/init_ddr4_1x8_b0_pek_3200.bin.h"
#include "ddr4/init_ddr4_1x16_pek_3200.bin.h"
#include "ddr4/init_ddr4_2x8_c83_3200.bin.h"
#elif CONFIG_DDR_TYPE == 2
#include "lpddr4/init_lpddr4_pek_3200.bin.h"
#else
#error "Unsupported DDR type"
#endif /* CONFIG_DDR_TYPE */

#ifdef __cplusplus
}
#endif

#endif /* _DDR_PARAMS_H_ */
