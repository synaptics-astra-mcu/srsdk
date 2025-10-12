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
* @file fw_update_cfg.h
* @brief Hash defined configuration file for fw update (per product)
* @details
* @bug No know bugs.
*/

#ifndef _FW_UPDATE_CFG_H
#define _FW_UPDATE_CFG_H

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

//********************************** Definitions *******************************
#define FW_UPDATE_NUM_COMPONENTS 	(4) // Number of SW components to be used through FW Update process (APP, SDK, MODEL, APBL, SPK)
#define FW_UPDATE_APP_NUM_SLOTS		(2) // Number of slots (A/B) for APP components
#define FW_UPDATE_SDK_NUM_SLOTS		(2)	// Number of slots (A/B) for SDK components
#define FW_UPDATE_MODEL_NUM_SLOTS	(1)	// Number of slots (A/B) for MODEL components
#define FW_UPDATE_APBL_NUM_SLOTS	(2)	// Number of slots (A/B) for APBL components
#define FW_UPDATE_SPK_NUM_SLOTS		(2)	// Number of slots (A/B) for SPK components
#define FW_UPDATE_POST_ACCEPT_CLEAN (1) // Host to call clean() after accept()?
#define FW_UPDATE_POST_REJECT_CLEAN (1) // Host to call clean() after reject()?
#define FW_UPDATE_ERASE_ON_CLEAN 	(0) // Erase storage area after clean()?
#define FW_UPDATE_SDK_POST_UART 	(0) // Do SDK POST (Power On Self Test) for UART?
// Here add other SDK POST compilation flags:
//#define FW_UPDATE_SDK_POST_TBD1 	(0)
//#define FW_UPDATE_SDK_POST_TBD2 	(0)

//*************************** Function Declarations ****************************

#ifdef __cplusplus
}
#endif

#endif // _FW_UPDATE_CFG_H
