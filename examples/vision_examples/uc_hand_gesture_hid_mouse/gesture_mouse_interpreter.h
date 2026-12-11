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

#ifndef _GESTURE_MOUSE_INTERPRETER_H_
#define _GESTURE_MOUSE_INTERPRETER_H_

#ifdef __cplusplus
extern "C" {
#endif

/* ****************************** Include files ********************************* */
#include <stdbool.h>
#include <stdint.h>

/* ******************************* Type Definitions ****************************** */
/**
 * \brief Input observation from the vision pipeline.
 */
typedef struct {
    bool hand_valid;
    uint8_t class_id;
    float class_conf;
    float kptx;
    float kpty;
    uint32_t timestamp_ms;
} gesture_mouse_observation_t;

/**
 * \brief Output HID mouse report fields.
 */
typedef struct {
    bool emit;
    uint8_t buttons;
    int8_t dx;
    int8_t dy;
} gesture_mouse_report_t;

/* *************************** Function declarations **************************** */
/**
 * \brief Initialize interpreter state.
 */
void gesture_mouse_interpreter_init(void);

/**
 * \brief Reset interpreter state.
 */
void gesture_mouse_interpreter_reset(void);

/**
 * \brief Update interpreter with a new observation.
 *
 * \param obs    Input observation from vision pipeline.
 * \param report Output report (filled if emit is true).
 */
void gesture_mouse_interpreter_update(const gesture_mouse_observation_t *obs,
                                      gesture_mouse_report_t *report);

#ifdef __cplusplus
}
#endif

#endif /* _GESTURE_MOUSE_INTERPRETER_H_ */
