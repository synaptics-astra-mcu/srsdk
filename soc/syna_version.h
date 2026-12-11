/*
 * (C) Copyright 2024-2025 Synaptics Incorporated. All rights reserved.
 *
 * This program is the proprietary software of Synaptics and/or its licensors,
 * and may only be used, duplicated, modified or distributed under the authorized
 * license from Synaptics.
 * ANY USE OF THE SOFTWARE OTHER THAN AS AUTHORIZED UNDER THIS LICENSE OR
 * COPYRIGHT LAW IS PROHIBITED.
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
