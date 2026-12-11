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

#ifndef ADC_DRIVER_H
#define ADC_DRIVER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include "syna_device.h"
#include "adc_registers.h"

/***************************************************************************//**
 * \defgroup group_adc_driver ADC
 * \ingroup  api_ref
 * \{
 *
 * The SAR ADC driver provides a high-level, easy-to-use API for configuring
 * and operating the Successive Approximation Register (SAR) ADC hardware
 * block on Synaptics MCUs.
 *
 * The ADC block offers a 12-bit resolution successive approximation converter
 * with eight selectable input channels, three conversion modes (single-shot,
 * continuous, and window comparison), configurable interrupt sources, and a
 * built-in self-test (BIST) mechanism.
 *
 * \section group_adc_features Key Features
 * - 12-bit resolution SAR ADC
 * - Eight multiplexed input channels (CH0–CH7)
 * - Single-shot, continuous, and window-comparison conversion modes
 * - Configurable upper and lower limit thresholds for window mode
 * - Three interrupt sources: conversion-done, upper-limit fail, lower-limit fail
 * - Interrupt-driven and polling read models
 * - Built-In Self-Test (BIST) with configurable min/max reference bounds
 *
 * \section group_adc_api_organization API Organization
 * - Initialization / Deinitialization
 *       - adc_init(), adc_deinit()
 * - Configuration
 *       - adc_config()
 * - Channel control
 *       - adc_select_channel()
 * - Interrupt control
 *       - adc_enable_interrupt(), adc_get_interrupt_status()
 * - Enable / Disable
 *       - adc_enable(), adc_disable()
 * - Conversion
 *       - adc_start_conversion(), adc_read()
 * - Callback
 *       - adc_register_callback()
 * - BIST
 *       - adc_bist_configure(), adc_bist_start(), adc_bist_get_status()
 *
 * \section group_adc_usage Typical Usage
 * 1. Call adc_init() to reset the block and prepare driver state.
 * 2. Populate an ::adc_config_t and call adc_config() to set conversion mode,
 *    clock divider, analog tuning, and threshold limits.
 * 3. Select the desired input channel with adc_select_channel().
 * 4. Optionally register a callback with adc_register_callback() for
 *    interrupt-driven operation and enable interrupts with adc_enable_interrupt().
 * 5. Enable the ADC block with adc_enable().
 * 6. Trigger a conversion with adc_start_conversion().
 * 7. Poll for completion or wait for the callback, then call adc_read() to
 *    retrieve the 12-bit result.
 * 8. When finished, disable the block with adc_disable() and call adc_deinit()
 *    to release all resources.
 *
 * \subsection group_adc_snippet_polling Polling Example
 * \code
 * void adc_polling_example(void)
 * {
 *     adc_config_t cfg = {
 *         .conv_mode      = ADC_CONV_MODE_21CYCLE,
 *         .conv_type      = ADC_CONV_TYPE_SINGLE,
 *         .bgclk_div      = 9,          // default clock divider
 *         .cont_conv_intv = 0,
 *         .con_data_lt    = 0,
 *         .ana_reg        = 0,          // default analog tuning
 *         .ulimit_value   = 0xFFF,      // upper threshold (disabled)
 *         .llimit_value   = 0x000,      // lower threshold (disabled)
 *     };
 *
 *     adc_init(ADC_INSTANCE_0);
 *     adc_config(ADC_INSTANCE_0, &cfg);
 *     adc_select_channel(ADC_INSTANCE_0, ADC_CH_0);
 *     adc_enable(ADC_INSTANCE_0);
 *
 *     adc_start_conversion(ADC_INSTANCE_0);
 *
 *     uint32_t status = 0;
 *     while (!(status & ADC_INT_CONV_DONE)) {
 *         adc_get_interrupt_status(ADC_INSTANCE_0, &status);
 *     }
 *
 *     uint16_t result = 0;
 *     adc_read(ADC_INSTANCE_0, &result);
 *
 *     adc_disable(ADC_INSTANCE_0);
 *     adc_deinit(ADC_INSTANCE_0);
 * }
 * \endcode
 *
 * \subsection group_adc_snippet_interrupt Interrupt-Driven Example
 * \code
 * void adc_event_handler(adc_instance_en id, adc_event_en event, void *user_data)
 * {
 *     if (event == ADC_EVENT_CONV_DONE) {
 *         uint16_t result = 0;
 *         adc_read(id, &result);
 *         // process result ...
 *     } else if (event == ADC_EVENT_ULIMIT_FAIL) {
 *         // handle over-range condition
 *     } else if (event == ADC_EVENT_LLIMIT_FAIL) {
 *         // handle under-range condition
 *     }
 * }
 *
 * void adc_irq_example(void)
 * {
 *     adc_config_t cfg = {
 *         .conv_mode      = ADC_CONV_MODE_21CYCLE,
 *         .conv_type      = ADC_CONV_TYPE_CONTINUOUS,
 *         .bgclk_div      = 9,
 *         .cont_conv_intv = 10,
 *         .con_data_lt    = 0,
 *         .ana_reg        = 0,
 *         .ulimit_value   = 0xE00,   // flag if result > 3584
 *         .llimit_value   = 0x200,   // flag if result < 512
 *     };
 *
 *     adc_init(ADC_INSTANCE_0);
 *     adc_config(ADC_INSTANCE_0, &cfg);
 *     adc_select_channel(ADC_INSTANCE_0, ADC_CH_2);
 *     adc_register_callback(ADC_INSTANCE_0, adc_event_handler, NULL);
 *     adc_enable_interrupt(ADC_INSTANCE_0,
 *                          ADC_INT_CONV_DONE | ADC_INT_ULIMIT_FAIL | ADC_INT_LLIMIT_FAIL,
 *                          true);
 *     adc_enable(ADC_INSTANCE_0);
 *     adc_start_conversion(ADC_INSTANCE_0);
 *     // conversions are now driven by interrupts via callback
 * }
 * \endcode
 *
 *******************************************************************************/

/*******************************************************************************
 *                              Macro Definitions
 ******************************************************************************/

/** Maximum 12-bit ADC result value */
#define ADC_RESULT_MAX_VALUE             (0xFFFU)

/** Interrupt flag: conversion complete */
#define ADC_INT_CONV_DONE                (1U << 0)
/** Interrupt flag: upper limit exceeded */
#define ADC_INT_ULIMIT_FAIL              (1U << 1)
/** Interrupt flag: lower limit underflow */
#define ADC_INT_LLIMIT_FAIL              (1U << 2)
/** All interrupt flags combined */
#define ADC_INT_ALL                      (ADC_INT_CONV_DONE | ADC_INT_ULIMIT_FAIL | ADC_INT_LLIMIT_FAIL)

/*******************************************************************************
 *                              Enumerations
 ******************************************************************************/

/**
 * \defgroup group_adc_enums Enumerated Types
 * \ingroup  group_adc_driver
 * \{
 * \brief Enumerated types for the ADC driver
 */

/**
 * \brief ADC driver return status codes.
 *
 * Defines return values for all ADC API functions.
 */
typedef enum
{
    ADC_OK                = 0,  /**< Operation completed successfully         */
    ADC_ERROR             = 1,  /**< General unspecified error                */
    ADC_ERROR_BUSY        = 2,  /**< ADC is busy with an ongoing conversion   */
    ADC_ERROR_TIMEOUT     = 3,  /**< Operation timed out                      */
    ADC_ERROR_PARAMETER   = 4,  /**< Invalid parameter provided               */
    ADC_ERROR_NOT_READY   = 5,  /**< ADC not initialized or not enabled       */
    ADC_ERROR_UNSUPPORTED = 6,  /**< Requested feature not supported          */
} adc_status_en;

/**
 * \brief ADC input channel selection.
 *
 * Selects the analog input mux channel to convert.
 * Maps to the SEL field (bits [4:2]) of SAR_ADC_CTRL.
 */
typedef enum
{
    ADC_CH_0 = 0,  /**< ADC input channel 0 */
    ADC_CH_1 = 1,  /**< ADC input channel 1 */
    ADC_CH_2 = 2,  /**< ADC input channel 2 */
    ADC_CH_3 = 3,  /**< ADC input channel 3 */
    ADC_CH_4 = 4,  /**< ADC input channel 4 */
    ADC_CH_5 = 5,  /**< ADC input channel 5 */
    ADC_CH_6 = 6,  /**< ADC input channel 6 */
    ADC_CH_7 = 7,  /**< ADC input channel 7 */
} adc_channel_en;

/**
 * \brief ADC conversion mode — cycle length selection.
 *
 * Selects the number of clock cycles per conversion.
 * Maps to the CONV_MODE field (bits [6:5]) of SAR_ADC_CTRL.
 */
typedef enum
{
    ADC_CONV_MODE_21CYCLE = 0,  /**< 21-cycle conversion (highest accuracy)  */
    ADC_CONV_MODE_20CYCLE = 1,  /**< 20-cycle conversion                     */
    ADC_CONV_MODE_17CYCLE = 2,  /**< 17-cycle fast conversion (bit 6 = 1)    */
} adc_conv_mode_en;

/**
 * \brief ADC conversion type — trigger / sequencer mode.
 *
 * Selects how conversions are triggered and sequenced.
 * Maps to the ADC_CONV_TYPE field (bits [11:10]) of SAR_ADC_CTRL.
 */
typedef enum
{
    ADC_CONV_TYPE_SINGLE     = 0,  /**< Single-shot: one conversion per START_CONV pulse     */
    ADC_CONV_TYPE_CONTINUOUS = 1,  /**< Continuous: conversions repeat at CONT_CONV_INTV rate */
    ADC_CONV_TYPE_WINDOW     = 2,  /**< Window comparison: interrupt when result is out of range */
    ADC_CONV_TYPE_RESERVED   = 3,  /**< Reserved – do not use                                */
} adc_conv_type_en;

/**
 * \brief ADC callback event types.
 *
 * Defines events reported to the application via the registered callback
 * when the ADC driver is used in interrupt-driven mode.
 */
typedef enum
{
    ADC_EVENT_CONV_DONE    = 0,  /**< Conversion completed; result is ready in SAR_ADC_DATA    */
    ADC_EVENT_ULIMIT_FAIL  = 1,  /**< Result exceeded the upper limit threshold (window mode)  */
    ADC_EVENT_LLIMIT_FAIL  = 2,  /**< Result fell below the lower limit threshold (window mode)*/
    ADC_EVENT_ERROR        = 3,  /**< Hardware or driver error                                 */
} adc_event_en;

/** \} group_adc_enums */

/*******************************************************************************
 *                              Type Definitions
 ******************************************************************************/

/**
 * \defgroup group_adc_data_structures Data Structures
 * \ingroup  group_adc_driver
 * \{
 * \brief Data structures for the ADC driver
 */

/**
 * \brief ADC event callback function type.
 *
 * Invoked from interrupt context when an ADC event occurs.
 * The callback must not block or perform lengthy processing.
 *
 * \param id        ADC instance that generated the event.
 * \param event     Event type (see \ref adc_event_en).
 * \param user_data Opaque pointer provided during adc_register_callback().
 */
typedef void (*adc_event_cb_t)(adc_instance_en id, adc_event_en event, void *user_data);

/**
 * \brief ADC configuration structure.
 *
 * Passed to adc_config() to fully configure the SAR ADC block.
 * Fields map directly to the SAR_ADC_CTRL, SAR_ADC_CTRL1,
 * SAR_ADC_DATA_ULIMIT, and SAR_ADC_DATA_LLIMIT registers.
 */
typedef struct
{
    /** Conversion cycle-length mode.
     *  Maps to SAR_ADC_CTRL::CONV_MODE [6:5]. */
    adc_conv_mode_en  conv_mode;

    /** Conversion trigger / sequencer type.
     *  Maps to SAR_ADC_CTRL::ADC_CONV_TYPE [11:10]. */
    adc_conv_type_en  conv_type;

    /** Background clock divider (0–15).
     *  The ADC sampling clock = system_clock / (2 * (bgclk_div + 1)).
     *  Default hardware reset value is 9.
     *  Maps to SAR_ADC_CTRL::BGCLK_DIV. */
    uint8_t           bgclk_div;

    /** Continuous conversion interval in ADC clock cycles (0–255).
     *  Only relevant when conv_type == ADC_CONV_TYPE_CONTINUOUS.
     *  Maps to SAR_ADC_CTRL::CONT_CONV_INTV. */
    uint8_t           cont_conv_intv;

    /** Continuous conversion data latency in ADC clock cycles (0–63).
     *  Maps to SAR_ADC_CTRL::CON_DATA_LT. */
    uint8_t           con_data_lt;

    /** Analog configuration bits for internal ADC calibration/tuning.
     *  Set to 0 for default operation.
     *  Maps to SAR_ADC_CTRL1::ANA_REG (full 32-bit register). */
    uint32_t          ana_reg;

    /** Upper limit threshold for window-mode comparison (12-bit, 0–0xFFF).
     *  A conversion result greater than this value sets DATA_ULIMIT_FAIL.
     *  Set to ADC_RESULT_MAX_VALUE (0xFFF) to disable upper-limit checking.
     *  Maps to SAR_ADC_DATA_ULIMIT::VALUE. */
    uint16_t          ulimit_value;

    /** Lower limit threshold for window-mode comparison (12-bit, 0–0xFFF).
     *  A conversion result less than this value sets DATA_LLIMIT_FAIL.
     *  Set to 0 to disable lower-limit checking.
     *  Maps to SAR_ADC_DATA_LLIMIT::VALUE. */
    uint16_t          llimit_value;
} adc_config_t;

/**
 * \brief ADC BIST configuration structure.
 *
 * Passed to adc_bist_configure() to set up the Built-In Self-Test parameters
 * before calling adc_bist_start().
 *
 * Maps to SAR_ADC_BIST_CTRL::BIST_REF_MIN and ::BIST_REF_MAX.
 */
typedef struct
{
    /** Minimum reference value for BIST sweep (12-bit, 0–0xFFF).
     *  Maps to SAR_ADC_BIST_CTRL::BIST_REF_MIN. */
    uint16_t  ref_min;

    /** Maximum reference value for BIST sweep (12-bit, 0–0xFFF).
     *  Maps to SAR_ADC_BIST_CTRL::BIST_REF_MAX. */
    uint16_t  ref_max;
} adc_bist_config_t;

/** \} group_adc_data_structures */

/*******************************************************************************
 *                             Function Prototypes
 ******************************************************************************/

/**
 * \defgroup group_adc_functions General Functions
 * \ingroup  group_adc_driver
 * \{
 * \brief General functions for the ADC driver
 */

/*******************************************************************************
 *                         Function Name: adc_init
 ****************************************************************************//**
 *
 * Initialize the SAR ADC peripheral for the given instance.
 *
 * Resets the ADC hardware to its default state, enables the peripheral clock,
 * and prepares the driver internal context. This function must be called before
 * any other ADC driver function.
 *
 * \param id
 * ADC instance identifier (see \ref adc_instance_en).
 *
 * \return \ref adc_status_en
 * Status code indicating success or failure.
 *
 * \retval ADC_OK
 * Initialization successful.
 *
 * \retval ADC_ERROR_PARAMETER
 * Invalid instance identifier.
 *
 * \retval ADC_ERROR_BUSY
 * Instance already initialized.
 *
 ******************************************************************************/
INIT_CODE adc_status_en adc_init(adc_instance_en id);

/*******************************************************************************
 *                        Function Name: adc_deinit
 ****************************************************************************//**
 *
 * Deinitialize the SAR ADC peripheral for the given instance.
 *
 * Disables the ADC block, masks all interrupts, gates the peripheral clock,
 * and clears the driver internal context. After this call the instance must
 * be re-initialized with adc_init() before use.
 *
 * \param id
 * ADC instance identifier.
 *
 * \return \ref adc_status_en
 * Status code indicating success or failure.
 *
 * \retval ADC_OK
 * Deinitialization successful.
 *
 * \retval ADC_ERROR_PARAMETER
 * Invalid instance identifier.
 *
 * \retval ADC_ERROR_NOT_READY
 * Instance was not initialized.
 *
 ******************************************************************************/
INIT_CODE adc_status_en adc_deinit(adc_instance_en id);

/*******************************************************************************
 *                         Function Name: adc_config
 ****************************************************************************//**
 *
 * Configure the SAR ADC peripheral.
 *
 * Programs SAR_ADC_CTRL (conversion mode, type, clock divider, continuous
 * interval, data latency), SAR_ADC_CTRL1 (analog tuning register), and the
 * upper and lower limit threshold registers. This function must be called
 * while the ADC block is disabled (before adc_enable()).
 *
 * \param id
 * ADC instance identifier.
 *
 * \param cfg
 * Pointer to an ::adc_config_t structure containing the desired settings.
 * Must not be NULL.
 *
 * \return \ref adc_status_en
 * Status code indicating success or failure.
 *
 * \retval ADC_OK
 * Configuration applied successfully.
 *
 * \retval ADC_ERROR_PARAMETER
 * \c id is invalid or \c cfg is NULL.
 *
 * \retval ADC_ERROR_BUSY
 * ADC block is currently enabled; disable it first.
 *
 * \retval ADC_ERROR_NOT_READY
 * Instance not initialized.
 *
 ******************************************************************************/
adc_status_en adc_config(adc_instance_en id, const adc_config_t *cfg);

/*******************************************************************************
 *                     Function Name: adc_select_channel
 ****************************************************************************//**
 *
 * Select the analog input channel for the next conversion.
 *
 * Sets SAR_ADC_CTRL::SEL and asserts SAR_ADC_CTRL::SEL_EN to route the
 * chosen channel to the ADC input. May be called while the ADC is enabled
 * to switch channels between conversions; the change takes effect from the
 * next triggered conversion.
 *
 * \param id
 * ADC instance identifier.
 *
 * \param channel
 * Input channel to select (see \ref adc_channel_en).
 *
 * \return \ref adc_status_en
 * Status code indicating success or failure.
 *
 * \retval ADC_OK
 * Channel selected successfully.
 *
 * \retval ADC_ERROR_PARAMETER
 * Invalid instance or channel identifier.
 *
 * \retval ADC_ERROR_NOT_READY
 * Instance not initialized.
 *
 ******************************************************************************/
adc_status_en adc_select_channel(adc_instance_en id, adc_channel_en channel);

/*******************************************************************************
 *                    Function Name: adc_enable_interrupt
 ****************************************************************************//**
 *
 * Enable or disable one or more ADC interrupt sources.
 *
 * Controls individual bits in SAR_ADC_INT_EN. Use the \c ADC_INT_* flag
 * macros (or a bitwise OR of them) to select which sources to affect.
 *
 * \param id
 * ADC instance identifier.
 *
 * \param int_flags
 * Bitmask of interrupt sources to configure. Valid flags:
 * - \ref ADC_INT_CONV_DONE   : Conversion-complete interrupt
 * - \ref ADC_INT_ULIMIT_FAIL : Upper-limit exceed interrupt
 * - \ref ADC_INT_LLIMIT_FAIL : Lower-limit underflow interrupt
 * - \ref ADC_INT_ALL         : All of the above
 *
 * \param enable
 * \c true  to enable the selected interrupt sources. \n
 * \c false to disable the selected interrupt sources.
 *
 * \return \ref adc_status_en
 * Status code indicating success or failure.
 *
 * \retval ADC_OK
 * Interrupt enable state updated.
 *
 * \retval ADC_ERROR_PARAMETER
 * Invalid instance or unsupported flag combination.
 *
 * \retval ADC_ERROR_NOT_READY
 * Instance not initialized.
 *
 ******************************************************************************/
adc_status_en adc_enable_interrupt(adc_instance_en id, uint32_t int_flags, bool enable);

/*******************************************************************************
 *                   Function Name: adc_get_interrupt_status
 ****************************************************************************//**
 *
 * Read the current ADC interrupt / status flags.
 *
 * Returns a snapshot of SAR_ADC_STATUS. The caller tests the result against
 * the \c ADC_INT_* flag macros.
 *
 * \param id
 * ADC instance identifier.
 *
 * \param status
 * Pointer to a variable that receives the raw status bitmask. Must not be NULL.
 * Bit positions match the \ref ADC_INT_CONV_DONE, \ref ADC_INT_ULIMIT_FAIL,
 * and \ref ADC_INT_LLIMIT_FAIL flag macros.
 *
 * \return \ref adc_status_en
 * Status code indicating success or failure.
 *
 * \retval ADC_OK
 * Status read successfully; \c *status is valid.
 *
 * \retval ADC_ERROR_PARAMETER
 * Invalid instance or NULL \c status pointer.
 *
 * \retval ADC_ERROR_NOT_READY
 * Instance not initialized.
 *
 ******************************************************************************/
adc_status_en adc_get_interrupt_status(adc_instance_en id, uint32_t *status);

/*******************************************************************************
 *                         Function Name: adc_enable
 ****************************************************************************//**
 *
 * Enable the SAR ADC block.
 *
 * Releases the ADC from power-down by deasserting SAR_ADC_CTRL::PD,
 * asserts SAR_ADC_CTRL::RESET_N to bring the analog core out of reset,
 * and sets SAR_ADC_CTRL::EN_CTRL. The ADC becomes ready to accept
 * conversion triggers after this call.
 *
 * \note Configuration (adc_config(), adc_select_channel()) should be
 * completed before calling adc_enable().
 *
 * \param id
 * ADC instance identifier.
 *
 * \return \ref adc_status_en
 * Status code indicating success or failure.
 *
 * \retval ADC_OK
 * ADC block enabled successfully.
 *
 * \retval ADC_ERROR_PARAMETER
 * Invalid instance identifier.
 *
 * \retval ADC_ERROR_NOT_READY
 * Instance not initialized.
 *
 ******************************************************************************/
adc_status_en adc_enable(adc_instance_en id);

/*******************************************************************************
 *                        Function Name: adc_disable
 ****************************************************************************//**
 *
 * Disable the SAR ADC block.
 *
 * Clears SAR_ADC_CTRL::EN_CTRL and puts the ADC core into power-down
 * (SAR_ADC_CTRL::PD = 1). Any conversion in progress is aborted.
 *
 * \param id
 * ADC instance identifier.
 *
 * \return \ref adc_status_en
 * Status code indicating success or failure.
 *
 * \retval ADC_OK
 * ADC block disabled.
 *
 * \retval ADC_ERROR_PARAMETER
 * Invalid instance identifier.
 *
 * \retval ADC_ERROR_NOT_READY
 * Instance not initialized.
 *
 ******************************************************************************/
adc_status_en adc_disable(adc_instance_en id);

/*******************************************************************************
 *                     Function Name: adc_start_conversion
 ****************************************************************************//**
 *
 * Trigger a new ADC conversion.
 *
 * Writes a pulse to SAR_ADC_CTRL::START_CONV. In single-shot mode this
 * starts one conversion. In continuous or window modes this starts the
 * autonomous conversion sequence; subsequent conversions run automatically
 * until adc_disable() is called.
 *
 * \note adc_enable() must be called before triggering a conversion.
 *
 * \param id
 * ADC instance identifier.
 *
 * \return \ref adc_status_en
 * Status code indicating success or failure.
 *
 * \retval ADC_OK
 * Conversion start triggered.
 *
 * \retval ADC_ERROR_PARAMETER
 * Invalid instance identifier.
 *
 * \retval ADC_ERROR_NOT_READY
 * Instance not initialized or not enabled.
 *
 ******************************************************************************/
adc_status_en adc_start_conversion(adc_instance_en id);

/*******************************************************************************
 *                          Function Name: adc_read
 ****************************************************************************//**
 *
 * Read the result of the most recently completed ADC conversion.
 *
 * Returns the 12-bit value from SAR_ADC_DATA. The result is valid only after
 * CONV_DONE is set in SAR_ADC_STATUS (polled via adc_get_interrupt_status()
 * or signalled through the event callback).
 *
 * \param id
 * ADC instance identifier.
 *
 * \param result
 * Pointer to a variable that receives the 12-bit conversion result (0–4095).
 * Must not be NULL.
 *
 * \return \ref adc_status_en
 * Status code indicating success or failure.
 *
 * \retval ADC_OK
 * Result read successfully; \c *result is valid.
 *
 * \retval ADC_ERROR_TIMEOUT
 * Polling mode timed out waiting for conversion completion.
 *
 * \retval ADC_ERROR_PARAMETER
 * Invalid instance or NULL \c result pointer.
 *
 * \retval ADC_ERROR_NOT_READY
 * Instance not initialized, not enabled, or no conversion has completed yet.
 *
 ******************************************************************************/
adc_status_en adc_read(adc_instance_en id, uint16_t *result);

/*******************************************************************************
 *                    Function Name: adc_register_callback
 ****************************************************************************//**
 *
 * Register a callback for ADC event notification.
 *
 * The registered callback is invoked from the ADC interrupt service routine
 * when any enabled interrupt source fires. Only one callback can be registered
 * per instance; calling this function again replaces the previous registration.
 *
 * Pass \c NULL as \c cb to unregister the current callback.
 *
 * \note
 * The callback is invoked from interrupt context (ISR). It must execute
 * quickly and must not block, sleep, or call any ADC API functions other
 * than adc_read() and adc_get_interrupt_status().
 *
 * \param id
 * ADC instance identifier.
 *
 * \param cb
 * User callback function (::adc_event_cb_t), or NULL to unregister.
 *
 * \param user_data
 * Opaque pointer passed unchanged to the callback on every invocation.
 *
 * \return \ref adc_status_en
 * Status code indicating success or failure.
 *
 * \retval ADC_OK
 * Callback registered (or unregistered) successfully.
 *
 * \retval ADC_ERROR_PARAMETER
 * Invalid instance identifier.
 *
 * \retval ADC_ERROR_NOT_READY
 * Instance not initialized.
 *
 ******************************************************************************/
adc_status_en adc_register_callback(adc_instance_en id, adc_event_cb_t cb, void *user_data);

/*******************************************************************************
 *                     Function Name: adc_bist_configure
 ****************************************************************************//**
 *
 * Configure the SAR ADC Built-In Self-Test parameters.
 *
 * Programs SAR_ADC_BIST_CTRL::BIST_REF_MIN and ::BIST_REF_MAX with the
 * reference bounds used during the BIST sweep. Call this function before
 * adc_bist_start(). BIST mode must be entered while the normal ADC
 * operation is stopped.
 *
 * \param id
 * ADC instance identifier.
 *
 * \param cfg
 * Pointer to an ::adc_bist_config_t structure with the desired BIST
 * reference bounds. Must not be NULL. \c ref_min must be less than \c ref_max.
 *
 * \return \ref adc_status_en
 * Status code indicating success or failure.
 *
 * \retval ADC_OK
 * BIST parameters configured.
 *
 * \retval ADC_ERROR_PARAMETER
 * Invalid instance, NULL pointer, or \c ref_min >= \c ref_max.
 *
 * \retval ADC_ERROR_NOT_READY
 * Instance not initialized.
 *
 ******************************************************************************/
adc_status_en adc_bist_configure(adc_instance_en id, const adc_bist_config_t *cfg);

/*******************************************************************************
 *                       Function Name: adc_bist_start
 ****************************************************************************//**
 *
 * Start the SAR ADC Built-In Self-Test sequence.
 *
 * Sets SAR_ADC_BIST_CTRL::BIST_MODE and asserts SAR_ADC_BIST_CTRL::BIST_START.
 * The BIST runs autonomously; completion is indicated by
 * SAR_ADC_BIST_STS::BIST_DONE. Poll the result with adc_bist_get_status().
 *
 * \note adc_bist_configure() must be called before adc_bist_start().
 *
 * \param id
 * ADC instance identifier.
 *
 * \return \ref adc_status_en
 * Status code indicating success or failure.
 *
 * \retval ADC_OK
 * BIST sequence started.
 *
 * \retval ADC_ERROR_BUSY
 * A BIST is already in progress.
 *
 * \retval ADC_ERROR_PARAMETER
 * Invalid instance identifier.
 *
 * \retval ADC_ERROR_NOT_READY
 * Instance not initialized, BIST not configured, or ADC not enabled.
 *
 ******************************************************************************/
adc_status_en adc_bist_start(adc_instance_en id);

/*******************************************************************************
 *                     Function Name: adc_bist_get_status
 ****************************************************************************//**
 *
 * Poll the result of the SAR ADC Built-In Self-Test.
 *
 * Reads SAR_ADC_BIST_STS and returns the done and fail flags.
 *
 * \param id
 * ADC instance identifier.
 *
 * \param done
 * Pointer to a boolean that receives \c true when the BIST sequence has
 * completed (SAR_ADC_BIST_STS::BIST_DONE = 1). Must not be NULL.
 *
 * \param fail
 * Pointer to a boolean that receives \c true if the BIST detected a
 * failure (SAR_ADC_BIST_STS::BIST_FAIL = 1). Valid only when \c *done
 * is \c true. Must not be NULL.
 *
 * \return \ref adc_status_en
 * Status code indicating success or failure.
 *
 * \retval ADC_OK
 * Status fields populated; inspect \c *done and \c *fail.
 *
 * \retval ADC_ERROR_PARAMETER
 * Invalid instance, or NULL \c done / \c fail pointer.
 *
 * \retval ADC_ERROR_NOT_READY
 * Instance not initialized.
 *
 ******************************************************************************/
adc_status_en adc_bist_get_status(adc_instance_en id, bool *done, bool *fail);

/** \} group_adc_functions */
/** \} group_adc_driver */

#ifdef __cplusplus
}
#endif

#endif /* ADC_DRIVER_H */
