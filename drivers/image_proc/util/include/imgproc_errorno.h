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

#ifndef _IMGP_ERRORNO_H_
#define _IMGP_ERRORNO_H_

#ifdef __cplusplus
extern "C" {
#endif

//#include "com_type.h"

/* helper MACROs */

// error code definitions
#define SYNA_IMGP_OK               0
#define SYNA_IMGP_ENODEV           1
#define SYNA_IMGP_EBADPARAM        2
#define SYNA_IMGP_EBADCALL         3
#define SYNA_IMGP_EUNSUPPORT       4
#define SYNA_IMGP_EIOFAIL          5
#define SYNA_IMGP_EUNCONFIG        6
#define SYNA_IMGP_ECMDQFULL        7
#define SYNA_IMGP_EFRAMEQFULL      8
#define SYNA_IMGP_EBCMBUFFULL      9
#define SYNA_IMGP_ENOMEM           10
#define SYNA_IMGP_EVBIBUFFULL      11
#define SYNA_IMGP_EHARDWAREBUSY    12


#ifdef __cplusplus
}
#endif

#endif
