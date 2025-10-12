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

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "fw_error.h"
#include "logger.h"

#ifdef CONFIG_CPU_GET_CALL_ADDR_SUPPORTED
static intptr_t fw_cpu_get_call_addr(intptr_t return_address)
{
        return return_address;
}
#endif

static void fw_error_check_failed_print(const char *msg, fw_err_t rc, const char *file, int line, const char *function, const char *expression, intptr_t addr)
{
#ifdef CONFIG_ERR_TO_NAME_SUPPORTED
	LOG_ERROR(LOG_MOD_GENERIC, " (%s)", fw_err_to_name(rc));
#endif
#ifdef CONFIG_CPU_GET_CALL_ADDR_SUPPORTED
	LOG_ERROR(LOG_MOD_GENERIC, " at 0x%08x\n", fw_cpu_get_call_addr(addr));
#endif
	LOG_ERROR(LOG_MOD_GENERIC, "file: \"%s\" line %d\nfunc: %s\nexpression: %s\n", file, line, function, expression);
}

void _fw_error_check_failed_without_abort(fw_err_t rc, const char *file, int line, const char *function, const char *expression)
{
    fw_error_check_failed_print("FW_ERROR_CHECK_WITHOUT_ABORT", rc, file, line, function, expression, (intptr_t)__builtin_return_address(0));
}

void _fw_error_check_failed(fw_err_t rc, const char *file, int line, const char *function, const char *expression)
{
    fw_error_check_failed_print("FW_ERROR_CHECK", rc, file, line, function, expression, (intptr_t)__builtin_return_address(0));
    abort();
}
