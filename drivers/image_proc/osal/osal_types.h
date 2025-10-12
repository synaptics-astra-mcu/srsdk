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

#ifndef __OSAL_TYPES_H__
#define __OSAL_TYPES_H__
#include "com_type.h"

#define E_SUC               ( 0x00000000 )
#define E_ERR               ( 0x80000000 )

// generic error code macro
#define E_GEN_SUC( code ) ( E_SUC | E_GENERIC_BASE | ( code & 0x0000FFFF ) )
#define E_GEN_ERR( code )       ( E_ERR | E_GENERIC_BASE | ( code & 0x0000FFFF ) )

#ifdef S_OK
#undef S_OK
#endif

#define S_OK                E_GEN_SUC( 0x0000 ) // Success
#define S_FALSE             E_GEN_SUC( 0x0001 ) // Success but return false status
#define E_FAIL              E_GEN_ERR( 0x4005 ) // Unspecified failure
#define E_OUTOFMEMORY       E_GEN_ERR( 0x700E ) // Failed to allocate necessary memory

// error code base list
#define ERRORCODE_BASE          (0)
#define E_GENERIC_BASE          ( 0x0000 << 16 )
#define E_SYSTEM_BASE           ( 0x0001 << 16 )

#define E_NOTIMPL			E_GEN_ERR( 0x4001 )	// Not implemented
#define E_NOINTERFACE		E_GEN_ERR( 0x4002 )	// No such interface supported
#define E_POINTER			E_GEN_ERR( 0x4003 )	// Pointer that is not valid
#define E_ABORT				E_GEN_ERR( 0x4004 )	// Operation aborted
#define E_FAIL				E_GEN_ERR( 0x4005 )	// Unspecified failure
//#define E_NOPERMISSION		E_GEN_ERR( 0x4006 )	// No permission to do sth
#define E_UNEXPECTED		E_GEN_ERR( 0xFFFF )	// Unexpected failure
#define E_ACCESSDENIED		E_GEN_ERR( 0x7005 )	// General access denied error
#define E_HANDLE			E_GEN_ERR( 0x7006 )	// Handle that is not valid
#define E_OUTOFMEMORY		E_GEN_ERR( 0x700E )	// Failed to allocate necessary memory
#define E_INVALIDARG		E_GEN_ERR( 0x7057 )	// One or more arguments are not valid


#ifndef TRUE
#define TRUE							(1)
#endif
#ifndef FALSE
#define FALSE							(0)
#endif

#ifndef NULL
#define NULL			((void *)0)
#endif


enum HRESULT_VALUE {
    SUCCESS         = 0x0000,   /**< Success. */
    ERR_NOTIMPL     = 0x0001,   /**< Function/feature not implementated. */
    ERR_ERRPARAM    = 0x0002,   /**< Function parameter error. */
    ERR_NOMEM       = 0x0003,   /**< Not enough memory. */
    ERR_NOSHM       = 0x0004,   /**< Not enough share memory. */
    ERR_TIMEOUT     = 0x0005,   /**< Operation timeout. */
    ERR_ERRSYSCALL  = 0x0006,   /**< Syscall error. */
    ERR_IOFAIL      = 0x0007,   /**< Perepheral IO fail. */
    ERR_EVENTFULL   = 0x0008,   /**< Event queue full. */
    ERR_HWBUSY      = 0x0009,   /**< Hardware busy. */
    ERR_HWFAIL      = 0x000A,   /**< Hardware fail. */
    ERR_OSALFAIL    = 0x000B,   /**< OSAL fail. */
    ERR_NOSWRSC     = 0x000C,   /**< Not enough software resource. */
    ERR_NOHWRSC     = 0x000D,   /**< Not enough hardware resource. */
    ERR_SWSTATEWRONG= 0x000E,   /**< Don't permit in current software state. */
    ERR_HWSTATEWRONG= 0x000F,   /**< Don't permit in current hardware state. */
    ERR_RCPERROR    = 0x0010,   /**< RPC error. */
    ERR_SWMODEWRONG = 0x0011,   /**< Software mode wrong. */
    ERR_HWMODEWRONG = 0x0012,   /**< Hardware mode wrong. */
    ERR_CONNCLEARED = 0x0013,   /**< Connection has been cleared error. */
    ERR_RANGEPARAM  = 0x0014,   /**< Parameter is out of range. */
    ERR_CANCELLED   = 0x0015,   /**< Operation is cancelled. */
    ERR_BDERROR     = 0x0016,   /**< BD data error. */

    ERR_PRIVATE_BASE= 0x1000,   /**< The module private error value base. */
};


#define CHKHR			{ if (FAILED(hr)) { return hr; }}
#define CHKHR_OUT		{ if (FAILED(hr)) { goto out; }}
#define CHKPTR(ptr)		{ if (!ptr) { return hr; }}
#define CHKPTR_OUT(ptr)	{ if (!ptr) { goto out; }}

#define CHKPTR_OUT_HR(ptr, out_hr)	{ if (!(ptr)) { hr = (out_hr); goto out; }}
#define CHKHR_RETURN(ret) 			{ if (FAILED(hr)) { return (ret); }}
#define CHKPTR_RETURN(ptr, ret) 	{ if (!(ptr)) { return (ret); }}

#endif

