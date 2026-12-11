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

#ifndef __SM_RT_MODULE_H_
#define __SM_RT_MODULE_H_

/*******************************************************************************
*                               Macro definitions
*******************************************************************************/
#define MAX_RT_MODULE	32

/* Prototype for module init function */
typedef int (*rt_module_init)(void);

/* Prototype for create runtime task function */
typedef void (*rt_module_task)(void);

/* Prototype for module message handle function
 * (both external and internal message) */
typedef int (*rt_module_msg_proc)(void * data, int len);

typedef struct rt_module_desc {
	const char *name;
	int module_id;
	rt_module_init init_func;
	rt_module_task c_task;
	rt_module_msg_proc msg_handle;
	rt_module_msg_proc in_msg_handle;
} rt_module_desc_t;

/*
 * Convenience macro to declare a service descriptor
 */
#define DECLARE_RT_MODULE(_name, _id, _init_func, _create_task, _msg_hl, _in_msg_hl) \
	static const rt_module_desc_t __rt_module_desc_ ## _name \
		__attribute__((__section__("rt_modules"))) __attribute__((__used__)) = { \
			.name = #_name, \
			.module_id = _id, \
			.init_func = _init_func, \
			.c_task = _create_task, \
			.msg_handle = _msg_hl,  \
			.in_msg_handle = _in_msg_hl }

rt_module_desc_t * get_rt_module_desc(int index);

/**
 * \brief Enumeration of SM module IDs.
 */
typedef enum
{
    MV_SM_ID_POWER = 1,       /**< Power module */
    MV_SM_ID_COMM,            /**< Communication module */
    MV_SM_ID_IR,              /**< IR module */
    MV_SM_ID_KEY,             /**< Key module */
    MV_SM_ID_SYS,             /**< System module */
    MV_SM_ID_WDT,             /**< Watchdog module */
    MV_SM_ID_TEMP,            /**< Temperature module */
    MV_SM_ID_VFD,             /**< VFD module */
    MV_SM_ID_SPI,             /**< SPI module */
    MV_SM_ID_I2C,             /**< I2C module */
    MV_SM_ID_UART,            /**< UART module */
    MV_SM_ID_CEC,             /**< CEC module */
    MV_SM_ID_WOL,             /**< WOL module */
    MV_SM_ID_LED,             /**< LED module */
    MV_SM_ID_ETH,             /**< Ethernet module */
    MV_SM_ID_DDR,             /**< DDR module */
    MV_SM_ID_WIFIBT,          /**< WiFi/BT module */
    /* add new module id here */
    MV_SM_ID_DEBUG,           /**< Debug module */
    MV_SM_ID_CONSOLE,         /**< Console module */
    MV_SM_ID_PMIC,            /**< PMIC module */
    MV_SM_ID_AUDIO,           /**< Audio module */
    MV_SM_ID_GPIO,            /**< GPIO module */
    MV_SM_ID_GPIOBTN,         /**< GPIO button module */
    MV_SM_ID_ADCBTN,          /**< ADC button module */
    MV_SM_ID_IPC,             /**< IPC module */
    MV_SM_ID_TIMER,           /**< Timer module */
    MV_SM_ID_DISP,            /**< Display module */
    MV_SM_ID_MAX,             /**< Maximum module ID */
} mv_sm_module_id_t;

#endif // #ifndef __SM_RT_MODULE_H_
