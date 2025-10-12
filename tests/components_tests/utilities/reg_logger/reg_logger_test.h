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


#ifndef  REG_LOGGER_TEST_H
#define  REG_LOGGER_TEST_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    REG_LOGGER_TEST_RC_OK = 0,
    REG_LOGGER_TEST_RC_FAIL
};

uint32_t reg_logger_test_add_validate_multiple();
uint32_t reg_logger_test_remove_none();
uint32_t reg_logger_test_add_to_full();


#ifdef __cplusplus
}
#endif

#endif 
