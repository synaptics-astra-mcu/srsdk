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


#ifndef  REG_LOGGER_H
#define  REG_LOGGER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

enum {
	REG_LOGGER_RC_FAIL = -1,
	REG_LOGGER_RC_OK = 0
};

enum {
	REG_LOGGER_WRITE = 0,
	REG_LOGGER_READ ,
	REG_LOGGER_NONE
};

uint32_t  log_register_init(void);
uint32_t  log_register_add(uint32_t addr,uint32_t value, uint32_t is_write);
uint32_t  log_register_remove(uint32_t* addr, uint32_t *value, uint32_t*is_write);

#ifdef __cplusplus
}
#endif

#endif 
