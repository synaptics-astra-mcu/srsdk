/*----------------------------------------------------------------------------
 * (C) Copyright 2025 Synaptics Incorporated. All rights reserved.
 *
 * This program is the proprietary software of Synaptics and/or its licensors,
 * and only be used, duplicated, modified or distributed under the authorized
 * license from Synaptics.
 * ANY USE OF THE SOFTWARE OTHER THAN AS AUTHORIZED UNDER THIS LICENSE OR
 * COPYRIGHT LAW IS PROHIBITED.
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
