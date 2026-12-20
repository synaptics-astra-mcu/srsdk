/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Copyright 2024 Synaptics Incorporated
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






