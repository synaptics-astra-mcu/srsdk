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
 * \file    sm_main.c
 *
 * \brief   This file contains the main functions for the system manager.
 *
 */
/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "syna_device.h"
#include "sm_rt_module.h"

/******************************************************************************
*                             Function definitions
******************************************************************************/

/**
 * \brief Creates system management tasks for registered RT modules.
 */
void sys_mng_task_create(void)
{
    int index = 0;
    rt_module_desc_t * module = NULL;

    for(index = 0; ; index++) {
        module = get_rt_module_desc(index);
        if(module == NULL)
            break;
        if(module->init_func) {
            module->init_func();
        }
        if(module->c_task) {
            module->c_task();
        }
    }
}