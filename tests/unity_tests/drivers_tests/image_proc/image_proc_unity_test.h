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


#ifndef _IMAGE_PROC_TEST_H
#define _IMAGE_PROC_TEST_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "imgproc_wrapper.h"

uint32_t 	image_proce_test_init(void);
uint32_t 	image_proce_test_deinit(void);
uint32_t 	image_proce_test_select_datapath(void);
int         imgproc_unity_test_main(void);
#ifdef __cplusplus
}
#endif

#endif



