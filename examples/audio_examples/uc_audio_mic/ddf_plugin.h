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

#include <stdint.h>

#ifndef _DDF_PLUGIN_H_
#define _DDF_PLUGIN_H_

/**
 * @brief  Initialize the DDF
 *         Sets up required resources and configurations for DDF operations
 *
 * @return SUCCESS/FAILURE 
 */
int ddf_pe_init(void);

/**
 * @brief  Start the DDF 
 *
 * @return SUCCESS/FAILURE
 */
int ddf_pe_start(void);

/**
 * @brief  Stop the DDF 
 *
 * @return SUCCESS/FAILURE 
 */
int ddf_pe_stop(void);

#endif