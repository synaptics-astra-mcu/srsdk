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
 * @file	typedefs.h
 *
 * @brief	This file contains type definitions for SR100
 *
 * @details
 */

#ifndef _TYPEDEFS_H_
#define _TYPEDEFS_H_

#ifdef __cplusplus
extern "C" {
#endif

/*----------------------------------------------------------------------------
 Includes Files
 *---------------------------------------------------------------------------*/


/*----------------------------------------------------------------------------
 Type Definitions
 *---------------------------------------------------------------------------*/
// Return codes
#define APBL_RC_OK 		(0)
#define APBL_RC_FAIL 	(1)

// Null definition
#ifndef NULL
	#define NULL 		(0)
#endif

// LENGTHOF macro. Use in order to get number of items in array.
#define LENGTHOF(x) 	(sizeof(x) / sizeof((x)[0]))

#ifdef __cplusplus
}
#endif

#endif /* _TYPEDEFS_H_ */
