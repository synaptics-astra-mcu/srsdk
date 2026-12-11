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

#include <stdint.h>  // for uint8_t, size_t
#include <stdarg.h>  // for va_list, va_start, va_end
#include <stdio.h>   // for printf
#include <string.h>  // for memcpy, memset, memcmp
#include <stdlib.h>  // for malloc
#include "logger.h"

static uint8_t g_print_buf[512];
int seclib_printf(const char *format, ...)
{
    va_list arg_list;
    va_start(arg_list, format);
    vsprintf(g_print_buf, format, arg_list);
    va_end(arg_list);
    LOG_INFO(LOG_MOD_SYSTEM,"%s", g_print_buf);
}

void *seclib_memcpy(void *dest, const void *src, size_t n)
{
    void * ret;

    if (dest == NULL || src == NULL || n == 0) {
        return dest;
    }

    ret = memcpy(dest, src, n);

    return ret;
}

void *seclib_memset(void *s, int c, size_t n)
{
    void *ret;

    if (s == NULL || n == 0) {
        return s;
    }
    ret = memset(s, c, n);
    return ret;
}

int seclib_memcmp(const void *s1, const void *s2, size_t n)
{
    int r;

    if (s1 == NULL || s2 == NULL || n == 0) {
        return 0;
    }
    r = memcmp(s1, s2, n);
    return r;
}

void *seclib_malloc(size_t size)
{
    if (size == 0) {
        return NULL;
    }
    void *ptr = malloc(size);
    if (ptr == NULL) {
        LOG_INFO(LOG_MOD_SYSTEM,"Memory allocation failed for size: %zu\n", size);
    }

    for (size_t i = 0; i < size; i++) {
        ((uint8_t *)ptr)[i] = 0;  // Initialize memory to zero
    }
    return ptr;
}

void seclib_free(void *ptr)
{
    if (ptr != NULL) {
        free(ptr);
    }
}