/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Copyright 2024-2025 Synaptics Incorporated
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
 * \file      syna_version.h
 *
 * \brief     Contains common SDK version info, system service, and initialization functions.
 */

#ifndef __SYNA_VERSION_H__
#define __SYNA_VERSION_H__

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                               Macro Definitons
*******************************************************************************/

#define SDK_VER_MAJOR                       (1)
#define SDK_VER_MINOR                       (8)
#define SDK_VER_REVISION                    (0)

/**
 * \brief   Print SDK version
 */
#define sdk_version() \
do { \
    LOG_INFO(LOG_MOD_SYSTEM, "%s SDK version %d.%d.%d\n", CONFIG_PROJECT, SDK_VER_MAJOR, \
        SDK_VER_MINOR, SDK_VER_REVISION); \
} while(0)

#ifdef __cplusplus
}
#endif

#endif /*  __SYNA_VERSION_H__ */
