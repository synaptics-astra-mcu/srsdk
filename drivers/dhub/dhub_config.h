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

#ifndef __DHUB_CONFIG_H__
#define __DHUB_CONFIG_H__

#include "dhub_drv.h"

#ifdef __cplusplus
extern "C" {
#endif

void DhubInitialization(
    SIGN32 cpuId,
    UNSG32 dHubBaseAddr,
    UNSG32 hboSramAddr,
    HDL_dhub2d *pdhubHandle,
    DHUB_channel_config *dhub_config,
    SIGN32 numOfChans,
    DHUB_TYPE dHubType,
    char *dhubName,
    char **chanName,
    char **intrName);

#ifdef __cplusplus
}
#endif

#endif // __DHUB_CONFIG_H__
