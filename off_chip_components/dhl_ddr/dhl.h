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

/******************************************************************************
*                 2025 Synaptics Incorporated. All Rights Reserved            *
* THIS CODE CONTAINS CONFIDENTIAL INFORMATION OF Synaptics.                   *
* NO RIGHTS ARE GRANTED HEREIN UNDER ANY PATENT, MASK WORK RIGHT OR COPYRIGHT *
* OF Synaptics OR ANY THIRD PARTY. Synaptics RESERVES THE RIGHT AT ITS SOLE   *
* DISCRETION TO REQUEST THAT THIS CODE BE IMMEDIATELY RETURNED TO Synaptics.  *
* THIS CODE IS PROVIDED "AS IS". Synaptics MAKES NO WARRANTIES, EXPRESSED,    *
* IMPLIED OR OTHERWISE, REGARDING ITS ACCURACY, COMPLETENESS OR PERFORMANCE.  *
*                                                                             *
*                   WARNING FOR USING THIS DIAG CODE                          *
*   1. Please take your own responsibility if you refer DIAG source code for  *
*      any type software development.                                         *
*   2. DIAG code is mainly for internal validation purpose, and not intend to *
*      be used in production SW.                                              *
*   3. DIAG code is subject to change without notice.                         *
*******************************************************************************/
#ifndef _DHL_H_
#define _DHL_H_

#ifdef __cplusplus
extern "C" {
#endif

#define DHL_LIB_VERSION "0p42"          // DHL libary version string
#define DHL_VERSION     0x26100042      // DHL libary version
#define DHL_HWTAB_VER   0x0042          // DHL HW table version


// version, format: 0x26100001
unsigned int dhl_get_version();

// feature bits,
// [0]: DDR3
// [1]: DDR4
// [2]: LPDDR4
// ...
// ...
// [31]: DEBUG_EN
#define DHL_FEATRUE_DDR3            (1<<0)
#define DHL_FEATRUE_DDR4            (1<<1)
#define DHL_FEATRUE_LPDDR4          (1<<2)

#define DHL_FEATRUE_DEBUG_EN        (1<<31)

unsigned int dhl_get_feature();

int dhl_ddr_set_reg_bases(unsigned int mc_reg_base, 
                          unsigned int mcwrap_reg_base, 
                          unsigned int dfi_reg_base, 
                          unsigned int soc_gbl_reg_base,
                          unsigned int mtest_reg_base);

#define DIAG_DHL_DDR_TYPE_DDR3      0
#define DIAG_DHL_DDR_TYPE_DDR4      1
#define DIAG_DHL_DDR_TYPE_LPDDR4    2


/*
    is_warm_boot:
        0: cold boot, init ddr with training
        1: warm boot, DDR is in SR. init ddr with saved setting
        2: cold boot, init ddr with saved setting
*/

int dhl_ddr_init(
    /* 1 */ int ddr_type,
    /* 2 */ void *p_param_table,
    /* 3 */ unsigned int  param_table_size,
    /* 3 */ int is_warm_boot,
    /* 4 */ void *p_saved_ddr_settings,
    /* 5 */ unsigned int saved_ddr_settings_size,
    /* 6 */ unsigned int options);


//// all callbacks
//typedef struct
//{
//    void (*putc_f)(char ch);
//    void (*dbg_printf)(int logLevel, const char* szFormat, ...);
//    
//    int (*ddr_init_util_callback_f)(int step_id, const char* info);
//    
//} dhl_call_back_t;
//
//int dhl_set_call_back(dhl_call_back_t* pt_callback);

// individual func
int dhl_set_putc_func(void (*putc_f)(char ch));

int dhl_set_dbg_printf_func(void (*dbg_printf)(int logLevel, const char* szFormat, ...));

int dhl_set_ddr_init_callback_func(int (*ddr_init_util_callback_f)(unsigned int id));

// check a param table 
// return 0 if valid
int dhl_ddr_check_param_table(void* param_table, 
                              int table_size, 
                              int* p_ddr_type,  // can be NULL
                              char** p_info,    // can be NULL
                              int* p_table_size); // can be NULL

// for status
int dhl_ddr_get_status(unsigned int* p_done_status, unsigned int* p_error_status);

// 0: no message, 1: error message, 2: normal message (default), 3: debug message (only available with debug lib)
//int dhl_set_msg_level(int msg_level); // not used. all is controlled by callback function.



//int dhl_change_syspll0(unsigned int freq, unsigned int freq1, unsigned int ssc, unsigned int ssc_freq, unsigned int ssc_amp, unsigned int ssc_mode);
//int dhl_change_syspll1(unsigned int freq, unsigned int freq1, unsigned int ssc, unsigned int ssc_freq, unsigned int ssc_amp, unsigned int ssc_mode);
//int dhl_change_cpupll(unsigned int freq, unsigned int freq1, unsigned int ssc, unsigned int ssc_freq, unsigned int ssc_amp, unsigned int ssc_mode);
int dhl_change_mempll(unsigned int freq, unsigned int freq1, unsigned int ssc, unsigned int ssc_freq, unsigned int ssc_amp, unsigned int ssc_mode);


#define DIAG_DHL_ERROR_PARAM_1        -101
#define DIAG_DHL_ERROR_PARAM_2        -102
#define DIAG_DHL_ERROR_PARAM_3        -103
#define DIAG_DHL_ERROR_ADDR_VIOLATE   -111
#define DIAG_DHL_ERROR_TABLE_WRONG    -112
#define DIAG_DHL_ERROR_SETTING_WRONG  -113


#define DIAG_DHL_ERROR_TIMEOUT        -120
#define DIAG_DHL_ERROR_PLL            -121

#define DIAG_DHL_ERROR_DDR_INIT_FAIL  -201

#define DIAG_DHL_ERROR_NA             -401


// mode register access 
int dhl_ddr_mrw_cmd(unsigned int addr, unsigned int val);

// multi-purpose register access for ddr3/ddr4
int dhl_ddr_mpw_cmd(unsigned int page, unsigned int mpr, unsigned int value);
int dhl_ddr_mpr_dump_cmd(void);

// only available with debug lib
//int dhl_debug_enable_cmd(int enable); // not used

int dhl_ddr_sr_enter(int b_power_down);
int dhl_ddr_sr_exit();

// for turn off sdram while keep soc vcore on
int dhl_ddr_sdram_power_down_prepare();
int dhl_ddr_sdram_power_up_reinit();

#ifdef __cplusplus
}
#endif
    
#endif //_DHL_H_