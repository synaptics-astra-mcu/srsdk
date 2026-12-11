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

#ifndef _DHUB_ERRORNO_H_
#define _DHUB_ERRORNO_H_

#ifdef __cplusplus
extern "C" {
#endif

//#include "com_type.h"

/* helper MACROs */

// error code definitions
#define SYNA_DHUB_OK               0
#define SYNA_DHUB_ENODEV           1
#define SYNA_DHUB_EBADPARAM        2
#define SYNA_DHUB_EBADCALL         3
#define SYNA_DHUB_EUNSUPPORT       4
#define SYNA_DHUB_EIOFAIL          5
#define SYNA_DHUB_EUNCONFIG        6
#define SYNA_DHUB_ECMDQFULL        7
#define SYNA_DHUB_EFRAMEQFULL      8
#define SYNA_DHUB_EBCMBUFFULL      9
#define SYNA_DHUB_ENOMEM           10
#define SYNA_DHUB_EVBIBUFFULL      11
#define SYNA_DHUB_EHARDWAREBUSY    12


#ifdef __cplusplus
}
#endif

#endif
