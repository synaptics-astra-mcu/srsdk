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
 * \file    sm_rt_module.c
 *
 * \brief   This file contains functions for runtime module management in the system manager.
 *
 */
/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "syna_device.h"
#include "sm_rt_module.h"

/*****************************************************************************
*                             Variable definitions
******************************************************************************/
extern unsigned int __rt_module_descs_start__;
extern unsigned int __rt_module_descs_end__;

#define RT_MODULE_DESCS_START    (&__rt_module_descs_start__)
#define RT_MODULE_DESCS_END    (&__rt_module_descs_end__)

static rt_module_desc_t *rt_module_descs;

#define RT_MODULE_DESCS_NUM        (((unsigned int)RT_MODULE_DESCS_END - (unsigned int)RT_MODULE_DESCS_START)\
                    / sizeof(rt_module_desc_t))


/******************************************************************************
*                             Function definitions
******************************************************************************/

/**
 * \brief Retrieves the runtime module descriptor by index.
 * \param index The index of the module descriptor.
 * \return Pointer to the module descriptor, or NULL if invalid.
 */
rt_module_desc_t * get_rt_module_desc(int index)
{
    if (RT_MODULE_DESCS_NUM == 0)
        return NULL;

    if(index >= RT_MODULE_DESCS_NUM)
        return NULL;

    rt_module_descs = (rt_module_desc_t *)RT_MODULE_DESCS_START;

    return &rt_module_descs[index];
}

