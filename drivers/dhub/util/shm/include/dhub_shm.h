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

#ifndef _DHUB_SHM_H_
#define _DHUB_SHM_H_

#include "dhub_errorno.h"
#include "com_type.h"
#include "osal_shm.h"

void *DHUB_SHM_GetVirtualAddress(SHM_HANDLE  phShm, unsigned int offset);
void *DHUB_SHM_GetPhysicalAddress(SHM_HANDLE  phShm, unsigned int offset);
UINT DHUB_SHM_CleanCache(SHM_HANDLE  phShm, unsigned int offset, unsigned int  size);
UINT DHUB_SHM_Free(SHM_HANDLE  phShm);
UINT  DHUB_SHM_MALLOC(unsigned int  eMemType, unsigned int  uiSize, unsigned int  uiAlign, SHM_HANDLE  *phShm);

#endif /* _DHUB_SHM_H_ */
