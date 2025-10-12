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
* @file logger_test.h
* @brief unit tests design for the logger module
* @details
*/

#ifndef _LOGGER_TEST_H
#define _LOGGER_TEST_H

#ifdef __cplusplus
extern "C" {
#endif

#include "logger.h"

    enum {
        LOGGER_TEST_RC_OK = 0,
        LOGGER_TEST_RC_FAIL = 1
    };

int logger_test_set_buffer_pointer(void);
int logger_test_init(void);
int logger_test_neg_init(void);
int logger_test_log_release(void);
int logger_test_set_get_modules(void);
int logger_test_neg_set_levels(void);
int logger_test_set_get_levels(void);
int logger_test_all_levels_print(void);
int logger_test_new_line(void);
int logger_test_level_filtering(void);
int logger_test_modules_filtering(void);
int logger_test_max_prints(void);
int logger_test_huge_msg(void);
int logger_test_uart(void);

#ifdef __cplusplus
}
#endif
#endif // LOGGER_TEST_H
