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

#ifndef ADC_SAMPLE_APP_H
#define ADC_SAMPLE_APP_H

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
 *                              Include Files
 ******************************************************************************/

#include <stdint.h>
#include "adc.h"

/**
 * \addtogroup group_adc_driver_sample_app
 * \{
 * Test Application for the SAR ADC peripheral.
 *
 * Demonstrates both polling and interrupt-driven single-shot conversions,
 * as well as continuous-mode acquisition and the BIST self-test sequence.
 * Results are printed to the console for functional verification.
 */

/*******************************************************************************
 *                             Function Prototypes
 ******************************************************************************/

/**
 * \brief Entry point for the ADC sample application FreeRTOS task.
 *
 * Called from main() via xTaskCreateStatic(). Runs all ADC test scenarios
 * in sequence, then deletes itself.
 */
void adc_sample_app(void);

/** \} group_adc_driver_sample_app */

#ifdef __cplusplus
}
#endif

#endif /* ADC_SAMPLE_APP_H */
