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
 * @file    process_bootsource.c
 *
 * @brief    Process boot source, load images from eMMC or XSPI based on boot source
 */

//****************************** Include files *********************************

#include "syna_device.h"
#include "logger.h"
#include "process_bootsource.h"
#include "Driver_Common.h"
#include "hw_init.h"

sm_status_en handle_cold_boot(void)
{
    return handle_cold_boot_impl();
}
