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

/// @file errors.h

#ifndef __IMGP_ERRORS_H__
#define __IMGP_ERRORS_H__
#include <stdint.h>

typedef uint8_t RESULT;

#define IMGP_SUCCESS 0
#define IMGP_FAIL 1
#define IMGP_NULL_PARAM 2
#define IMGP_INVALID_PARAM 3
#define IMGP_WRONG_STATE 4
#define IMGP_INVALID_PL_REQ 5
#define IMGP_INVALID_FORMAT 6

#define CHECK_RESULT_EXIT(res) do { if (res != IMGP_SUCCESS) { return -1; } } while(0)
#endif
