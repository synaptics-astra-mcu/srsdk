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
 * \file    adc_sample_app.c
 *
 * \brief   ADC driver sample application – task entry point.
 */

/*******************************************************************************
 *                              Include Files
 ******************************************************************************/

#include <stdio.h>
#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"
#include "logger.h"
#include "board.h"
#include "adc_sample_app.h"
#include "adc_board.h"

/*******************************************************************************
 *                             Function Definitions
 ******************************************************************************/

/**
 * \brief Entry point for the ADC sample application FreeRTOS task.
 */
void adc_sample_app(void)
{
    adc_sample_task(NULL);
}