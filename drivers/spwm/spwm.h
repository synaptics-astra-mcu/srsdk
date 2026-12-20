/**
 * \file    spwm.h
 * \version 1.00
 * \brief   SPWM driver interface based on Synaptics SPWM peripheral.
 * \details This header contains the exported definitions, data types, and
 *          function declarations for the SPWM driver. The SPWM driver
 *          provides flexible timer, counter, capture, and PWM generation
 *          capabilities with advanced trigger routing and descriptor-based
 *          command chaining support.
 *
 * Copyright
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

#ifndef SPWM_H_
#define SPWM_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "syna_device.h"
#include "spwm_registers.h"

/*******************************************************************************
*                               Macro definitions
*******************************************************************************/
#define SPWM_TRIG_IN_COUNT    6      /**< Number of trigger inputs: CAP0, COUNT, RELOAD,
                                          STOP, START, CAP1 */
#define SPWM_TRIG_OUT_COUNT   2      /**< Number of trigger outputs: TR_OUT0 and TR_OUT1 */
#define SPWM_SEMA_COUNT       2      /**< Number of semaphore channels: SEMA0 and SEMA1 */

/**< Size of descriptor memory block */
#define DESC_BLOCK_SIZE (SPWM_CONFIG_DESC_MEM_SIZE / SPWM_CONFIG_DESC_INSTANCE_NUM)

/***************************************************************************//**
* \defgroup group_spwm_driver SPWM
* \ingroup api_ref
* \addtogroup group_spwm_driver
* \{
*
* \details
*
* The SPWM block is a highly flexible Timer/Counter/PWM subsystem designed to
* support a wide range of timing, waveform generation, and event-capture use
* cases. Each SPWM instance contains multiple independent groups, where each
* group can be configured to operate in Timer, Counter, Capture, PWM, PWM with
* Dead-Time, PWM with Pseudo-Random modulation, Shift Register, or Quadrature
* Decoder mode.
*
* The driver provides a unified configuration interface while also exposing
* low-level hardware features such as trigger routing, interrupt control,
* semaphores, and descriptor-based command sequencing. This allows both
* straightforward software-driven operation and advanced hardware-automated
* control flows with minimal CPU intervention.
*
* Features:
* - Timer and counter functionality with configurable count direction
* - Capture mode for precise measurement of external signal timing
* - PWM waveform generation with dual compare outputs
* - Dead-time insertion for complementary PWM outputs
* - Pseudo-random PWM generation using LFSR-based modulation
* - Shift Register mode for serial or bitstream output generation
* - Quadrature decoder support for rotary encoder feedback
* - Descriptor engine for autonomous configuration and execution sequencing
* - Flexible trigger input and trigger output routing
* - Interrupt generation for terminal count and compare events
* - Multiple SPWM instances with independent, parallel group operation
* - Hardware semaphore support for cross-group synchronization
*
* \note
* SPWM APIs are divided into two categories:
*
* - **High-level APIs**:
*   Uses a unified configuration structure and group-level control APIs to
*   configure and operate SPWM groups in a safe and consistent manner. This
*   model is intended for most application-level use cases.
*
* - **Low-level APIs**:
*   Provides direct access to triggers, interrupts, semaphores, and descriptor
*   execution for advanced timing control and hardware automation. This model
*   is intended for system-level or performance-critical applications.
*
* \warning
* SPWM groups operate as tightly coupled hardware state machines. Changing
* operating mode, clocking, or output configuration while a group is enabled
* or while a descriptor chain is executing may result in unpredictable output
* behavior. Software should always disable the affected group using
* ::spwm_disable and ensure descriptor execution is complete before
* reconfiguration. Avoid mixing software-driven register updates with
* trigger-based or descriptor-based control on the same group.
*
********************************************************************************
* \section group_spwm_configuration Configuration Considerations
********************************************************************************
* To initialize and operate the SPWM driver:
*
* -# Call ::spwm_init to initialize the SPWM instance and internal driver state.
* -# Configure the required clock divider using ::spwm_clkdiv_config.
* -# Enable the clock divider using ::spwm_clkdiv_enable.
* -# Populate a ::spwm_config_t structure according to the selected operating
*    mode and application requirements.
* -# Apply the configuration to a specific SPWM group using ::spwm_configure.
* -# Optionally configure trigger inputs using ::spwm_set_trig_in or
*    ::spwm_set_trig_in_all.
* -# Optionally configure trigger outputs using ::spwm_set_trig_out and
*    semaphore routing using ::spwm_set_sema_sel.
* -# Enable required interrupts using ::spwm_enable_interrupt or register
*    callbacks using ::spwm_register_callback.
* -# Enable the SPWM group using ::spwm_enable to start operation.
* -# Control execution using software triggers (::spwm_trigger), hardware
*    triggers, or descriptor-based execution.
* -# Disable the group using ::spwm_disable before modifying configuration
*    or changing operating mode.
*
* For advanced use cases, descriptor chains can be created and executed using
* the ::spwm_dsc_chain_* APIs to automate configuration updates, synchronize
* multiple SPWM groups, and minimize CPU involvement.
*
********************************************************************************
* \subsubsection spwm_init
* Initializes the SPWM hardware block and internal driver state for the selected
* SPWM instance. This function must be called once before configuring clocks,
* groups, interrupts, or descriptors.
*
* \snippet snippets/spwm_snippet.c SPWM_INIT
*
* \subsubsection spwm_deinit
* Deinitializes the SPWM instance and releases all associated hardware resources.
* All SPWM groups are disabled and the block is returned to a reset-safe state.
*
* \snippet snippets/spwm_snippet.c SPWM_DEINIT
*
* \subsubsection spwm_configure_clock
* Configures and enables a clock divider for SPWM operation. The divider output
* can be shared across multiple SPWM groups and determines the base timing
* resolution for timer, capture, and PWM modes.
*
* \snippet snippets/spwm_snippet.c SPWM_CONFIGURE_CLOCK
*
* \subsubsection spwm_set_clkdiv
* Selects the clock divider source for a specific SPWM group. Each group can
* independently select a divider based on its required timing or PWM frequency.
*
* \snippet snippets/spwm_snippet.c SPWM_SET_CLKDIV
*
* \subsubsection spwm_configure
* Applies a unified configuration to an SPWM group using ::spwm_config_t.
*
* This API supports all SPWM operating modes, including:
* - Timer and counter modes
* - Capture modes
* - PWM and PWM with dead-time
* - Pseudo-random PWM
*
* The configuration programs counter behavior, period and compare values,
* trigger routing, output control, and all mode-specific parameters in a
* single atomic operation.
*
* \snippet snippets/spwm_snippet.c SPWM_CONFIGURE
*
* \subsubsection spwm_configure_interrupts
* Configures interrupt handling for an SPWM group. This includes registering an
* instance-level ISR callback, clearing pending interrupt state, and enabling
* selected interrupt sources such as terminal count, compare match, or capture
* events.
*
* \snippet snippets/spwm_snippet.c SPWM_CONFIGURE_INTERRUPTS
*
* \subsubsection spwm_enable
* Enables an SPWM group and starts hardware operation based on the configured
* mode. Depending on configuration, this may start a timer, PWM generator,
* capture engine, or descriptor-controlled sequence.
*
* \snippet snippets/spwm_snippet.c SPWM_ENABLE
*
* \subsubsection spwm_disable
* Disables an SPWM group and halts all activity. Output signals transition to the
* configured disable state and counters are stopped.
*
* \snippet snippets/spwm_snippet.c SPWM_DISABLE
*
* \subsubsection spwm_descriptor_chaining
* Supports descriptor-based command chaining for autonomous SPWM operation.
*
* The SPWM descriptor engine enables hardware-driven sequencing of configuration
* updates and synchronization events without CPU intervention. Descriptor chains
* are commonly used for PWM ramping, burst generation, synchronized updates,
* and deterministic timing control across one or more SPWM groups.
*
* A typical descriptor workflow includes:
* - Allocating descriptor SRAM
* - Creating and initializing a descriptor chain
* - Appending configuration (CFG) descriptors
* - Starting execution on a descriptor instance
* - Cleaning up descriptor resources after completion
*
* \snippet snippets/spwm_snippet.c SPWM_DESCRIPTOR_ALLOC
* \snippet snippets/spwm_snippet.c SPWM_DESCRIPTOR_CREATE_CHAIN
* \snippet snippets/spwm_snippet.c SPWM_DESCRIPTOR_ADD_CFG
* \snippet snippets/spwm_snippet.c SPWM_DESCRIPTOR_START
* \snippet snippets/spwm_snippet.c SPWM_DESCRIPTOR_CLEANUP
********************************************************************************

********************************************************************************
*
* \defgroup group_spwm_enums Enumerated Types
* \brief Enumerated types for SPWM driver
*
* \defgroup group_spwm_data_structures Data Structures
* \brief Data structures for the SPWM driver.
*
* \defgroup group_spwm_functions Functions
* \brief Functions for the SPWM driver.
*
* \}
*******************************************************************************/

/*******************************************************************************
*                               Enumerated Types
*******************************************************************************/

/**
 * \addtogroup group_spwm_enums
 * \{
 */

/**
 * \brief SPWM return status codes.
 *
 * This enumeration defines various return and error codes used by
 * the SPWM driver to indicate operation success, failure, and specific error conditions.
 */
typedef enum {
    SPWM_OK = 0,                 /**< Operation successful */
    SPWM_ERROR,                  /**< Generic error */
    SPWM_ERROR_PARAMETER,        /**< Invalid parameter */
    SPWM_ERROR_UNSUPPORTED,      /**< Unsupported mode or feature */
    SPWM_ERROR_BUSY,             /**< Operation in progress */
    SPWM_ERROR_TIMEOUT,          /**< Timeout waiting for hardware */
    SPWM_ERROR_NOT_INITIALIZED   /**< Driver not initialized */
} spwm_status_en;

/**
 * \brief SPWM operating mode selection.
 *
 * This enumeration defines the various operational modes supported by the SPWM
 * hardware. Each mode configures the counter behavior and output generation differently.
 */
typedef enum {
    SPWM_MODE_TIMER = 0,  /**< Basic timer mode */
    SPWM_MODE_RESERVED1,  /**< Reserved value. Must not be selected by software. */
    SPWM_MODE_CAPTURE,    /**< Capture mode for input signal timing */
    SPWM_MODE_QUAD,       /**< Quadrature decoder mode for encoders */
    SPWM_MODE_PWM,        /**< Standard PWM mode */
    SPWM_MODE_PWM_DT,     /**< PWM mode with Dead-Time insertion */
    SPWM_MODE_PWM_PR,     /**< PWM mode with Pseudo-Random frequency */
    SPWM_MODE_SR          /**< Shift Register mode */
} spwm_mode_en;

/**
 * \brief Counting direction modes.
 *
 * This enumeration defines the direction in which the counter increments
 * or decrements during operation.
 */
typedef enum {
    SPWM_COUNT_UP = 0,    /**< Counter increments (up-counting) */
    SPWM_COUNT_DOWN,      /**< Counter decrements (down-counting) */
    SPWM_COUNT_UPDOWN1,   /**< Counter alternates between up and down (Type 1) */
    SPWM_COUNT_UPDOWN2    /**< Counter alternates between up and down (Type 2) */
} spwm_count_mode_en;

/**
 * \brief Quadrature decoder modes.
 *
 * This enumeration defines the range and capture/compare behavior when
 * operating in quadrature decoder mode.
 */
typedef enum {
    SPWM_QUAD_MODE_RANGE0 = 0,     /**< Range 0 mode */
    SPWM_QUAD_MODE_RANGE0_CMP,     /**< Range 0 with compare */
    SPWM_QUAD_MODE_RANGE1_CAPT,    /**< Range 1 with capture */
    SPWM_QUAD_MODE_RANGE1_CMP,     /**< Range 1 with compare */
    SPWM_QUAD_MODE_RANGE1_NUM      /**< Number of quadrature modes */
} spwm_quad_mode_en;

/**
 * \brief Quadrature encoding modes.
 *
 * This enumeration defines how the quadrature encoder input signals are
 * interpreted to generate count increments.
 */
typedef enum {
    SPWM_QUAD_ENC_X1 = 0,      /**< Single edge (X1 encoding) */
    SPWM_QUAD_ENC_X2,          /**< Double edge (X2 encoding) */
    SPWM_QUAD_ENC_X4,          /**< Quad edge (X4 encoding) */
    SPWM_QUAD_ENC_UP_DOWN,     /**< Up/Down encoding */
    SPWM_QUAD_ENC_NUM          /**< Number of encoding modes */
} spwm_quad_encoding_en;

/**
 * \brief Prescaler division values.
 *
 * This enumeration defines the clock prescaler values that divide the input
 * clock to the SPWM counter.
 */
typedef enum {
    SPWM_PRESCALE_DIV1 = 0,    /**< Divide by 1 (no prescaling) */
    SPWM_PRESCALE_DIV2,        /**< Divide by 2 */
    SPWM_PRESCALE_DIV4,        /**< Divide by 4 */
    SPWM_PRESCALE_DIV8,        /**< Divide by 8 */
    SPWM_PRESCALE_DIV16,       /**< Divide by 16 */
    SPWM_PRESCALE_DIV32,       /**< Divide by 32 */
    SPWM_PRESCALE_DIV64,       /**< Divide by 64 */
    SPWM_PRESCALE_DIV128       /**< Divide by 128 */
} spwm_prescale_en;

/**
 * \brief Input trigger identifiers.
 *
 * This enumeration defines the available trigger input events that can
 * control SPWM operation.
 */
typedef enum {
    SPWM_TRIG_CAPTURE0 = 0,     /**< Capture 0 input trigger */
    SPWM_TRIG_COUNT,            /**< Count trigger input */
    SPWM_TRIG_RELOAD,           /**< Reload trigger input */
    SPWM_TRIG_STOP,             /**< Stop trigger input */
    SPWM_TRIG_START,            /**< Start trigger input */
    SPWM_TRIG_CAPTURE1          /**< Capture 1 input trigger */
} spwm_trigger_en;

/**
 * \brief Trigger input source selection.
 *
 * This enumeration defines all available sources that can be routed to
 * trigger inputs, including constants, sensor hub captures, loopback signals,
 * and group triggers.
 */
typedef enum {
    SPWM_TRIN_0 = 0,            /**< Constant logic 0 */
    SPWM_TRIN_1,                /**< Constant logic 1 */
    /* Sensor hub / other internal trigger sources */
    SPWM_TRIN_SM_CAP0,          /**< Sensor hub capture 0 */
    SPWM_TRIN_SM_CAP1,          /**< Sensor hub capture 1 */
    SPWM_TRIN_SM_CAP2,          /**< Sensor hub capture 2 */
    SPWM_TRIN_SM_CAP3,          /**< Sensor hub capture 3 */
    SPWM_TRIN_SM_CAP4,          /**< Sensor hub capture 4 */
    SPWM_TRIN_SM_CAP5,          /**< Sensor hub capture 5 */
    SPWM_TRIN_SM_CAP6,          /**< Sensor hub capture 6 */
    SPWM_TRIN_SM_CAP7,          /**< Sensor hub capture 7 */
    SPWM_TRIN_SM_CAP8,          /**< Sensor hub capture 8 */
    SPWM_TRIN_SM_CAP9,          /**< Sensor hub capture 9 */
    SPWM_TRIN_SM_CAP10,         /**< Sensor hub capture 10 */
    SPWM_TRIN_SM_CAP11,         /**< Sensor hub capture 11 */
    /* Loopback from SPWM trigger outputs (TROUT) */
    SPWM_TRIN_TROUT0_0,         /**< Trigger output 0 from group 0 */
    SPWM_TRIN_TROUT0_1,         /**< Trigger output 1 from group 0 */
    SPWM_TRIN_TROUT1_0,         /**< Trigger output 0 from group 1 */
    SPWM_TRIN_TROUT1_1,         /**< Trigger output 1 from group 1 */
    SPWM_TRIN_TROUT2_0,         /**< Trigger output 0 from group 2 */
    SPWM_TRIN_TROUT2_1,         /**< Trigger output 1 from group 2 */
    SPWM_TRIN_TROUT3_0,         /**< Trigger output 0 from group 3 */
    SPWM_TRIN_TROUT3_1,         /**< Trigger output 1 from group 3 */
    SPWM_TRIN_TROUT4_0,         /**< Trigger output 0 from group 4 */
    SPWM_TRIN_TROUT4_1,         /**< Trigger output 1 from group 4 */
    SPWM_TRIN_TROUT5_0,         /**< Trigger output 0 from group 5 */
    SPWM_TRIN_TROUT5_1,         /**< Trigger output 1 from group 5 */
    SPWM_TRIN_TROUT6_0,         /**< Trigger output 0 from group 6 */
    SPWM_TRIN_TROUT6_1,         /**< Trigger output 1 from group 6 */
    SPWM_TRIN_TROUT7_0,         /**< Trigger output 0 from group 7 */
    SPWM_TRIN_TROUT7_1,         /**< Trigger output 1 from group 7 */
    SPWM_TRIN_TROUT8_0,         /**< Trigger output 0 from group 8 */
    SPWM_TRIN_TROUT8_1,         /**< Trigger output 1 from group 8 */
    SPWM_TRIN_TROUT9_0,         /**< Trigger output 0 from group 9 */
    SPWM_TRIN_TROUT9_1,         /**< Trigger output 1 from group 9 */
    SPWM_TRIN_TROUT10_0,        /**< Trigger output 0 from group 10 */
    SPWM_TRIN_TROUT10_1,        /**< Trigger output 1 from group 10 */
    SPWM_TRIN_TROUT11_0,        /**< Trigger output 0 from group 11 */
    SPWM_TRIN_TROUT11_1,        /**< Trigger output 1 from group 11 */
    /* Group command triggers from GRP_TR_CMD */
    SPWM_TRIN_CNT_GRP_0 = (256 - SPWM_CONFIG_GROUP_TRIGGER_NUM), /**< Counter group trigger 0 */
    SPWM_TRIN_CNT_GRP_1,        /**< Counter group trigger 1 */
    SPWM_TRIN_CNT_GRP_2,        /**< Counter group trigger 2 */
    SPWM_TRIN_CNT_GRP_3,        /**< Counter group trigger 3 */
    SPWM_TRIN_CNT_GRP_4,        /**< Counter group trigger 4 */
    SPWM_TRIN_CNT_GRP_5,        /**< Counter group trigger 5 */
    SPWM_TRIN_CNT_GRP_6,        /**< Counter group trigger 6 */
    SPWM_TRIN_CNT_GRP_7,        /**< Counter group trigger 7 */
    SPWM_TRIN_NUM               /**< Number of trigger input sources */
} spwm_trigger_src_en;

/**
 * \brief Trigger edge selection.
 *
 * This enumeration defines the edge detection modes for trigger inputs.
 */
typedef enum {
    SPWM_TR_RISING_EDGE = 0,   /**< Trigger on rising edge */
    SPWM_TR_FALLING_EDGE,      /**< Trigger on falling edge */
    SPWM_TR_ANY_EDGE,          /**< Trigger on both edges */
    SPWM_TR_NO_EDGE_DET,       /**< Edge detection disabled */
} spwm_trigger_edge_sel_en;

/**
 * \brief Output trigger event sources.
 *
 * This enumeration defines the internal events that can generate trigger
 * output signals.
 */
typedef enum {
    SPWM_TR_OUT_OVERFLOW = 0,  /**< Generate trigger on counter overflow */
    SPWM_TR_OUT_UNDERFLOW,     /**< Generate trigger on counter underflow */
    SPWM_TR_OUT_TC,            /**< Generate trigger on terminal count */
    SPWM_TR_OUT_CC0_MATCH,     /**< Generate trigger on CC0 match */
    SPWM_TR_OUT_CC1_MATCH,     /**< Generate trigger on CC1 match */
    SPWM_TR_OUT_LINE_OUT,      /**< Reflect line output state */
    SPWM_TR_OUT_RESERVED6,     /**< Reserved (not used) */
    SPWM_TR_OUT_DISABLED,      /**< Trigger output disabled */
} spwm_trigger_out_en;

/**
 * \brief Interrupt types.
 *
 * This enumeration defines the available interrupt sources for SPWM groups.
 */
typedef enum {
    SPWM_INTR_TC = 0,           /**< Terminal count interrupt */
    SPWM_INTR_CC0_MATCH,        /**< CC0 compare match interrupt */
    SPWM_INTR_CC1_MATCH,        /**< CC1 compare match interrupt */
} spwm_intr_en;

/**
 * \brief PWM control modes for compare/overflow/underflow behavior.
 *
 * This enumeration defines the output actions taken when specific counter
 * events occur (compare match, overflow, underflow).
 */
typedef enum {
    SPWM_CTRL_SET = 0,          /**< Force output high */
    SPWM_CTRL_CLEAR,            /**< Force output low */
    SPWM_CTRL_INVERT,           /**< Toggle output state */
    SPWM_CTRL_NO_CHANGE         /**< Keep output unchanged */
} spwm_pwm_ctrl_mode_en;

/**
 * \brief PWM disable output modes.
 *
 * This enumeration defines the output state when the PWM is disabled.
 */
typedef enum {
    SPWM_DISABLE_Z = 0,         /**< Drive High-Z (tri-state) */
    SPWM_DISABLE_RETAIN,        /**< Retain last output state */
    SPWM_DISABLE_LOW,           /**< Drive output low */
    SPWM_DISABLE_HIGH           /**< Drive output high */
} spwm_disable_mode_en;

/**
 * \brief SPWM I/O pin identifiers.
 *
 * This enumeration defines the available PWM output and capture input pins.
 */
typedef enum {
    SPWM_PWM_OUT_0,    /**< PWM output pin 0 */
    SPWM_PWM_OUT_1,    /**< PWM output pin 1 */
    SPWM_PWM_OUT_2,    /**< PWM output pin 2 */
    SPWM_PWM_OUT_3,    /**< PWM output pin 3 */
    SPWM_PWM_OUT_4,    /**< PWM output pin 4 */
    SPWM_PWM_OUT_5,    /**< PWM output pin 5 */
    SPWM_PWM_OUT_6,    /**< PWM output pin 6 */
    SPWM_PWM_OUT_7,    /**< PWM output pin 7 */
    SPWM_PWM_OUT_8,    /**< PWM output pin 8 */
    SPWM_PWM_OUT_9,    /**< PWM output pin 9 */
    SPWM_PWM_OUT_10,   /**< PWM output pin 10 */
    SPWM_PWM_OUT_11,   /**< PWM output pin 11 */
    SPWM_CAP_IN_0,     /**< Capture input pin 0 */
    SPWM_CAP_IN_1,     /**< Capture input pin 1 */
    SPWM_CAP_IN_2,     /**< Capture input pin 2 */
    SPWM_IO_PIN_MAX,   /**< Number of I/O pins */
} spwm_io_pin_en;

/**
 * \brief PWM control event types.
 *
 * This enumeration defines the types of PWM control events.
 */
typedef enum {
    SPWM_PWM_CTRL_CC0_MATCH,   /**< CC0 compare match event */
    SPWM_PWM_CTRL_OVERFLOW,    /**< Counter overflow event */
    SPWM_PWM_CTRL_UNDERFLOW,   /**< Counter underflow event */
    SPWM_PWM_CTRL_CC1_MATCH,   /**< CC1 compare match event */
    SPWM_PWM_CTRL_NUM,         /**< Number of PWM control events */
} spwm_pwm_ctrl_en;

/**
 * \brief PWM line output source selection.
 *
 * This enumeration defines the sources that can drive PWM output lines.
 */
typedef enum {
    SPWM_LINE_SRC_L,       /**< Drive line low */
    SPWM_LINE_SRC_H,       /**< Drive line high */
    SPWM_LINE_SRC_PWM,     /**< Use PWM signal */
    SPWM_LINE_SRC_INV,     /**< Use inverted PWM signal */
    SPWM_LINE_SRC_Z,       /**< High impedance (tri-state) */
    SPWM_LINE_SRC_NUM,     /**< Number of line sources */
} spwm_line_src_en;

/**
 * \brief SPWM descriptor status codes.
 *
 * This enumeration defines status codes returned by descriptor engine APIs.
 */
typedef enum
{
    SPWM_DSC_OK,                 /**< Operation succeeded */
    SPWM_DSC_ERROR_RANGE,        /**< Parameter out of valid range */
    SPWM_DSC_ERROR_NOSPACE,      /**< Not enough descriptor SRAM space */
    SPWM_DSC_ERROR_BUSY,         /**< Descriptor instance is busy */
    SPWM_DSC_ERROR_NULL,         /**< NULL pointer passed as parameter */
    SPWM_DSC_ERROR_INVALID       /**< Invalid parameter or unsupported usage */
} spwm_dsc_status_en;

/**
 * \brief Descriptor synchronization operations.
 *
 * This enumeration defines synchronization operations for SYN descriptors
 * acting on semaphores.
 */
typedef enum
{
    SPWM_DSC_SYN_WAIT_ALL,       /**< Wait until all selected semaphores are set */
    SPWM_DSC_SYN_WAIT_ANY,       /**< Wait until any selected semaphore is set */
    SPWM_DSC_SYN_SET,            /**< Set all selected semaphores */
    SPWM_DSC_SYN_CLEAR           /**< Wait and clear all selected semaphores */
} spwm_dsc_syn_op_en;

/**
 * \brief Descriptor register identifiers.
 *
 * This enumeration defines symbolic register IDs for use with CFG descriptors.
 */
typedef enum {
    SPWM_DSC_REG_CTRL = 0,          /** Ctrl register */
    SPWM_DSC_REG_CC0,               /**< CC0 compare register */
    SPWM_DSC_REG_CC1,               /**< CC1 compare register */
    SPWM_DSC_REG_PERIOD,            /**< Period register */
    SPWM_DSC_REG_CC0_BUFF,          /**< CC0 buffer register */
    SPWM_DSC_REG_CC1_BUFF,          /**< CC1 buffer register */
    SPWM_DSC_REG_PERIOD_BUFF,       /**< Period buffer register */
    SPWM_DSC_REG_LINE_SEL,          /**< Line select register */
    SPWM_DSC_REG_LINE_SEL_BUFF,     /**< Line select buffer register */
    SPWM_DSC_REG_TR_CMD,            /**< Trigger command register */
    SPWM_DSC_REG_INTR_STA,          /**< Interrupt status register */
} spwm_dsc_reg_id_en;

/**
* \} group_spwm_enums
*/

/*******************************************************************************
*                            Type Definitions
*******************************************************************************/

/**
 * \addtogroup group_spwm_data_structures
 * \{
 */

/**
 * \brief ISR callback function type for SPWM group interrupts.
 *
 * This type defines a function pointer used for event-driven SPWM interrupt handling.
 *
 * \param id  SPWM instance identifier (see \ref spwm_instance_en)
 * \param irq_mask  Bitmask of latched interrupt sources
 * \param user_ctx  Opaque pointer provided at registration time
 */
typedef void (*spwm_isr_cb_t)(spwm_instance_en id, uint32_t irq_mask, void *user_ctx);

/**
 * \brief ISR callback function type for descriptor interrupts.
 *
 * This type defines a function pointer used for descriptor completion events.
 *
 * \param id  SPWM instance identifier
 * \param desc_id  Descriptor instance that completed
 * \param param  User-defined context pointer
 */
typedef void (*spwm_desc_isr_cb_t)(spwm_instance_en id, uint8_t desc_id, void *param);

/**
 * \brief SPWM descriptor chain handle.
 *
 * Opaque handle representing a contiguous sequence of descriptors stored in
 * descriptor SRAM associated with a specific SPWM instance. The user initializes
 * a chain with ::spwm_dsc_chain_init and then appends descriptors using the
 * ::spwm_dsc_chain_add_* APIs.
 */
typedef struct spwm_dsc_chain spwm_dsc_chain_t;

/**
 * \brief Input trigger configuration structure.
 *
 * This structure defines the configuration for a single trigger input,
 * including source selection, edge detection, and inversion.
 */
typedef struct {
    spwm_trigger_src_en       src;    /**< Trigger line source selector */
    spwm_trigger_edge_sel_en  edge;   /**< Edge qualification mode */
    bool                      invert; /**< Invert input signal after edge detection */
} spwm_trigger_in_cfg_t;

/**
 * \brief Timer/Counter mode configuration.
 *
 * This structure defines configuration specific to Timer/Counter mode operation.
 */
typedef struct {
    bool auto_reload_cc0;     /**< Auto-load CC0 from buffer on match */
    bool auto_reload_cc1;     /**< Auto-load CC1 from buffer on match */
} spwm_timer_cfg_t;

/**
 * \brief Quadrature decoder configuration.
 *
 * This structure defines configuration specific to quadrature decoder mode,
 * including phase input routing and encoding type.
 */
typedef struct {
    bool                   auto_reload_cc0;     /**< Auto-load CC0 from buffer */
    bool                   auto_reload_cc1;     /**< Auto-load CC1 from buffer */
    bool                   auto_reload_period;  /**< Auto-load PERIOD from buffer */
    spwm_trigger_in_cfg_t  trig_a;              /**< Phase A input configuration */
    spwm_trigger_in_cfg_t  trig_b;              /**< Phase B input configuration */
    spwm_trigger_in_cfg_t  trig_idx;            /**< Index input configuration (optional) */
    spwm_quad_mode_en      quad_mode;           /**< Quadrature operation mode */
    spwm_quad_encoding_en  encoding;            /**< Encoding type (X1, X2, X4, etc.) */
} spwm_quad_cfg_t;

/**
 * \brief PWM mode configuration.
 *
 * This structure defines configuration specific to standard PWM mode operation,
 * including compare actions, kill modes, and output control.
 */
typedef struct {
    bool                   auto_reload_cc0;      /**< Auto-load CC0 from buffer */
    bool                   auto_reload_cc1;      /**< Auto-load CC1 from buffer */
    bool                   auto_reload_period;   /**< Auto-load PERIOD from buffer */
    bool                   auto_reload_line_sel; /**< Auto-load line select from buffer */
    bool                   cc0_match_up_en;      /**< Enable CC0 action on up-count */
    bool                   cc1_match_up_en;      /**< Enable CC1 action on up-count */
    bool                   cc0_match_down_en;    /**< Enable CC0 action on down-count */
    bool                   cc1_match_down_en;    /**< Enable CC1 action on down-count */
    bool                   pwm_imm_kill;         /**< Enable immediate kill mode */
    bool                   pwm_stop_on_kill;     /**< Stop counter on kill signal */
    bool                   pwm_sync_kill;        /**< Synchronize kill with clock edge */
    spwm_disable_mode_en   disable_mode;         /**< Output behavior when disabled */
    spwm_pwm_ctrl_mode_en  cc0_match_mode;       /**< Action on CC0 match */
    spwm_pwm_ctrl_mode_en  overflow_mode;        /**< Action on overflow */
    spwm_pwm_ctrl_mode_en  underflow_mode;       /**< Action on underflow */
    spwm_pwm_ctrl_mode_en  cc1_match_mode;       /**< Action on CC1 match */
    uint32_t               line_sel;             /**< Output line routing configuration */
    uint32_t               line_sel_buff;        /**< Buffered output line routing */
} spwm_pwm_cfg_t;

/**
 * \brief PWM with Dead-Time configuration.
 *
 * This structure defines configuration for PWM mode with dead-time insertion
 * on complementary outputs.
 */
typedef struct {
    spwm_pwm_cfg_t        pwm;            /**< Base PWM configuration */
    uint16_t              deadtime;       /**< Dead-time for main output (clock cycles) */
    uint16_t              compl_deadtime; /**< Dead-time for complementary output (clock cycles) */
} spwm_pwmdt_cfg_t;

/**
 * \brief PWM with Pseudo-Random configuration.
 *
 * This structure defines configuration for pseudo-random PWM mode.
 * This stores the seed and tap values required to configure
 * the Linear Feedback Shift Register (LFSR) used in pseudo-random PWM generation.
 */
typedef struct {
    spwm_pwm_cfg_t pwm;     /**< Base PWM configuration */
    uint16_t lfsr_seed;     /**< Initial seed value for the LFSR */
    uint16_t lfsr_tap;      /**< Tap position used for feedback polynomial */
} spwm_pwmpr_cfg_t;

/**
 * \brief Shift Register configuration.
 *
 * This structure defines configuration specific to Shift Register mode.
 */
typedef struct {
    uint8_t auto_reload_cc0;   /**< Auto-load CC0 from buffer */
    uint8_t auto_reload_cc1;   /**< Auto-load CC1 from buffer */
} spwm_sr_cfg_t;

/**
 * \brief Unified SPWM configuration structure.
 *
 * This structure contains all parameters needed to configure an SPWM group,
 * including common resources and mode-specific fields accessed via the cfg union.
 */
typedef struct {
    uint32_t               cc0;                /**< Compare channel 0 value */
    uint32_t               cc0_buff;           /**< Compare channel 0 buffered value */
    uint32_t               cc1;                /**< Compare channel 1 value */
    uint32_t               cc1_buff;           /**< Compare channel 1 buffered value */
    int                    clkdiv_sel;         /**< Clock divider selector */
    uint32_t               period;             /**< Counter period value */
    uint32_t               counter;            /**< Initial counter value */
    uint32_t               period_buff;        /**< Buffered period value */
    spwm_count_mode_en     count_mode;         /**< Counter direction mode */
    /**< Trigger input configurations (CAP0, COUNT, RELOAD, STOP, START, CAP1) */
    spwm_trigger_in_cfg_t  trig_in[SPWM_TRIG_IN_COUNT];
    /**< Trigger output event selections (OUT0, OUT1) */
    spwm_trigger_out_en    trig_out[SPWM_TRIG_OUT_COUNT];
    /**< Semaphore trigger selections (SEMA0, SEMA1) */
    spwm_trigger_out_en    sema[SPWM_SEMA_COUNT];
    spwm_mode_en           mode;               /**< Operating mode */
    bool                   one_shot;           /**< One-shot operation enable */
    spwm_prescale_en       prescale;           /**< Clock prescaler value */
    union {
        spwm_timer_cfg_t   timer;              /**< Timer/Counter mode fields */
        spwm_pwm_cfg_t     pwm;                /**< PWM mode fields */
        spwm_pwmdt_cfg_t   pwmdt;              /**< PWM with Dead-Time fields */
        spwm_quad_cfg_t    quad;               /**< Quadrature decoder fields */
        spwm_pwmpr_cfg_t   pwmpr;              /**< Pseudo-Random PWM fields */
        spwm_sr_cfg_t      sr;                 /**< Shift Register fields */
    } cfg;                                     /**< Mode-specific configuration union */
} spwm_config_t;

/**
 * \brief Descriptor chain execution status.
 *
 * This structure reports the current state of a descriptor instance
 * running a descriptor chain.
 */
typedef struct
{
    bool running;       /**< true if descriptor instance is currently executing */
    bool done;          /**< true if execution completed and done status is latched */
    bool error;         /**< true if an error was detected during execution */
    bool irq_enabled;   /**< true if descriptor instance interrupt is enabled */
    bool irq_pending;   /**< true if descriptor instance interrupt is pending */
} spwm_dsc_chain_status_t;

/**
* \} group_spwm_data_structures
*/

/*******************************************************************************
*                          Function Prototypes
*******************************************************************************/

/**
* \addtogroup group_spwm_functions
* \{
*/

/*******************************************************************************
* Function Name: spwm_init
****************************************************************************//**
 *
 * Initializes the SPWM instance and low-level resources.
 *
 * This function configures the hardware base address, resets registers to a
 * known safe state, and prepares the instance for subsequent configuration.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_init(spwm_instance_en id);

/*******************************************************************************
* Function Name: spwm_deinit
****************************************************************************//**
 *
 * Deinitializes the SPWM instance and releases resources.
 *
 * Stops the counter, disables interrupts, and returns the block to reset state.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_deinit(spwm_instance_en id);

/*******************************************************************************
* Function Name: spwm_enable
****************************************************************************//**
 *
 * Enables the SPWM group.
 *
 * This function enables the specified SPWM group within a given SPWM instance
 * by setting the ENABLED bit in the group control register.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to enable.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_enable(spwm_instance_en id, uint8_t group_id);

/*******************************************************************************
* Function Name: spwm_disable
****************************************************************************//**
 *
 * Disables the SPWM group.
 *
 * This function disables the specified SPWM group by clearing the ENABLED bit
 * in the group control register. Typically used when stopping output from a SPWM group.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to disable.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_disable(spwm_instance_en id, uint8_t group_id);

/*******************************************************************************
* Function Name: spwm_clkdiv_config
****************************************************************************//**
 *
 * Configures the integer and fractional dividers for an SPWM clock divider.
 *
 * This function programs the INT_DIV and FRA_DIV fields of the selected SPWM
 * clock divider. The divider must be disabled prior to calling this function.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param clkdiv_id
 * Clock divider index.
 *
 * \param int_div
 * Integer divider value (must be >= 1).
 *
 * \param fra_div
 * Fractional divider value.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_clkdiv_config(spwm_instance_en id, uint8_t clkdiv_id,
                                  uint32_t int_div, uint32_t fra_div);

/*******************************************************************************
* Function Name: spwm_clkdiv_enable
****************************************************************************//**
 *
 * Enables or disables a specific SPWM clock divider.
 *
 * This function issues the DIV_CMD sequence to enable or disable the selected
 * clock divider. When enabling, both divider selection and phase-alignment
 * selection are written before asserting ENABLE.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param clkdiv_id
 * Clock divider index.
 *
 * \param enable
 * true to enable, false to disable.
 *
 * \param phase_align_sel
 * Divider ID to phase-align with when enabling.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_clkdiv_enable(spwm_instance_en id, uint8_t clkdiv_id,
                                  bool enable, uint8_t phase_align_sel);

/*******************************************************************************
* Function Name: spwm_otrigclk_config
****************************************************************************//**
 *
 * Selects the output-trigger clock divider for the SPWM block.
 *
 * This function configures the OTRIGCLK clock source by selecting which clock
 * divider output is routed to the SPWM trigger-clock domain.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param clkdiv_id
 * Clock divider index to route as the trigger clock.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_otrigclk_config(spwm_instance_en id, uint8_t clkdiv_id);

/*******************************************************************************
* Function Name: spwm_configure
****************************************************************************//**
 *
 * Applies unified configuration to the SPWM instance for a specific group.
 *
 * This function programs all configuration parameters for the selected SPWM group,
 * including mode, clock divider, compare values, period, trigger routing, and
 * mode-specific settings.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to configure.
 *
 * \param config
 * Pointer to populated \ref spwm_config_t structure.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_configure(spwm_instance_en id, uint8_t group_id,
                              const spwm_config_t *config);

/*******************************************************************************
* Function Name: spwm_trigger
****************************************************************************//**
 *
 * Issues a single trigger pulse to a specific SPWM group.
 *
 * This function generates a one-shot pulse on the selected trigger signal
 * (START, STOP, RELOAD, CAPTURE0, or CAPTURE1).
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to send the trigger to.
 *
 * \param trig
 * Trigger type to issue (see \ref spwm_trigger_en).
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_trigger(spwm_instance_en id, uint8_t group_id, spwm_trigger_en trig);

/*******************************************************************************
* Function Name: spwm_group_trigger
****************************************************************************//**
 *
 * Generates a trigger pulse on the global SPWM group-trigger bus.
 *
 * This function asserts a single trigger line in the global TR_CMD register
 * to activate the selected group trigger.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_trigger_id
 * Index of the group trigger to assert.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_group_trigger(spwm_instance_en id, uint8_t group_trigger_id);

/*******************************************************************************
* Function Name: spwm_get_counter
****************************************************************************//**
 *
 * Reads the current counter register value of a group.
 *
 * This function retrieves the current register value of the counter register for the
 * specified SPWM group.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to read.
 *
 * \param val
 * [out] Pointer to store the counter value.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_get_counter(spwm_instance_en id, uint8_t group_id, uint32_t *val);

/*******************************************************************************
* Function Name: spwm_get_cc0
****************************************************************************//**
 *
 * Reads the CC0 compare value of a group.
 *
 * This function retrieves the active CC0 register value from the specified
 * SPWM group.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to read.
 *
 * \param val
 * [out] Pointer to store the CC0 value.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_get_cc0(spwm_instance_en id, uint8_t group_id, uint32_t *val);

/*******************************************************************************
* Function Name: spwm_get_cc1
****************************************************************************//**
 *
 * Reads the CC1 compare value of a group.
 *
 * This function retrieves the active CC1 register value from the specified
 * SPWM group.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to read.
 *
 * \param val
 * [out] Pointer to store the CC1 value.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_get_cc1(spwm_instance_en id, uint8_t group_id, uint32_t *val);

/*******************************************************************************
* Function Name: spwm_get_period
****************************************************************************//**
 *
 * Reads the base period of a group.
 *
 * This function retrieves the active period register value from the specified
 * SPWM group.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to read.
 *
 * \param val
 * [out] Pointer to store the period value.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_get_period(spwm_instance_en id, uint8_t group_id, uint32_t *val);

/*******************************************************************************
* Function Name: spwm_get_line_sel
****************************************************************************//**
 *
 * Reads the line selection register of a group.
 *
 * This function retrieves the current line selection configuration for the
 * specified SPWM group.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to read.
 *
 * \param val
 * [out] Pointer to store the line selection value.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_get_line_sel(spwm_instance_en id, uint8_t group_id, uint32_t *val);

/*******************************************************************************
* Function Name: spwm_get_cc0_buff
****************************************************************************//**
 *
 * Reads the CC0 buffered compare value of a group.
 *
 * This function retrieves the buffered CC0 value from the specified SPWM group.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to read.
 *
 * \param val
 * [out] Pointer to store the buffered CC0 value.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 * \note
 * Buffered values do not take effect immediately. The buffered value is
 * transferred to the active register only when the configured reload
 * condition occurs.
 *
 *******************************************************************************/
spwm_status_en spwm_get_cc0_buff(spwm_instance_en id, uint8_t group_id, uint32_t *val);

/*******************************************************************************
* Function Name: spwm_get_cc1_buff
****************************************************************************//**
 *
 * Reads the CC1 buffered compare value of a group.
 *
 * This function retrieves the buffered CC1 value from the specified SPWM group.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to read.
 *
 * \param val
 * [out] Pointer to store the buffered CC1 value.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 * \note
 * Buffered values do not take effect immediately. The buffered value is
 * transferred to the active register only when the configured reload
 * condition occurs.
 *
 * *******************************************************************************/
spwm_status_en spwm_get_cc1_buff(spwm_instance_en id, uint8_t group_id, uint32_t *val);

/*******************************************************************************
* Function Name: spwm_get_period_buff
****************************************************************************//**
 *
 * Reads the buffered period of a group.
 *
 * This function retrieves the period buffer value from the specified SPWM group.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to read.
 *
 * \param val
 * [out] Pointer to store the buffered period value.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 * \note
 * Buffered values do not take effect immediately. The buffered value is
 * transferred to the active register only when the configured reload
 * condition occurs.
 *
 *******************************************************************************/
spwm_status_en spwm_get_period_buff(spwm_instance_en id, uint8_t group_id, uint32_t *val);

/*******************************************************************************
* Function Name: spwm_get_line_sel_buff
****************************************************************************//**
 *
 * Reads the buffered line selection of a group.
 *
 * This function retrieves the line selection buffer value from the specified
 * SPWM group.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to read.
 *
 * \param val
 * [out] Pointer to store the buffered line selection value.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 * \note
 * Buffered values do not take effect immediately. The buffered value is
 * transferred to the active register only when the configured reload
 * condition occurs.
 *
 *******************************************************************************/
spwm_status_en spwm_get_line_sel_buff(spwm_instance_en id, uint8_t group_id, uint32_t *val);

/*******************************************************************************
* Function Name: spwm_set_clkdiv
****************************************************************************//**
 *
 * Selects the clock divider used by an SPWM group.
 *
 * This function updates the CLKDIV_SEL field in the group clock control
 * register to specify which clock divider output drives the selected SPWM group.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index whose clock divider is being selected.
 *
 * \param clkdiv_id
 * Clock divider index to assign to the group.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_set_clkdiv(spwm_instance_en id, uint8_t group_id, uint8_t clkdiv_id);

/*******************************************************************************
* Function Name: spwm_set_mode
****************************************************************************//**
*
* Sets the operating mode of an SPWM group.
*
* This function programs the MODE field in the group control register to select
* the functional mode of operation, such as timer, capture, PWM, PWM with
* dead-time, or pseudo-random PWM mode.
*
* \param id
* SPWM instance identifier.
*
* \param group_id
* Group index to configure.
*
* \param mode
* SPWM operating mode to be applied.
*
* \return \ref spwm_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
spwm_status_en spwm_set_mode(spwm_instance_en id, uint8_t group_id,
                             spwm_mode_en mode);

/*******************************************************************************
* Function Name: spwm_set_count_mode
****************************************************************************//**
*
* Sets the counter direction or counting mode of an SPWM group.
*
* This function programs the UP_DOWN_MODE field in the group control register
* to control how the counter operates, such as counting up, down, or up-down.
*
* \param id
* SPWM instance identifier.
*
* \param group_id
* Group index to configure.
*
* \param count_mode
* Counter mode selection.
*
* \return \ref spwm_status_en
* Status code indicating success or the reason for failure.
*
*******************************************************************************/
spwm_status_en spwm_set_count_mode(spwm_instance_en id, uint8_t group_id,
                                   spwm_count_mode_en count_mode);

/*******************************************************************************
* Function Name: spwm_set_counter
****************************************************************************//**
 *
 * Sets the counter value of a group.
 *
 * This function writes a new value to the active counter of the specified
 * SPWM group.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to write.
 *
 * \param val
 * Counter value to set.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_set_counter(spwm_instance_en id, uint8_t group_id, uint32_t val);

/*******************************************************************************
* Function Name: spwm_set_one_shot
****************************************************************************//**
 *
 * Configures the one-shot mode of a SPWM group.
 *
 * This function enables or disables one-shot operation for the specified
 * SPWM group. In one-shot mode, the counter stops automatically after reaching
 * the terminal count.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to configure.
 *
 * \param one_shot
 * true to enable one-shot mode, false to disable.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_set_one_shot(spwm_instance_en id, uint8_t group_id, bool one_shot);

/*******************************************************************************
* Function Name: spwm_set_prescale
****************************************************************************//**
 *
 * Sets the prescaler for a SPWM group.
 *
 * This function configures the clock prescaler that divides the input clock
 * to the specified SPWM group.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to configure.
 *
 * \param prescale
 * Prescaler value (see \ref spwm_prescale_en).
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_set_prescale(spwm_instance_en id, uint8_t group_id,
                                 spwm_prescale_en prescale);

/*******************************************************************************
* Function Name: spwm_set_deadtime
****************************************************************************//**
 *
 * Configures dead-time for PWM outputs of a SPWM group.
 *
 * This function sets the line and complementary line dead-time values, which
 * are inserted between high-side and low-side switches to prevent shoot-through.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to configure.
 *
 * \param deadtime
 * Dead-time for the main output line (in clock cycles).
 *
 * \param compl_deadtime
 * Dead-time for the complementary output line (in clock cycles).
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_set_deadtime(spwm_instance_en id, uint8_t group_id,
                                uint32_t deadtime, uint32_t compl_deadtime);

/*******************************************************************************
* Function Name: spwm_set_cc0
****************************************************************************//**
 *
 * Sets the CC0 compare value of a SPWM group.
 *
 * This function writes a new value to the CC0 register of the specified
 * SPWM group.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to write.
 *
 * \param val
 * CC0 compare value to set.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_set_cc0(spwm_instance_en id, uint8_t group_id, uint32_t val);

/*******************************************************************************
* Function Name: spwm_set_cc1
****************************************************************************//**
 *
 * Sets the CC1 compare value of a SPWM group.
 *
 * This function writes a new value to the CC1 register of the specified
 * SPWM group.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to write.
 *
 * \param val
 * CC1 compare value to set.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_set_cc1(spwm_instance_en id, uint8_t group_id, uint32_t val);

/*******************************************************************************
* Function Name: spwm_set_period
****************************************************************************//**
 *
 * Sets the base period of a SPWM group.
 *
 * This function updates the active period register of the specified SPWM group.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to write.
 *
 * \param val
 * Period value to set.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_set_period(spwm_instance_en id, uint8_t group_id, uint32_t val);

/*******************************************************************************
* Function Name: spwm_set_line_sel
****************************************************************************//**
 *
 * Sets the line selection of a SPWM group.
 *
 * This function configures the output line mapping for the SPWM group.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to configure.
 *
 * \param val
 * Line selection value to set.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_set_line_sel(spwm_instance_en id, uint8_t group_id, uint32_t val);

/*******************************************************************************
* Function Name: spwm_set_cc0_buff
****************************************************************************//**
 *
 * Sets the CC0 buffer compare value of a SPWM group.
 *
 * This function writes a value to the CC0 buffer register of the specified
 * SPWM group.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to write.
 *
 * \param val
 * CC0 buffer value to set.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 * \note
 * Buffered values do not take effect immediately. The buffered value is
 * transferred to the active register only when the configured reload
 * condition occurs.
 *
 *******************************************************************************/
spwm_status_en spwm_set_cc0_buff(spwm_instance_en id, uint8_t group_id, uint32_t val);

/*******************************************************************************
* Function Name: spwm_set_cc1_buff
****************************************************************************//**
 *
 * Sets the CC1 buffer compare value of a SPWM group.
 *
 * This function writes a value to the CC1 buffer register of the specified
 * SPWM group.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to write.
 *
 * \param val
 * CC1 buffer value to set.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 * \note
 * Buffered values do not take effect immediately. The buffered value is
 * transferred to the active register only when the configured reload
 * condition occurs.
 *
 *******************************************************************************/
spwm_status_en spwm_set_cc1_buff(spwm_instance_en id, uint8_t group_id, uint32_t val);

/*******************************************************************************
* Function Name: spwm_set_period_buff
****************************************************************************//**
 *
 * Sets the buffered period value of a SPWM group.
 *
 * This function writes a value to the period buffer register of the specified
 * SPWM group. When auto-reload is enabled, the buffered value will be loaded
 * into the active period register on the configured trigger event.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to write.
 *
 * \param val
 * Period buffer value to set.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 * \note
 * Buffered values do not take effect immediately. The buffered value is
 * transferred to the active register only when the configured reload
 * condition occurs.
 *
 *******************************************************************************/
spwm_status_en spwm_set_period_buff(spwm_instance_en id, uint8_t group_id, uint32_t val);

/*******************************************************************************
* Function Name: spwm_set_line_sel_buff
****************************************************************************//**
 *
 * Sets the buffered line selection of a SPWM group.
 *
 * This function writes a value to the line selection buffer register of the
 * specified SPWM group. When auto-reload is enabled, the buffered value will
 * be loaded into the active line selection register on the configured trigger event.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to configure.
 *
 * \param val
 * Line selection buffer value to set.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 * \note
 * Buffered values do not take effect immediately. The buffered value is
 * transferred to the active register only when the configured reload
 * condition occurs.
 *
 *******************************************************************************/
spwm_status_en spwm_set_line_sel_buff(spwm_instance_en id, uint8_t group_id, uint32_t val);

/*******************************************************************************
* Function Name: spwm_set_trig_in_all
****************************************************************************//**
 *
 * Configures all input trigger lines for the SPWM group in a batch operation.
 *
 * This function configures all SPWM_TRIG_IN_COUNT trigger inputs (CAP0, COUNT,
 * RELOAD, STOP, START, CAP1) for the specified group in a single call, providing
 * a more efficient alternative to multiple individual spwm_set_trig_in calls.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to configure.
 *
 * \param cfg
 * Pointer to array of SPWM_TRIG_IN_COUNT trigger configuration structures.
 * The array must contain configurations for all trigger inputs in order:
 * [0]=CAP0, [1]=COUNT, [2]=RELOAD, [3]=STOP, [4]=START, [5]=CAP1.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_set_trig_in_all(spwm_instance_en id,
                                    uint8_t group_id,
                                    const spwm_trigger_in_cfg_t *cfg);

/*******************************************************************************
* Function Name: spwm_set_trig_in
****************************************************************************//**
 *
 * Configures a single input trigger line for the SPWM group.
 *
 * This function programs the source, edge detection mode, and inversion setting
 * for a specified trigger input (CAP0, COUNT, RELOAD, STOP, START, or CAP1).
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to configure.
 *
 * \param trigger
 * Input trigger selection (see \ref spwm_trigger_en).
 *
 * \param config
 * Pointer to input trigger configuration structure containing source, edge
 * detection, and inversion settings.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_set_trig_in(spwm_instance_en id, uint8_t group_id,
                                  spwm_trigger_en trigger, const spwm_trigger_in_cfg_t *config);

/*******************************************************************************
* Function Name: spwm_set_trig_out
****************************************************************************//**
 *
 * Configures an output trigger event source for the SPWM group.
 *
 * This function selects which internal counter event (overflow, underflow,
 * terminal count, CC0/CC1 match, or line output) generates a pulse on the
 * specified trigger output (TR_OUT0 or TR_OUT1).
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to configure.
 *
 * \param out_id
 * Output trigger index (0 for TR_OUT0, 1 for TR_OUT1).
 *
 * \param out
 * Output event selection (see \ref spwm_trigger_out_en).
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_set_trig_out(spwm_instance_en id, uint8_t group_id,
                                    int out_id, spwm_trigger_out_en out);

/*******************************************************************************
* Function Name: spwm_set_sema
****************************************************************************//**
 *
 * Sets a semaphore value for a specified channel in the SPWM group.
 *
 * This function writes to a semaphore register, which can be used for
 * synchronization between SPWM groups or with descriptor chains. Semaphores
 * are typically set by hardware events and polled or cleared by software or
 * descriptor operations.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to configure.
 *
 * \param sema_id
 * Semaphore channel index (0 for SEMA0, 1 for SEMA1).
 *
 * \param val
 * Value to write to the semaphore register.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_set_sema(spwm_instance_en id, uint8_t group_id,
                             uint8_t sema_id, uint8_t val);

/*******************************************************************************
* Function Name: spwm_set_sema_sel
****************************************************************************//**
 *
 * Selects the trigger-out source for a semaphore channel.
 *
 * This function configures which internal counter event automatically sets
 * the specified semaphore. This allows hardware events to signal descriptor
 * chains or other SPWM groups without software intervention.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to configure.
 *
 * \param sema_id
 * Semaphore channel index (0 for SEMA0, 1 for SEMA1).
 *
 * \param out
 * Output event selection that will set the semaphore (see \ref spwm_trigger_out_en).
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_set_sema_sel(spwm_instance_en id, uint8_t group_id,
                                   int sema_id, spwm_trigger_out_en out);

/*******************************************************************************
* Function Name: spwm_make_line_sel
****************************************************************************//**
 *
 * Creates a line selection value for SPWM output routing.
 *
 * This utility function encodes the source selections for both normal and
 * complementary PWM outputs into a single 32-bit value that can be written
 * to the line selection register. Each output can be configured independently
 * to drive low, high, PWM signal, inverted PWM, or high-impedance.
 *
 * \param out
 * Source selection for the normal output (see \ref spwm_line_src_en).
 *
 * \param compl
 * Source selection for the complementary output (see \ref spwm_line_src_en).
 *
 * \return uint32_t
 * Combined line selection value to be used with spwm_set_line_sel or
 * spwm_set_line_sel_buff.
 *
 *******************************************************************************/
uint32_t spwm_make_line_sel(spwm_line_src_en out, spwm_line_src_en compl);

/*******************************************************************************
* Function Name: spwm_get_interrupt_status
****************************************************************************//**
 *
 * Reads the interrupt status for the specified SPWM group.
 *
 * This function retrieves the current state of all interrupt sources for the
 * group, including terminal count, CC0 match, and CC1 match interrupts. The
 * status reflects which interrupts have been latched regardless of whether
 * they are enabled.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to read.
 *
 * \param irq_status
 * [out] Pointer to store the interrupt status bitmask.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_get_interrupt_status(spwm_instance_en id, uint8_t group_id,
                                         uint32_t *irq_status);

/*******************************************************************************
* Function Name: spwm_enable_interrupt
****************************************************************************//**
 *
 * Enables a specific interrupt source for the SPWM group.
 *
 * This function unmasks the specified interrupt type (terminal count, CC0 match,
 * or CC1 match) for the given group, allowing it to trigger the group's interrupt
 * handler when the corresponding event occurs.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to configure.
 *
 * \param intr
 * Interrupt type to enable (see \ref spwm_intr_en).
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_enable_interrupt(spwm_instance_en id, uint8_t group_id,
                                        spwm_intr_en intr);

/*******************************************************************************
* Function Name: spwm_disable_interrupt
****************************************************************************//**
 *
 * Disables a specific interrupt source for the SPWM group.
 *
 * This function masks the specified interrupt type (terminal count, CC0 match,
 * or CC1 match) for the given group, preventing it from triggering the group's
 * interrupt handler even if the corresponding event occurs.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to configure.
 *
 * \param intr
 * Interrupt type to disable (see \ref spwm_intr_en).
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_disable_interrupt(spwm_instance_en id, uint8_t group_id,
                                        spwm_intr_en intr);

/*******************************************************************************
* Function Name: spwm_disable_all_interrupts
****************************************************************************//**
 *
 * Disables all interrupt sources for the specified SPWM group.
 *
 * This function masks all interrupt types (terminal count, CC0 match, and
 * CC1 match) for the given group, ensuring no interrupts from this group
 * will be triggered.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to configure.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_disable_all_interrupts(spwm_instance_en id, uint8_t group_id);

/*******************************************************************************
* Function Name: spwm_clear_all_interrupts
****************************************************************************//**
 *
 * Clears all pending interrupts for the specified SPWM group.
 *
 * This function clears the latched state of all interrupt sources (terminal
 * count, CC0 match, and CC1 match) for the given group. This is typically
 * called from the interrupt service routine to acknowledge handled interrupts.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to clear.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_clear_all_interrupts(spwm_instance_en id, uint8_t group_id);

/*******************************************************************************
* Function Name: spwm_output_select
****************************************************************************//**
 *
 * Selects the output pin and polarity for the specified SPWM group.
 *
 * This function configures which physical SPWM output pin is driven by the
 * specified group and whether the normal or complementary output is used.
 * This allows flexible routing of SPWM signals to different output pins.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * Group index to configure.
 *
 * \param pin
 * Output pin to select (see \ref spwm_io_pin_en).
 *
 * \param compl
 * true to route the complementary output to the pin, false for normal output.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_status_en spwm_output_select(spwm_instance_en id, uint8_t group_id,
                                    spwm_io_pin_en pin, bool compl);

/*******************************************************************************
* Function Name: spwm_clear_interrupt
****************************************************************************//**
 *
 * Clears selected interrupt sources for a given SPWM group.
 *
 * This function clears specific interrupt flags for the group based on the
 * provided bitmask, allowing selective acknowledgment of interrupt sources.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param group_id
 * SPWM group index.
 *
 * \param mask
 * Bitmask specifying which interrupt sources to clear.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or failure.
 *
 *******************************************************************************/
spwm_status_en spwm_clear_interrupt(spwm_instance_en id, uint8_t group_id,
                                        uint32_t mask);

/*******************************************************************************
* Function Name: spwm_clear_desc_interrupt
****************************************************************************//**
 *
 * Clears the descriptor interrupt for an SPWM instance.
 *
 * This function clears the descriptor-related interrupt status
 * for the specified descriptor instance, acknowledging completion
 * or error conditions generated by the descriptor engine.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param desc_id
 * Descriptor instance index.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or failure.
 *
 *******************************************************************************/
spwm_status_en spwm_clear_desc_interrupt(spwm_instance_en id, uint8_t desc_id);

/*******************************************************************************
* Function Name: spwm_enable_desc_interrupt
****************************************************************************//**
 *
 * Enables interrupt for a specific descriptor instance.
 *
 * This function unmasks the interrupt for the specified descriptor instance.
 * Descriptor interrupt callbacks must be registered separately using
 * ::spwm_register_desc_callback.
 *
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param desc_id
 * Descriptor instance index to enable.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or failure.
 *
 *******************************************************************************/
spwm_status_en spwm_enable_desc_interrupt(spwm_instance_en id, uint8_t desc_id);

/*******************************************************************************
* Function Name: spwm_disable_desc_interrupt
****************************************************************************//**
 *
 * Disables interrupt for a specific descriptor instance.
 *
 * This function masks the interrupt for the specified descriptor instance,
 * preventing it from triggering interrupt handlers even if descriptor events
 * occur.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param desc_id
 * Descriptor instance index to disable.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or failure.
 *
 *******************************************************************************/
spwm_status_en spwm_disable_desc_interrupt(spwm_instance_en id, uint8_t desc_id);

/*******************************************************************************
* Function Name: spwm_register_callback
****************************************************************************//**
 *
 * Registers an ISR callback for the SPWM instance.
 *
 * This function registers a callback function that will be invoked from the
 * SPWM ISR context when enabled interrupt sources are latched. The callback
 * receives a bitmask indicating which interrupt sources fired.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param cb
 * Callback function pointer (see \ref spwm_isr_cb_t).
 *
 * \param user_ctx
 * Opaque pointer passed back to the callback function.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or failure.
 *
 *******************************************************************************/
spwm_status_en spwm_register_callback(spwm_instance_en id, spwm_isr_cb_t cb, void *user_ctx);

/*******************************************************************************
* Function Name: spwm_register_desc_callback
****************************************************************************//**
 *
 * Registers a descriptor ISR callback for the SPWM instance.
 *
 * This function registers a callback function that will be invoked when any
 * descriptor instance on the SPWM instance completes or encounters an error.
 * The callback receives the descriptor instance ID that triggered the event.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param cb
 * Callback function pointer (see \ref spwm_desc_isr_cb_t).
 *
 * \param param
 * User-defined context pointer passed to the callback function.
 *
 * \return \ref spwm_status_en
 * Status code indicating success or failure.
 *
 *******************************************************************************/
spwm_status_en spwm_register_desc_callback(spwm_instance_en id, spwm_desc_isr_cb_t cb,
                                           void *param);

/*******************************************************************************
* Function Name: spwm_dsc_mem_alloc
****************************************************************************//**
 *
 * Allocates memory from the SPWM descriptor memory pool.
 *
 * This function allocates a contiguous block of descriptor SRAM and returns
 * a handle that can be used to reference the allocated memory. The handle
 * can be converted to an offset for use with descriptor chain initialization.
 *
 * \param size_bytes
 * Number of bytes to allocate from the descriptor memory pool.
 *
 * \param handle
 * [out] Pointer to a variable where the allocated descriptor handle will be stored.
 *
 * \return \ref spwm_dsc_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_dsc_status_en spwm_dsc_mem_alloc(size_t size_bytes, uint16_t *handle);

/*******************************************************************************
* Function Name: spwm_dsc_mem_free
****************************************************************************//**
 *
 * Frees previously allocated SPWM descriptor memory.
 *
 * This function releases descriptor SRAM identified by the provided handle,
 * making it available for future allocations. The handle becomes invalid
 * after this call.
 *
 * \param handle
 * Handle of the allocated descriptor memory to be freed.
 *
 * \return void
 *
 *******************************************************************************/
void spwm_dsc_mem_free(uint16_t handle);

/*******************************************************************************
* Function Name: spwm_dsc_chain_create
****************************************************************************//**
 *
 * Allocates and initializes a new SPWM descriptor chain object.
 *
 * This function dynamically allocates a descriptor chain structure and
 * initializes it to an empty state. The chain can then be populated with
 * descriptors and executed on a descriptor instance.
 *
 * \return spwm_dsc_chain_t*
 * Pointer to the newly created descriptor chain, or NULL if allocation fails.
 *
 *******************************************************************************/
spwm_dsc_chain_t *spwm_dsc_chain_create(void);

/*******************************************************************************
* Function Name: spwm_dsc_chain_destroy
****************************************************************************//**
 *
 * Frees resources associated with a SPWM descriptor chain.
 *
 * This function deallocates the descriptor chain structure and releases any
 * associated resources. The chain pointer becomes invalid after this call.
 *
 * \param chain
 * Pointer to the descriptor chain to destroy.
 *
 * \return void
 *
 *******************************************************************************/
void spwm_dsc_chain_destroy(spwm_dsc_chain_t *chain);

/*******************************************************************************
* Function Name: spwm_dsc_chain_init_for_handle
****************************************************************************//**
 *
 * Initializes a descriptor chain using a memory handle.
 *
 * This function associates a descriptor chain with descriptor SRAM previously
 * allocated via spwm_dsc_mem_alloc. The handle is automatically converted to
 * the appropriate offset within the descriptor memory space.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param chain
 * [out] Pointer to a descriptor chain structure to initialize.
 *
 * \param handle
 * Descriptor memory handle obtained from spwm_dsc_mem_alloc.
 *
 * \return \ref spwm_dsc_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_dsc_status_en spwm_dsc_chain_init_for_handle(spwm_instance_en id, spwm_dsc_chain_t *chain,
                                                  uint16_t handle);

/*******************************************************************************
* Function Name: spwm_dsc_chain_init
****************************************************************************//**
 *
 * Initializes a descriptor chain at a specified offset in descriptor SRAM.
 *
 * This function associates a descriptor chain with a given SPWM instance and
 * initializes it to start at the specified byte offset within the descriptor
 * SRAM. This allows manual control over descriptor memory placement.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param chain
 * [out] Pointer to a descriptor chain structure to initialize.
 *
 * \param start_offset_bytes
 * Byte offset from the descriptor SRAM base address where this chain begins.
 * Must be within the descriptor SRAM window and aligned to a 4-byte boundary.
 *
 * \param block_size_bytes
 * Size of the descriptor memory block allocated for this chain, in bytes.
 *
 * \return \ref spwm_dsc_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_dsc_status_en spwm_dsc_chain_init(spwm_instance_en id, spwm_dsc_chain_t *chain,
                                       uint32_t start_offset_bytes, uint32_t block_size_bytes);

/*******************************************************************************
* Function Name: spwm_dsc_chain_add_cfg
****************************************************************************//**
 *
 * Appends a CFG descriptor to a descriptor chain.
 *
 * A CFG descriptor performs a burst write of multiple 32-bit values to
 * consecutive SPWM group registers starting at the specified register address.
 * This enables efficient batch configuration of SPWM parameters.
 *
 * \param chain
 * [in,out] Pointer to an initialized descriptor chain.
 *
 * \param group_id
 * SPWM group index whose registers will be written.
 *
 * \param reg_id
 * Starting register identifier for the burst write (see \ref spwm_dsc_reg_id_en).
 *
 * \param values
 * Pointer to an array of 32-bit values to be written. The first value is
 * written to the starting register, and subsequent values to consecutive registers.
 *
 * \param num_values
 * Number of 32-bit values in the array. Must be greater than zero and within
 * the maximum supported by a single CFG descriptor.
 *
 * \param last
 * If true, marks this as the last descriptor in the chain (LC bit set),
 * stopping execution. If false, execution continues with the next descriptor.
 *
 * \return \ref spwm_dsc_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_dsc_status_en spwm_dsc_chain_add_cfg(spwm_dsc_chain_t *chain, uint8_t group_id,
                                        spwm_dsc_reg_id_en reg_id, const uint32_t *values,
                                        uint32_t num_values, bool last);

/*******************************************************************************
* Function Name: spwm_dsc_chain_add_syn
****************************************************************************//**
 *
 * Appends a SYN descriptor to a descriptor chain.
 *
 * A SYN descriptor synchronizes descriptor execution with SPWM counter
 * semaphores. It can wait for semaphores to be set, set semaphores, or
 * clear semaphores, enabling coordination between descriptor chains and
 * hardware events.
 *
 * \param chain
 * [in,out] Pointer to an initialized descriptor chain.
 *
 * \param opcode
 * Synchronization operation to perform (see \ref spwm_dsc_syn_op_en):
 * - SPWM_DSC_SYN_WAIT_ALL: Wait until all selected semaphores are set
 * - SPWM_DSC_SYN_WAIT_ANY: Wait until any selected semaphore is set
 * - SPWM_DSC_SYN_SET: Set all selected semaphores
 * - SPWM_DSC_SYN_CLEAR: Wait for all selected semaphores, then clear them
 *
 * \param group
 * Semaphore group index (typically 0 or 1) selecting which semaphore per
 * counter is targeted.
 *
 * \param counter_mask
 * Bitmask selecting which counters participate in the operation. Bit n
 * corresponds to counter index n within the chosen group. Must be non-zero.
 *
 * \param last
 * If true, marks this as the last descriptor in the chain (LC bit set),
 * stopping execution. If false, execution continues with the next descriptor.
 *
 * \return \ref spwm_dsc_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_dsc_status_en spwm_dsc_chain_add_syn(spwm_dsc_chain_t *chain, spwm_dsc_syn_op_en opcode,
                                          uint8_t group, uint32_t counter_mask, bool last);

/*******************************************************************************
* Function Name: spwm_dsc_chain_add_nxt
****************************************************************************//**
 *
 * Appends a NXT descriptor to a descriptor chain.
 *
 * A NXT descriptor performs an unconditional jump to another descriptor
 * offset in descriptor SRAM, enabling loops and multi-stage execution
 * flows within a chain.
 *
 * \param chain
 * Pointer to an initialized descriptor chain.
 *
 * \param target_offset_bytes
 * Target descriptor offset in bytes from the descriptor SRAM base address.
 * Must be 4-byte aligned and within the descriptor SRAM range.
 *
 * \return \ref spwm_dsc_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_dsc_status_en spwm_dsc_chain_add_nxt(spwm_dsc_chain_t *chain, uint32_t target_offset_bytes);

/*******************************************************************************
* Function Name: spwm_dsc_chain_start
****************************************************************************//**
 *
 * Starts execution of a descriptor chain on a descriptor instance.
 *
 * Programs the descriptor instance with the chain start offset and
 * issues a start command. Optionally enables instance-level interrupts.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param chain
 * Pointer to the descriptor chain to execute.
 *
 * \param desc_id
 * Descriptor instance index on which to run the chain.
 *
 * \param enable_interrupt
 * Enables or disables descriptor instance interrupts.
 *
 * \return \ref spwm_dsc_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_dsc_status_en spwm_dsc_chain_start(spwm_instance_en id, const spwm_dsc_chain_t *chain,
                                        uint8_t desc_id, bool enable_interrupt);

/*******************************************************************************
* Function Name: spwm_dsc_chain_get_status
****************************************************************************//**
 *
 * Retrieves the execution status of a descriptor instance.
 *
 * Reads hardware execution and interrupt state and reports decoded
 * status information for the specified descriptor instance.
 *
 * \param id
 * SPWM instance identifier.
 *
 * \param chain
 * Pointer to the descriptor chain associated with the instance.
 *
 * \param instance
 * Descriptor instance index to query.
 *
 * \param status
 * Pointer to a structure receiving the execution status.
 *
 * \return \ref spwm_dsc_status_en
 * Status code indicating success or the reason for failure.
 *
 *******************************************************************************/
spwm_dsc_status_en spwm_dsc_chain_get_status(spwm_instance_en id, const spwm_dsc_chain_t *chain,
                                           uint8_t instance, spwm_dsc_chain_status_t *status);

/**
 * \} group_spwm_functions
 */
/**
* \} group_spwm_driver
*/

#ifdef __cplusplus
}
#endif

#endif /* SPWM_H_ */