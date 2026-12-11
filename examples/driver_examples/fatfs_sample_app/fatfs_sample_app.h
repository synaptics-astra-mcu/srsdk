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

#ifndef _FATFS_SAMPLE_APP_H_
#define _FATFS_SAMPLE_APP_H_

/*******************************************************************************
*                              Include files
*******************************************************************************/

#include "ff.h"
#include "sdio.h"

/*******************************************************************************
*                            Function definitions
*******************************************************************************/

/*Creates the FATFS Sample App*/
void fatfs_sample_app_create(void);

/*Starts the FATFS Sample App*/
void fatfs_sample_app_start(void);

/*Main function of FATFS Sample App*/
void fatfs_sample_app_main(void);

/*Create Fatfs sample application task*/
void task_create();


#endif  /*_FATFS_SAMPLE_APP_H_*/
