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
* \file    lcdc_log.h
*
* \brief   This file contains the logging macros used by the LCDC driver.
*
*/

#ifndef _LCDC_LOG_H_
#define _LCDC_LOG_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "logger.h"

#define DISP_ENABLE_PRINTS  1

#if DISP_ENABLE_PRINTS
    #define DISP_LOG_INFO(fmt, ...)     LOG_INFO(LOG_MOD_LCDC, fmt, ##__VA_ARGS__)
    #define DISP_LOG_ERROR(fmt, ...)    LOG_ERROR(LOG_MOD_LCDC, fmt, ##__VA_ARGS__)
    #define DISP_LOG_DEBUG(fmt, ...)    LOG_DEBUG(LOG_MOD_LCDC, fmt, ##__VA_ARGS__)
    #define DISP_LOG_WARN(fmt, ...)     LOG_WARN(LOG_MOD_LCDC, fmt, ##__VA_ARGS__)
#else
    #define DISP_LOG_INFO(fmt, ...)     ((void)0)
    #define DISP_LOG_ERROR(fmt, ...)    ((void)0)
    #define DISP_LOG_DEBUG(fmt, ...)    ((void)0)
    #define DISP_LOG_WARN(fmt, ...)     ((void)0)
#endif

#ifdef __cplusplus
}
#endif

#endif //_LCDC_LOG_H_