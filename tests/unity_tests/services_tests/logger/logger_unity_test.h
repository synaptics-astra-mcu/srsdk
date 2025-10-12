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

#ifndef __LOGGER_TEST_H__
#define __LOGGER_TEST_H__

#ifdef __cplusplus
extern "C" {
#endif


#include <stdint.h>
#include "logger.h"
#include "logger_test.h"

#define BASIC_API_TEST						0

int logger_unity_test_main(void);
void logger_unity_test_init(void);
void logger_unity_test_neg_init(void);
void logger_unity_test_log_release(void);
void logger_unity_test_set_get_module(void);
void logger_unity_test_neg_set_levels(void);
void logger_unity_test_set_get_levels(void);
void logger_unity_test_all_levels_print(void);
void logger_unity_test_new_line(void);
void logger_unity_test_module_filtering(void);
void logger_unity_test_level_filtering(void);
void logger_unity_test_test_uart(void);

#ifdef __cplusplus
}
#endif

#endif
