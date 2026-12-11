/**
 * SPDX-License-Identifier: Apache-2.0
 *
 * Copyright 2025 Synaptics Incorporated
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
