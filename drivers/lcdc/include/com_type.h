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
* \file    com_type.h
*
* \brief   This file contains common type definitions shared across the
*          LCDC driver.
*
*/

#ifndef COM_TYPE_H_
#define COM_TYPE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdlib.h>
#include <string.h>

#define SUCCESS             0x0000

typedef unsigned char       UINT8;
typedef unsigned short      UINT16;
typedef unsigned int        UINT32;

typedef unsigned char       UCHAR;
typedef char                CHAR;
typedef unsigned int        SIZE_T;
typedef UCHAR               BOOLEAN;
typedef short               SHORT;
typedef unsigned short      USHORT;
typedef int                 INT;
typedef unsigned int        UINT;
typedef long                LONG;
typedef unsigned long       ULONG;
typedef long long           LONGLONG;
typedef unsigned long long  ULONGLONG;
typedef void                VOID;
typedef void*               PTR;
typedef void**              PHANDLE;
typedef void*               HANDLE;
typedef void*               PVOID;
typedef CHAR                INT8;
typedef short               INT16;
typedef int                 INT32;
typedef long long           INT64;
typedef unsigned long long  UINT64;

typedef UINT32             AMP_SHM_HANDLE; //the key that operate the share memory
typedef UINT32             SIZE_T;
typedef signed int         HRESULT;
#ifndef bool
typedef int        bool;
#endif

typedef     unsigned int        UNSG32;
typedef     signed int          SIGN32;
typedef     UNSG32              T64b [2];

#ifndef UNUSED
#define UNUSED(x)           (void)(x)
#endif

#ifndef BOOL
typedef unsigned char       BOOL;
#endif

#ifdef __cplusplus
}
#endif

#endif    /* COM_TYPE_H_ */
