/*
 * (C) Copyright 2024 Synaptics Incorporated. All rights reserved.
 *
 * This program is the proprietary software of Synaptics and/or its licensors,
 * and may only be used, duplicated, modified or distributed under the authorized
 * license from Synaptics.
 * ANY USE OF THE SOFTWARE OTHER THAN AS AUTHORIZED UNDER THIS LICENSE OR
 * COPYRIGHT LAW IS PROHIBITED.
 */

/**
 * @file    pwr_mng_common.c
 *
 * @brief   This file contains the implementation of the Power Manager Common part
 * 			between M55 / M4
 *
 * @details
 */




//****************************** Include files *********************************

#include <stdint.h>
#include "dev_common.h"
#include "hal_common.h"
#include "hardware_reg.h"
#include "logger.h"
#include "pwr_mng_common.h"
//***************************** Macro definitions ******************************

/**
 *	Set divider group 0 / 1
 *	group0 for PLL  //   grolup1  XTAL (24MHz)
 */
void pwr_mng_cmn_set_div_group(en_divider_set_group group)
{
    hw_reg_write(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_UPDATE_OFFSET, (uint32_t)group);
}

/**
 * 	Get divider group
 */
en_divider_set_group pwr_mng_cmn_get_div_group(void)
{
    return (en_divider_set_group)hw_reg_read(LPS_G1_REGS_BASE_ADDRESS + LPS_GEAR1_UPDATE_OFFSET);
}






