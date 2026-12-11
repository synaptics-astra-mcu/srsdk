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

/* ****************************** Include files ********************************* */
#include "gesture_mouse_interpreter.h"

#include <stdlib.h>
#include <string.h>

/* **************************** Macro definitions ******************************* */
#define GM_BUTTON_LEFT                          (0x01U)
#define GM_BUTTON_RIGHT                         (0x02U)
#define GM_BUTTON_NONE                          (0x00U)

#define GM_CLASS_ID_PINCH                       (8U)
#define GM_CLASS_ID_FIST                        (9U)
#define GM_CLASS_ID_FOUR                        (6U)
#define GM_CLASS_ID_PALM                        (7U)

#define GM_SINGLE_CLICK_SEQ_LEN                 (2U)
#define GM_DOUBLE_CLICK_SEQ_LEN                 (4U)
#define GM_SEQ_NO_DELAY_MS                      (0U)

#define GM_ALPHA_MIN_X100                       (1)
#define GM_ALPHA_MAX_X100                       (100)
#define GM_PERCENT_SCALE_FLOAT                  (100.0f)
#define GM_FLOAT_ROUNDING_HALF_UP               (0.5f)

#define GM_CANDIDATE_COUNT_INIT                 (1U)
#define GM_REPORT_NO_MOTION                     (0)

/* ******************************* Type Definitions ****************************** */
typedef enum {
    GM_GESTURE_NONE = 0,
    GM_GESTURE_PALM,
    GM_GESTURE_ONE,
    GM_GESTURE_TWO,
    GM_GESTURE_DOUBLE_CLICK,
} gesture_state_t;

typedef struct {
    uint32_t last_report_ms;
    uint32_t last_click_ms;
    uint32_t last_hand_ms;
    uint8_t current_buttons;

    gesture_state_t stable_gesture;
    gesture_state_t prev_stable_gesture;
    gesture_state_t candidate_gesture;
    uint8_t candidate_count;

    bool palm_prev_valid;
    float palm_prev_x;
    float palm_prev_y;

    bool seq_active;
    uint8_t seq_buttons[GM_DOUBLE_CLICK_SEQ_LEN];
    uint16_t seq_delay_after_ms[GM_DOUBLE_CLICK_SEQ_LEN];
    uint8_t seq_count;
    uint8_t seq_index;
    uint32_t seq_next_ms;

    bool drag_enabled;
    bool fist_hold_active;
    bool fist_long_consumed;
    uint32_t fist_hold_start_ms;
} gesture_interpreter_state_t;

/* *************************** Variable Definitions ***************************** */
static gesture_interpreter_state_t g_interp_state;

/* **************************** Function definitions **************************** */
/**
 * \brief Check whether a target timestamp has been reached.
 *
 * \details Uses signed subtraction for wrap-safe comparison.
 *
 * \param now_ms Current timestamp in milliseconds.
 * \param target_ms Target timestamp in milliseconds.
 *
 * \return true when \p now_ms is at or past \p target_ms.
 */
static inline bool gm_time_reached(uint32_t now_ms, uint32_t target_ms)
{
    return ((int32_t)(now_ms - target_ms) >= 0);
}

/**
 * \brief Compute elapsed time in milliseconds.
 *
 * \param now_ms Current timestamp in milliseconds.
 * \param before_ms Previous timestamp in milliseconds.
 *
 * \return Elapsed time in milliseconds.
 */
static inline uint32_t gm_elapsed(uint32_t now_ms, uint32_t before_ms)
{
    return now_ms - before_ms;
}

/**
 * \brief Clamp cursor delta to configured per-report limits.
 *
 * \param value Input cursor delta.
 *
 * \return Clamped cursor delta.
 */
static int32_t gm_clamp_delta(int32_t value)
{
    if (value > CONFIG_APP_GM_MAX_DELTA_PER_REPORT) {
        return CONFIG_APP_GM_MAX_DELTA_PER_REPORT;
    }

    if (value < -CONFIG_APP_GM_MAX_DELTA_PER_REPORT) {
        return -CONFIG_APP_GM_MAX_DELTA_PER_REPORT;
    }

    return value;
}

/**
 * \brief Get smoothing alpha as normalized float.
 *
 * \return Alpha in the range [0.01, 1.00].
 */
static float gm_get_smoothing_alpha(void)
{
    int32_t alpha_x100 = CONFIG_APP_GM_CURSOR_SMOOTHING_ALPHA_X100;

    if (alpha_x100 < GM_ALPHA_MIN_X100) {
        alpha_x100 = GM_ALPHA_MIN_X100;
    } else if (alpha_x100 > GM_ALPHA_MAX_X100) {
        alpha_x100 = GM_ALPHA_MAX_X100;
    }

    return ((float)alpha_x100 / GM_PERCENT_SCALE_FLOAT);
}

/**
 * \brief Map model output class to gesture state.
 *
 * \param obs Observation from the vision pipeline.
 *
 * \return Decoded gesture state.
 */
static gesture_state_t gm_map_class_to_gesture(const gesture_mouse_observation_t *obs)
{
    int32_t conf_x100;

    if ((obs == NULL) || (!obs->hand_valid)) {
        return GM_GESTURE_NONE;
    }

    conf_x100 = (int32_t)(obs->class_conf * GM_PERCENT_SCALE_FLOAT + GM_FLOAT_ROUNDING_HALF_UP);
    if (conf_x100 < CONFIG_APP_GM_ACTION_CONFIDENCE_THRESHOLD_X100) {
        return GM_GESTURE_NONE;
    }

    switch (obs->class_id) {
        case GM_CLASS_ID_PALM:
            return GM_GESTURE_PALM;
        case GM_CLASS_ID_FOUR:
            return GM_GESTURE_ONE;
        case GM_CLASS_ID_PINCH:
            return GM_GESTURE_TWO;
        case GM_CLASS_ID_FIST:
            return GM_GESTURE_DOUBLE_CLICK;
        default:
            return GM_GESTURE_NONE;
    }
}

/**
 * \brief Initialize report fields to an idle no-op state.
 *
 * \param report Report object to initialize.
 */
static void gm_init_empty_report(gesture_mouse_report_t *report)
{
    report->emit = false;
    report->buttons = GM_BUTTON_NONE;
    report->dx = GM_REPORT_NO_MOTION;
    report->dy = GM_REPORT_NO_MOTION;
}

/**
 * \brief Schedule a single click sequence (press, release).
 *
 * \param button Button value to click.
 * \param now_ms Current timestamp in milliseconds.
 */
static void gm_schedule_single_click(uint8_t button, uint32_t now_ms)
{
    g_interp_state.seq_active = true;
    g_interp_state.seq_count = GM_SINGLE_CLICK_SEQ_LEN;
    g_interp_state.seq_index = 0U;
    g_interp_state.seq_next_ms = now_ms;

    g_interp_state.seq_buttons[0U] = button;
    g_interp_state.seq_delay_after_ms[0U] = CONFIG_APP_GM_REPORT_INTERVAL_MS;

    g_interp_state.seq_buttons[1U] = GM_BUTTON_NONE;
    g_interp_state.seq_delay_after_ms[1U] = GM_SEQ_NO_DELAY_MS;
}

/**
 * \brief Schedule a double click sequence.
 *
 * \param now_ms Current timestamp in milliseconds.
 */
static void gm_schedule_double_click(uint32_t now_ms)
{
    g_interp_state.seq_active = true;
    g_interp_state.seq_count = GM_DOUBLE_CLICK_SEQ_LEN;
    g_interp_state.seq_index = 0U;
    g_interp_state.seq_next_ms = now_ms;

    g_interp_state.seq_buttons[0U] = GM_BUTTON_LEFT;
    g_interp_state.seq_delay_after_ms[0U] = CONFIG_APP_GM_REPORT_INTERVAL_MS;

    g_interp_state.seq_buttons[1U] = GM_BUTTON_NONE;
    g_interp_state.seq_delay_after_ms[1U] = CONFIG_APP_GM_DOUBLE_CLICK_GAP_MS;

    g_interp_state.seq_buttons[2U] = GM_BUTTON_LEFT;
    g_interp_state.seq_delay_after_ms[2U] = CONFIG_APP_GM_REPORT_INTERVAL_MS;

    g_interp_state.seq_buttons[3U] = GM_BUTTON_NONE;
    g_interp_state.seq_delay_after_ms[3U] = GM_SEQ_NO_DELAY_MS;
}

/**
 * \brief Emit one report from the scheduled click sequence.
 *
 * \param now_ms Current timestamp in milliseconds.
 * \param report Output report.
 *
 * \return true when a sequence step is emitted.
 */
static bool gm_emit_sequence_step(uint32_t now_ms, gesture_mouse_report_t *report)
{
    uint8_t idx;

    if ((!g_interp_state.seq_active) || (report == NULL)) {
        return false;
    }

    if (!gm_time_reached(now_ms, g_interp_state.seq_next_ms)) {
        return false;
    }

    if (!gm_time_reached(now_ms,
                         g_interp_state.last_report_ms + CONFIG_APP_GM_REPORT_INTERVAL_MS)) {
        return false;
    }

    idx = g_interp_state.seq_index;
    report->emit = true;
    report->buttons = g_interp_state.seq_buttons[idx];
    report->dx = GM_REPORT_NO_MOTION;
    report->dy = GM_REPORT_NO_MOTION;

    g_interp_state.last_report_ms = now_ms;
    g_interp_state.current_buttons = report->buttons;

    if ((idx + 1U) >= g_interp_state.seq_count) {
        g_interp_state.seq_active = false;
        g_interp_state.seq_count = 0U;
        g_interp_state.seq_index = 0U;
        return true;
    }

    g_interp_state.seq_next_ms = now_ms + g_interp_state.seq_delay_after_ms[idx];
    g_interp_state.seq_index++;
    return true;
}

/**
 * \brief Reset interpreter runtime state.
 */
void gesture_mouse_interpreter_reset(void)
{
    memset(&g_interp_state, 0, sizeof(g_interp_state));
    g_interp_state.stable_gesture = GM_GESTURE_NONE;
    g_interp_state.prev_stable_gesture = GM_GESTURE_NONE;
    g_interp_state.candidate_gesture = GM_GESTURE_NONE;
}

/**
 * \brief Initialize interpreter module.
 */
void gesture_mouse_interpreter_init(void)
{
    gesture_mouse_interpreter_reset();
}

/**
 * \brief Process one observation and generate a mouse report if needed.
 *
 * \param obs Input observation.
 * \param report Output mouse report.
 */
void gesture_mouse_interpreter_update(const gesture_mouse_observation_t *obs,
                                      gesture_mouse_report_t *report)
{
    gesture_state_t raw_gesture;
    uint32_t now_ms;

    if ((obs == NULL) || (report == NULL)) {
        return;
    }

    gm_init_empty_report(report);

    now_ms = obs->timestamp_ms;
    raw_gesture = gm_map_class_to_gesture(obs);

    if (obs->hand_valid) {
        g_interp_state.last_hand_ms = now_ms;
    }

    if ((!obs->hand_valid) &&
        gm_time_reached(now_ms, g_interp_state.last_hand_ms + CONFIG_APP_GM_NO_HAND_TIMEOUT_MS)) {
        g_interp_state.stable_gesture = GM_GESTURE_NONE;
        g_interp_state.candidate_gesture = GM_GESTURE_NONE;
        g_interp_state.candidate_count = 0U;
        g_interp_state.palm_prev_valid = false;
        g_interp_state.seq_active = false;
        g_interp_state.fist_hold_active = false;
        g_interp_state.fist_long_consumed = false;
        g_interp_state.drag_enabled = false;

        if ((g_interp_state.current_buttons != GM_BUTTON_NONE) &&
            gm_time_reached(now_ms,
                            g_interp_state.last_report_ms + CONFIG_APP_GM_REPORT_INTERVAL_MS)) {
            report->emit = true;
            report->buttons = GM_BUTTON_NONE;
            g_interp_state.current_buttons = GM_BUTTON_NONE;
            g_interp_state.last_report_ms = now_ms;
            return;
        }
    }

    if (raw_gesture == g_interp_state.candidate_gesture) {
        if (g_interp_state.candidate_count < UINT8_MAX) {
            g_interp_state.candidate_count++;
        }
    } else {
        g_interp_state.candidate_gesture = raw_gesture;
        g_interp_state.candidate_count = GM_CANDIDATE_COUNT_INIT;
    }

    if ((g_interp_state.candidate_gesture != g_interp_state.stable_gesture) &&
        (g_interp_state.candidate_count >= CONFIG_APP_GM_STABLE_FRAME_COUNT)) {
        g_interp_state.stable_gesture = g_interp_state.candidate_gesture;
    }

    if (g_interp_state.stable_gesture == GM_GESTURE_DOUBLE_CLICK) {
        if (!g_interp_state.fist_hold_active) {
            g_interp_state.fist_hold_active = true;
            g_interp_state.fist_hold_start_ms = now_ms;
            g_interp_state.fist_long_consumed = false;
        }

        if ((!g_interp_state.fist_long_consumed) &&
            (gm_elapsed(now_ms, g_interp_state.fist_hold_start_ms) >= CONFIG_APP_GM_FIST_DRAG_HOLD_MS)) {
            g_interp_state.fist_long_consumed = true;
            g_interp_state.drag_enabled = !g_interp_state.drag_enabled;
            g_interp_state.seq_active = false;
            g_interp_state.seq_count = 0U;
            g_interp_state.seq_index = 0U;

            report->emit = true;
            report->buttons = g_interp_state.drag_enabled ? GM_BUTTON_LEFT : GM_BUTTON_NONE;
            report->dx = GM_REPORT_NO_MOTION;
            report->dy = GM_REPORT_NO_MOTION;
            g_interp_state.current_buttons = report->buttons;
            g_interp_state.last_report_ms = now_ms;
            g_interp_state.last_click_ms = now_ms;
            g_interp_state.prev_stable_gesture = g_interp_state.stable_gesture;
            return;
        }
    } else if (g_interp_state.fist_hold_active) {
        if ((!g_interp_state.fist_long_consumed) &&
            (!g_interp_state.seq_active) &&
            (gm_elapsed(now_ms, g_interp_state.last_click_ms) >= CONFIG_APP_GM_CLICK_COOLDOWN_MS)) {
            gm_schedule_double_click(now_ms);
            g_interp_state.last_click_ms = now_ms;
        }

        g_interp_state.fist_hold_active = false;
        g_interp_state.fist_long_consumed = false;
    }

    if (g_interp_state.prev_stable_gesture != g_interp_state.stable_gesture) {
        if ((!g_interp_state.seq_active) &&
            (gm_elapsed(now_ms, g_interp_state.last_click_ms) >= CONFIG_APP_GM_CLICK_COOLDOWN_MS)) {
            switch (g_interp_state.stable_gesture) {
                case GM_GESTURE_ONE:
                    gm_schedule_single_click(GM_BUTTON_LEFT, now_ms);
                    g_interp_state.last_click_ms = now_ms;
                    break;
                case GM_GESTURE_TWO:
                    gm_schedule_single_click(GM_BUTTON_RIGHT, now_ms);
                    g_interp_state.last_click_ms = now_ms;
                    break;
                default:
                    break;
            }
        }
    }

    if (gm_emit_sequence_step(now_ms, report)) {
        g_interp_state.prev_stable_gesture = g_interp_state.stable_gesture;
        return;
    }

    if ((g_interp_state.stable_gesture == GM_GESTURE_PALM) &&
        (raw_gesture == GM_GESTURE_PALM) &&
        obs->hand_valid) {
        int32_t dx;
        int32_t dy;
        float alpha;
        float smooth_x;
        float smooth_y;
        float delta_x;
        float delta_y;

        if (!g_interp_state.palm_prev_valid) {
            g_interp_state.palm_prev_x = obs->kptx;
            g_interp_state.palm_prev_y = obs->kpty;
            g_interp_state.palm_prev_valid = true;
            g_interp_state.prev_stable_gesture = g_interp_state.stable_gesture;
            return;
        }

        alpha = gm_get_smoothing_alpha();
        smooth_x = g_interp_state.palm_prev_x + ((obs->kptx - g_interp_state.palm_prev_x) * alpha);
        smooth_y = g_interp_state.palm_prev_y + ((obs->kpty - g_interp_state.palm_prev_y) * alpha);

        delta_x = smooth_x - g_interp_state.palm_prev_x;
        delta_y = smooth_y - g_interp_state.palm_prev_y;

        dx = (int32_t)((delta_x * (float)CONFIG_APP_GM_CURSOR_SPEED_PERCENT) /
                       GM_PERCENT_SCALE_FLOAT);
        dy = (int32_t)((delta_y * (float)CONFIG_APP_GM_CURSOR_SPEED_PERCENT) /
                       GM_PERCENT_SCALE_FLOAT);

        g_interp_state.palm_prev_x = smooth_x;
        g_interp_state.palm_prev_y = smooth_y;

        if (abs(dx) < CONFIG_APP_GM_CURSOR_DEADZONE) {
            dx = GM_REPORT_NO_MOTION;
        }

        if (abs(dy) < CONFIG_APP_GM_CURSOR_DEADZONE) {
            dy = GM_REPORT_NO_MOTION;
        }

        dx = gm_clamp_delta(dx);
        dy = gm_clamp_delta(dy);

        if ((dx != GM_REPORT_NO_MOTION) || (dy != GM_REPORT_NO_MOTION)) {
            if (gm_time_reached(now_ms,
                                g_interp_state.last_report_ms + CONFIG_APP_GM_REPORT_INTERVAL_MS)) {
                report->emit = true;
                report->buttons = g_interp_state.drag_enabled ? GM_BUTTON_LEFT : GM_BUTTON_NONE;
                report->dx = (int8_t)dx;
                report->dy = (int8_t)dy;

                g_interp_state.current_buttons = report->buttons;
                g_interp_state.last_report_ms = now_ms;
            }
        }
    } else {
        g_interp_state.palm_prev_valid = false;
    }

    g_interp_state.prev_stable_gesture = g_interp_state.stable_gesture;
}
