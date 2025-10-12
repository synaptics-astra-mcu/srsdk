/*
 * SPDX-FileCopyrightText: Copyright 2021 Arm Limited and/or its affiliates
 * <open-source-office@arm.com> SPDX-License-Identifier: Apache-2.0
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
#ifndef ML_EMBEDDED_CORE_LOG_H
#define ML_EMBEDDED_CORE_LOG_H

#ifdef __cplusplus
extern "C" {
#endif

#include <inttypes.h>
#include <stdio.h>
#include "logger.h"

#if !defined(__ARMCC_VERSION)
#define __STDC_FORMAT_MACROS 1
#endif

#define LOG_LEVEL_TRACE 0
#define LOG_LEVEL_DEBUG 1
#define LOG_LEVEL_INFO  2
#define LOG_LEVEL_WARN  3
#define LOG_LEVEL_ERROR 4
#define LOG_LEVEL_DISABLED	5

#ifndef LOG_LEVEL
#define LOG_LEVEL LOG_LEVEL_TRACE
#endif /*LOG_LEVEL*/

#if !defined(UNUSED)
#define UNUSED(x) ((void)(x))
#endif /* #if !defined(UNUSED) */

#if (LOG_LEVEL == LOG_LEVEL_TRACE)
#if CONFIG_MODULE_PROFILER_SYNA_ADAPTATION
#define trace(...) // LOG_VERBOS(LOG_MOD_INFERENCE, __VA_ARGS__)
#else
#define trace(...)      \
    printf("TRACE - "); \
    printf(__VA_ARGS__)
#endif
#else
#define trace(...)
#endif /* LOG_LEVEL == LOG_LEVEL_TRACE */

#if (LOG_LEVEL <= LOG_LEVEL_DEBUG)
#if CONFIG_MODULE_PROFILER_SYNA_ADAPTATION
#define debug(...) // LOG_DEBUG(LOG_MOD_INFERENCE, __VA_ARGS__)
#else
#define debug(...)      \
    printf("DEBUG - "); \
    printf(__VA_ARGS__)
#endif
#else
#define debug(...)
#endif /* LOG_LEVEL > LOG_LEVEL_TRACE */

#if (LOG_LEVEL <= LOG_LEVEL_INFO)
#if CONFIG_MODULE_PROFILER_SYNA_ADAPTATION
#define info(...) LOG_INFO(LOG_MOD_INFERENCE, __VA_ARGS__)
#else
#define info(...)      \
    printf("INFO - "); \
    printf(__VA_ARGS__)
#endif
#else
#define info(...)
#endif /* LOG_LEVEL > LOG_LEVEL_DEBUG */

#if (LOG_LEVEL <= LOG_LEVEL_WARN)
#if CONFIG_MODULE_PROFILER_SYNA_ADAPTATION
#define warn(...) LOG_WARNING(LOG_MOD_INFERENCE, __VA_ARGS__)
#else
#define warn(...)      \
    printf("WARN - "); \
    printf(__VA_ARGS__)
#endif
#else
#define warn(...)
#endif /* LOG_LEVEL > LOG_LEVEL_INFO */

#if (LOG_LEVEL <= LOG_LEVEL_ERROR)
#if CONFIG_MODULE_PROFILER_SYNA_ADAPTATION
#define printf_err(...) LOG_ERROR(LOG_MOD_INFERENCE, __VA_ARGS__)
#else
#define printf_err(...) \
    printf("ERROR - "); \
    printf(__VA_ARGS__)
#endif
#else
#define printf_err(...)
#endif /* LOG_LEVEL > LOG_LEVEL_INFO */

#ifdef __cplusplus
}
#endif

#endif /* ML_EMBEDDED_CORE_LOG_H */
