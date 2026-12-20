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

#ifndef __ADC_BOARD_H__
#define __ADC_BOARD_H__

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief FreeRTOS task function for the ADC board test.
 *
 * Invoked by adc_sample_app() via the task wrapper. Runs all ADC test
 * scenarios in sequence, then calls vTaskDelete(NULL).
 *
 * \param pvParameters  Unused task parameter (pass NULL).
 */
void adc_sample_task(void *pvParameters);

#ifdef __cplusplus
}
#endif

#endif /* __ADC_BOARD_H__ */
