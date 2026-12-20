/**
 * \file    dmic.h
 * \version 1.00
 * \brief   DMIC driver interface based on Synaptics DMIC peripheral.
 * \details This header contains the exported definitions, data types, and
 *          function declarations for the DMIC driver. The DMIC driver
 *          provides digital microphone interface capabilities with flexible
 *          decimation, filtering, and audio processing.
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

#ifndef DMIC_H
#define DMIC_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "syna_device.h"
#include "pdm_registers.h"
#include "clk.h"
#include "timer.h"
#if CONFIG_MODULE_DMA_ENABLED
#include "dma.h"
#endif

/*******************************************************************************
*                               Macro definitions
*******************************************************************************/

/** Maximum number of DMIC channels supported by this API. */

/***************************************************************************//**
* \defgroup group_dmic_driver DMIC
* \ingroup api_ref
* \addtogroup group_dmic_driver
* \{
*
* \details
*
* The DMIC block is a high-performance digital microphone interface subsystem
* designed to capture and process audio signals from integrated microphone
* elements. Each DMIC instance can be configured to support various sample
* rates, decimation ratios, and gain settings for flexible audio acquisition
* across different application scenarios.
*
* The driver exposes a unified configuration interface while supporting both
* polling-based and interrupt-driven audio capture. Internally the driver
* supports FIFO and DMA data paths depending on hardware capability.
*
* Applications can retrieve audio samples using either:
*
* - **Blocking (synchronous) read model**
* - **Non-blocking streaming model using callbacks**
*
* This allows the same driver to be used for simple applications as well as
* high-throughput real-time audio processing pipelines.
*
* Features:
* - Digital microphone interface with configurable sample rates
* - Programmable decimation (16x, 32x, 64x)
* - Adjustable microphone gain control (-3 dB to +3 dB)
* - Programmable boost levels (0 dB to 24 dB)
* - Input phase alignment control
* - DMA or FIFO based audio data transfer
* - Circular buffer streaming support
* - Interrupt support for overflow and transfer events
* - Blocking and non-blocking data retrieval modes
* - Multiple DMIC instances with independent operation
*
* \note
* The DMIC driver supports two data retrieval models:
*
* **Blocking (Polling) Mode**
*
* - Application explicitly calls ::dmic_read
* - The API blocks until audio data becomes available or timeout occurs
* - Suitable for simple applications or RTOS threads dedicated to audio capture
*
* **Non-Blocking (Interrupt / Callback) Mode**
*
* - Application registers a callback using ::dmic_register_callback
* - The driver invokes the callback when DMA or FIFO transfer events occur
* - Audio data is processed asynchronously
* - Suitable for real-time streaming pipelines
*
* \warning
* DMIC channels require proper initialization sequencing and clock configuration
* before audio data can be reliably captured. Changing gain, boost, or decimation
* settings while the DMIC is actively capturing may result in audio artifacts or
* data loss. Software should always stop capture using ::dmic_stop before
* reconfiguration.
*
********************************************************************************
* \section group_dmic_configuration Configuration Considerations
********************************************************************************
*
* Typical initialization sequence:
*
* -# Call ::dmic_init to initialize the DMIC instance.
* -# Configure I/O settings using ::dmic_configure_io.
* -# Configure channels using ::dmic_config_channel.
* -# Register callback using ::dmic_register_callback (optional for async mode).
* -# Enable the interface using ::dmic_enable.
* -# Configure data path using ::dmic_config_data_path.
* -# Start capture using ::dmic_start.
*
* After starting capture, applications may use either blocking or
* non-blocking data retrieval models.
*
********************************************************************************
* \subsubsection dmic_blocking_mode Blocking Data Retrieval
*
* In blocking mode the application periodically calls ::dmic_read to retrieve
* captured audio data. The function waits until a buffer becomes available or
* the timeout expires.
*
* Typical flow:
*
* -# Start capture using ::dmic_start
* -# Call ::dmic_read(instance, buf, timeout)
* -# Process returned audio samples
* -# Repeat until capture stops
*
* \snippet snippets/dmic_snippet.c DMIC_BLOCKING_READ
*
* This model is recommended for:
*
* - Simple audio capture applications
* - RTOS tasks dedicated to audio processing
* - Systems where a dedicated audio thread polls for buffers
*
********************************************************************************
* \subsubsection dmic_nonblocking_mode Non-Blocking Streaming Mode
*
* In non-blocking mode the driver uses interrupts to notify the application
* when audio data becomes available. The application registers a callback
* using ::dmic_register_callback.
*
* When a DMA period or FIFO threshold is reached the driver invokes the
* callback with offset and size information describing the available data.
*
* Typical flow:
*
* -# Register callback using ::dmic_register_callback
* -# Start capture using ::dmic_start
* -# Process audio data inside callback or signal a worker task
*
* \snippet snippets/dmic_snippet.c DMIC_NONBLOCKING_STREAM
*
* This model is recommended for:
*
* - Continuous audio streaming
* - Real-time DSP processing
* - Voice activity detection pipelines
* - Multi-microphone audio processing
*
********************************************************************************
* \subsubsection dmic_audio_capture
*
* Starts and stops audio capture from the microphone.
*
* Audio data is transferred using either:
*
* - DMA circular buffer (preferred for streaming)
* - FIFO data path (low-latency hardware access)
*
* \snippet snippets/dmic_snippet.c DMIC_START_CAPTURE
* \snippet snippets/dmic_snippet.c DMIC_STOP_CAPTURE
*
********************************************************************************
* \subsubsection dmic_data_transfer
*
* In DMA mode, the application provides a DMA-capable circular ring buffer
* through ::dmic_dma_config_t.buffer. The driver programs DMA to write
* directly into this buffer and maintains read/write period tracking.
* Data becomes available periodically based on the configured transfer size
* or FIFO threshold.
*
* Applications retrieve data using:
*
* - ::dmic_read (blocking mode)
* - callback notifications (non-blocking mode)
*
* This architecture allows continuous audio capture while avoiding data loss
* when the application processes buffers promptly.
*
********************************************************************************
* \subsubsection dmic_interrupt_management
*
* The interrupt API supports enabling and monitoring interrupt sources such as:
*
* - Almost-full FIFO
* - Full FIFO
* - Overflow detection
*
* These interrupts are primarily used internally by the driver for streaming
* and buffer management but may also be enabled by advanced applications.
*
* \snippet snippets/dmic_snippet.c DMIC_INTERRUPT_ENABLE
* \snippet snippets/dmic_snippet.c DMIC_INTERRUPT_STATUS
* \snippet snippets/dmic_snippet.c DMIC_INTERRUPT_ACK
*
********************************************************************************
* \subsubsection dmic_dma_transfer_model DMA Circular Buffer Model
*
* When operating in DMA mode, the DMIC driver uses a circular buffer model
* to continuously capture audio data from the microphone without requiring
* the application to reconfigure the hardware after each transfer.
*
* The DMA buffer is divided into fixed-size segments called **periods**.
* The size of the circular buffer and the transfer period are configured
* through the DMIC data-path API.
* The total buffer size must be an integer multiple of the period size.
* The required relationship is: `buffer_bytes % period_bytes == 0`.
* `period_bytes` should be greater than or equal to `frame_bytes`.
* The required relationship is: `period_bytes % frame_bytes == 0`.
* For PCM layouts, `frame_bytes` should match active_channel_count * 4 bytes.
*
* Example buffer layout:
*
* \code
* |---------------- Circular DMA Buffer ----------------|
* | Period 0 | Period 1 | Period 2 | Period 3 | ...      |
* \endcode
*
* The total buffer size is defined by `buffer_bytes`, while each transfer
* segment is defined by `period_bytes`.
*
* \code
* buffer_bytes = N * period_bytes
* \endcode
*
* The DMA engine continuously writes microphone samples into the circular
* buffer. When one period of data is captured, a DMA interrupt occurs and the
* driver marks the period as available for the application.
*
* Current implementation note:
* - DMA read APIs are DMA-backed blocking capture using the configured user
*   DMA ring buffer.
* - In DMA mode, the buffer passed to ::dmic_read/::dmic_read_nonblocking
*   must reference the configured DMA ring buffer (zero-copy contract).
* - DMA teardown is deferred to non-callback API context (for example
*   stop/disable/next transfer setup); DMA callback context only signals
*   completion/error and requests deferred cleanup.
* - DMA memory/alignment requirements:
*   - `buffer_bytes`, `period_bytes`, and `frame_bytes` must be non-zero.
*   - `buffer_bytes >= period_bytes` and `buffer_bytes % period_bytes == 0`.
*   - `period_bytes >= frame_bytes` and `period_bytes % frame_bytes == 0`.
*   - `frame_bytes` must be a multiple of 4 bytes (32-bit sample containers).
*   - If `cfg.dma.buffer` is provided, it must be DMA-capable and 64-byte aligned.
* - Descriptor/ring constraints:
*   - `period_bytes / 4` must not exceed backend DMA max words per transfer.
*   - Period count (`buffer_bytes / period_bytes`) must be within backend
*     descriptor limits.
*   - When using the internal fallback ring (`cfg.dma.buffer == NULL`), total
*     ring size is bounded by backend internal-ring limits.
*
* DMA buffer alignment and maximum supported buffer size are backend/platform
* dependent. Cache coherency and cache maintenance requirements are outside
* the scope of this API and must be handled by platform integration.
* DMA-capable memory alignment may be required by the platform DMA engine.
* DMA buffer memory is application-owned and must remain valid until
* ::dmic_stop completes. DMA mode operates as a zero-copy transfer model;
* no copy is performed between the DMA ring buffer and application memory.
*
********************************************************************************
* \subsubsection dmic_read_unblock_behavior dmic_read Unblocking Behavior
*
* The ::dmic_read API retrieves audio samples from the internal circular buffer.
*
* In DMA mode, ::dmic_read unblocks **once per completed period**, not when the
* entire buffer becomes full. This ensures predictable latency and continuous
* streaming behavior.
*
* For example:
*
* \code
* sample_rate  = 16000 Hz
* frame_bytes  = 4 bytes
* period_bytes = 320 bytes
*
* frames_per_period = 320 / 4 = 80 frames
*
* period_time = 160 / 16000 = 10 ms
* \endcode
*
* In this configuration the ::dmic_read call becomes ready approximately
* every **10 ms** when a new period of audio data is available.
*
* This behavior allows applications to process audio data in predictable
* intervals while maintaining low latency.
* In DMA mode, each successful ::dmic_read returns at most one completed
* DMA period.
*
* Sample container rule:
* \code
* In the current implementation, all FIFO/DMA transfers use 32-bit memory words.
* For 16-bit and 24-bit sample formats, samples are stored in 32-bit containers.
* Therefore buffer_size, period_bytes, and frame_bytes must be calculated using
* a 4-byte container size per sample.
* \endcode
*
********************************************************************************
* \subsubsection dmic_dma_internal_operation DMA Internal Operation
*
* Internally the driver maintains read and write indices within the circular
* buffer:
*
* \code
* DMA write pointer ---> advancing as samples arrive
* CPU read pointer  ---> advancing as application consumes data
*
* |------ circular buffer ------|
*      ^read_idx        ^write_idx
* \endcode
*
* Each DMA interrupt advances the write pointer by `period_bytes`. The
* ::dmic_read function advances the read pointer after returning the
* captured audio samples to the application.
* When `write_idx` reaches the end of the ring buffer, it wraps to the start.
* The same wrap behavior applies to `read_idx` after data consumption.
*
* If the application does not read data quickly enough and the write pointer
* overtakes the read pointer, unread DMA periods may be overwritten, an
* overflow condition is raised, and the driver reports
* ::DMIC_EVENT_OVERFLOW / ::DMIC_ERROR_OVERFLOW.
* Capture is backend-dependent and may continue after overflow notification.
*
********************************************************************************
* \subsubsection dmic_fifo_transfer_model FIFO Data Path Model
*
* Some hardware configurations support a FIFO-based data path instead of DMA.
* In this mode, audio samples are pushed into an internal hardware FIFO before
* being read by the CPU.
*
* The FIFO generates interrupts based on configured threshold levels:
*
* - **Almost-full interrupt** – FIFO level reaches the configured threshold
* - **Full interrupt** – FIFO becomes completely full
* - **Overflow interrupt** – FIFO data is lost due to lack of servicing
*
* The FIFO threshold unit is hardware FIFO words (0-511), not PCM frames.
* One FIFO word may not equal one interleaved audio frame.
* FIFO word width may vary by hardware packing/format configuration.
* The FIFO threshold controls when the application should retrieve samples
* from the FIFO.
* FIFO mode copies FIFO register data into the application-provided output
* buffer.
*
* Example FIFO layout:
*
* \code
* Microphone Samples ---> [ DMIC FIFO ]
*                          |  s0 |
*                          |  s1 |
*                          |  s2 |
*                          |  s3 |
*                          | ... |
* \endcode
*
* When the FIFO level reaches the configured threshold, the hardware raises
* an interrupt and the driver signals that audio data is ready.
*
********************************************************************************
* \subsubsection dmic_fifo_configuration_example FIFO Configuration Example
*
* Example configuration where the FIFO threshold is set to 64 FIFO words
* (typically 64 samples for mono 16-bit capture):
*
* \code
* dmic_fifo_config_t fifo_cfg = {
*     .enable                 = true,
*     .threshold              = 64,
*     .int_almost_full_enable = true,
*     .int_full_enable        = true,
*     .int_overflow_enable    = true
* };
*
* dmic_data_path_config_t path = {
*     .channel = DMIC_CH_0,
*     .transfer_mode = DMIC_TRANSFER_MODE_FIFO,
*     .cfg.fifo = fifo_cfg
* };
*
* dmic_config_data_path(instance, &path);
* \endcode
*
* In this configuration the FIFO generates an interrupt whenever 64 samples
* are accumulated in the hardware buffer (word/sample mapping is
* hardware-format dependent).
*
********************************************************************************
* \subsubsection dmic_fifo_blocking_mode_example FIFO Blocking Mode Example
*
* In blocking mode the application periodically calls ::dmic_read to retrieve
* samples from the FIFO.
*
* \code
* dmic_buffer_context_t buf;
* int32_t timeout_ms = 100;
*
* buf.channel     = DMIC_CH_0;
* buf.buffer      = audio_buffer;
* buf.buffer_size = sizeof(audio_buffer);
*
* while (capture_active)
* {
*     dmic_read(instance, &buf, timeout_ms);
*     process_audio(buf.buffer, buf.available_bytes / 4U);
* }
* \endcode
*
* The ::dmic_read call blocks until the FIFO threshold condition occurs
* or sufficient data becomes available.
*
********************************************************************************
* \subsubsection dmic_fifo_interrupt_mode_example FIFO Interrupt Mode Example
*
* In interrupt-driven operation the application registers a callback and
* processes audio data whenever the FIFO threshold interrupt occurs.
*
* \code
* static void audio_cb(dmic_instance_en inst,
*                      uint8_t channel,
*                      dmic_event_en event,
*                      uint32_t offset,
*                      uint32_t size,
*                      void *user)
* {
*     if (event == DMIC_EVENT_ALMOST_FULL)
*     {
*         dmic_buffer_context_t buf;
*
*         buf.channel = channel;
*         buf.buffer  = audio_buffer;
*         buf.buffer_size = sizeof(audio_buffer);
*
*         dmic_read_nonblocking(inst, &buf);
*         process_audio(buf.buffer + buf.offset_bytes,
*                       buf.available_bytes / 4U);
*     }
* }
*
* dmic_register_callback(instance, audio_cb, NULL);
* dmic_start(instance);
* \endcode
*
* ::dmic_read_nonblocking returns immediately. If data is available, `buf` is
* populated with currently available data metadata/content; otherwise it
* returns ::DMIC_OK with `available_bytes` set to 0 if no data is currently
* available.
* In callback mode, transfer-ready notification is typically
* ::DMIC_EVENT_READ_COMPLETE. Some backends may additionally report raw FIFO
* level events (for example ::DMIC_EVENT_ALMOST_FULL). Raw FIFO events such as
* ::DMIC_EVENT_ALMOST_FULL and ::DMIC_EVENT_FULL are only reported if enabled
* through ::dmic_enable_interrupts.
* In DMA mode, transfer-ready callback notification is reported using
* ::DMIC_EVENT_READ_COMPLETE.
*
********************************************************************************
* \subsubsection dmic_fifo_latency_considerations FIFO Latency Considerations
*
* FIFO threshold configuration determines the latency and interrupt frequency.
*
* Example:
*
* \code
* sample_rate = 16000 Hz
* threshold   = 64 samples
*
* interrupt_interval = 64 / 16000
*                    ~= 4 ms
* \endcode
*
* Lower thresholds reduce latency but increase interrupt load.
* Higher thresholds reduce CPU interrupts but increase buffering latency.
*
* Applications should choose FIFO thresholds based on real-time processing
* requirements and CPU availability.
*
********************************************************************************
* \subsubsection dmic_blocking_vs_nonblocking Blocking vs Non-Blocking Operation
*
* The DMIC driver supports both blocking and non-blocking data retrieval models.
*
* **Blocking Mode**
*
* The application calls ::dmic_read and waits until the requested amount
* of audio data becomes available or the timeout expires.
* Timeout semantics:
* - timeout < 0 waits indefinitely.
* - timeout > 0 waits up to the specified timeout.
* - timeout == 0 performs a non-blocking query.
*
* Typical flow:
*
* \code
* dmic_start(instance);
*
* while (capture_active) {
*     dmic_read(instance, &buffer, timeout);
*     process_audio(buffer);
* }
* \endcode
*
* **Non-Blocking Mode**
*
* In non-blocking mode the application registers a callback using
* ::dmic_register_callback. The driver invokes the callback when DMA
* periods or FIFO thresholds are reached.
*
* Typical flow:
*
* \code
* dmic_register_callback(instance, audio_cb, user_ctx);
* dmic_start(instance);
*
* // audio_cb() processes data asynchronously
* \endcode
*
* This model is recommended for continuous streaming pipelines and
* real-time audio processing where low latency and deterministic
* scheduling are required.
*
* For a given DMIC instance, avoid mixing blocking and callback-driven
* streaming paths concurrently unless backend behavior explicitly supports it.
* Recommended policy: use one data-retrieval mode per instance at a time.
*
* Thread-safety: unless otherwise documented by the platform integration,
* concurrent ::dmic_read/::dmic_read_nonblocking calls on the same instance
* from multiple threads are not guaranteed to be thread-safe.
*
* Callback execution context is backend-dependent and may be ISR context or a
* deferred worker context; callback handlers should be written accordingly.
********************************************************************************

 /*******************************************************************************
  *                              Enumerations
  *******************************************************************************/
 /**
 * \defgroup group_dmic_enums Enumerated Types
 * \ingroup group_dmic_driver
 * \{
 * \brief Enumerated types for DMIC driver
 */

/**
* \brief DMIC event notifications.
*
* These values report asynchronous DMIC runtime events. API call failures are
* returned using \ref dmic_status_en and are distinct from these notifications.
* Event source notes:
* - Normal streaming callbacks use driver-level availability events
*   (::DMIC_EVENT_READ_COMPLETE, ::DMIC_EVENT_READ_PARTIAL_COMPLETE,
*   ::DMIC_EVENT_OVERFLOW, ::DMIC_EVENT_ERROR).
* - ::DMIC_EVENT_READ_NOT_READY indicates a non-blocking read attempted
*   when no data was available (for example FIFO immediate-read path).
* - Raw FIFO level events (::DMIC_EVENT_ALMOST_FULL, ::DMIC_EVENT_FULL) are
*   optional hardware-level indications. Backends that expose raw FIFO IRQ
*   causes may report them in callbacks in addition to transfer-ready events.
*/
typedef enum {
    DMIC_EVENT_NONE = 0x00,           /**< No event */
    DMIC_EVENT_OVERFLOW,              /**< Hardware/driver overflow indication */
    DMIC_EVENT_FULL,                  /**< Optional FIFO full indication; reported only when enabled by FIFO interrupt configuration */
    DMIC_EVENT_UNDERFLOW,             /**< Reserved for future playback/sink-style paths; not generated by current DMIC capture backend */
    DMIC_EVENT_ALMOST_FULL,           /**< Optional FIFO almost-full indication; reported only when enabled by FIFO interrupt configuration */
    DMIC_EVENT_MUTE_ENABLED,          /**< Mute enabled state changed */
    DMIC_EVENT_INVALID_CONFIG,        /**< Configuration issue notification */
    DMIC_EVENT_READ_COMPLETE,         /**< Primary transfer-ready event (DMA period/FIFO threshold complete) */
    DMIC_EVENT_READ_NOT_READY,        /**< Non-blocking read attempted with no ready data */
    DMIC_EVENT_READ_PARTIAL_COMPLETE, /**< Transfer-ready with less data than requested (primarily FIFO mode/backpressure) */
    DMIC_EVENT_ERROR                  /**< Generic runtime error event */
} dmic_event_en;

/*******************************************************************************
 *                              Enumerations
 *******************************************************************************/
/**
* \brief Error codes for DMIC module.
*/
typedef enum {
    DMIC_OK                     = 0,   /**< Operation completed successfully */
    DMIC_ERROR                  = 1,   /**< General error */
    DMIC_ERROR_TIMEOUT          = 2,   /**< Operation timed out */
    DMIC_ERROR_DATA_STUCK       = 3,   /**< Data stuck error */
    DMIC_ERROR_OVERFLOW         = 4,   /**< Overflow error */
    DMIC_ERROR_INVALID_GAIN     = 5,   /**< Invalid gain value */
    DMIC_ERROR_INVALID_BOOST    = 6,   /**< Invalid boost value */
    DMIC_ERROR_INVALID_CLK_DIV  = 7,   /**< Invalid clock divider */
    DMIC_ERROR_INVALID_PHASE    = 8,   /**< Invalid phase value */
    DMIC_ERROR_MUTE_STATE       = 9,   /**< Invalid mute state */
    DMIC_ERROR_NOT_CLEARED      = 10,  /**< Not cleared */
    DMIC_ERROR_INVALID_CONTEXT  = 11,  /**< Invalid DMIC instance */
    DMIC_ERROR_INVALID_PARAM    = 12,  /**< Invalid parameter */
    DMIC_ERROR_DMA_FAILED       = 13,  /**< DMA transfer failed */
    DMIC_ERROR_UNKNOWN          = 14,  /**< Unknown error */
    DMIC_ERROR_NOT_SUPPORTED    = 15,  /**< Operation or configuration not supported */
    DMIC_ERROR_INVALID_CONFIG   = 16   /**< Invalid runtime/configuration state */
} dmic_status_en;

/**
* \brief Decimation ratios for DMIC output.
*/
typedef enum {
    DMIC_DECIMATE_BY_64 = 64,  /**< 64x decimation */
    DMIC_DECIMATE_BY_32 = 32,  /**< 32x decimation */
    DMIC_DECIMATE_BY_16 = 16   /**< 16x decimation */
} dmic_decimation_ratio_en;

/**
* \brief DMIC Input Phase.
*/
typedef enum {
    DMIC_PHASE_POS_EDGE_ALIGN_NEG = 0x0,  /**< Positive edge aligned negative */
    DMIC_PHASE_NEG_EDGE_ALIGN_POS = 0x1,  /**< Negative edge aligned positive */
} dmic_in_phase_en;

/**
* \brief Microphone Gain Control.
*/
typedef enum {
    DMIC_GAIN_NEG_3DB   = 0x0,  /**< -3 dB gain */
    DMIC_GAIN_NEG_2_5DB = 0x1,  /**< -2.5 dB gain */
    DMIC_GAIN_NEG_2DB   = 0x2,  /**< -2 dB gain */
    DMIC_GAIN_NEG_1_5DB = 0x3,  /**< -1.5 dB gain */
    DMIC_GAIN_NEG_1DB   = 0x4,  /**< -1 dB gain */
    DMIC_GAIN_NEG_0_5DB = 0x5,  /**< -0.5 dB gain */
    DMIC_GAIN_0DB       = 0x6,  /**< 0 dB gain */
    DMIC_GAIN_POS_0_5DB = 0x7,  /**< +0.5 dB gain */
    DMIC_GAIN_POS_1DB   = 0x8,  /**< +1 dB gain */
    DMIC_GAIN_POS_1_5DB = 0x9,  /**< +1.5 dB gain */
    DMIC_GAIN_POS_2DB   = 0xA,  /**< +2 dB gain */
    DMIC_GAIN_POS_2_5DB = 0xB,  /**< +2.5 dB gain */
    DMIC_GAIN_POS_3DB   = 0xC   /**< +3 dB gain */
} dmic_gain_ctrl_en;

/**
* \brief Input boost levels.
*/
typedef enum {
    DMIC_BOOST_0DB  = 0x0,  /**< 0 dB boost */
    DMIC_BOOST_6DB  = 0x1,  /**< 6 dB boost */
    DMIC_BOOST_12DB = 0x2,  /**< 12 dB boost */
    DMIC_BOOST_18DB = 0x3,  /**< 18 dB boost */
    DMIC_BOOST_24DB = 0x4   /**< 24 dB boost */
} dmic_boost_en;

/**
* \brief FIFO interrupt mask configuration.
*/
typedef enum {
    DMIC_INT_AFULL = 0x1,  /**< Almost full interrupt */
    DMIC_INT_FULL  = 0x2,  /**< Full interrupt */
    DMIC_INT_OVER  = 0x4   /**< Overflow interrupt */
} dmic_int_en;

/**
* \brief DMIC HPF cutoff selector type.
*
* The exact value-to-register mapping is SoC specific and resolved through the
* platform cutoff map table.
*/
typedef uint32_t dmic_cutoff_freq_t;

/**
* \brief DMIC transfer mode capability bitmask.
*/
typedef enum {
    DMIC_TRANSFER_MODE_NONE = 0x0, /**< No transfer mode available */
    DMIC_TRANSFER_MODE_FIFO = 0x1, /**< Supports FIFO data path */
    DMIC_TRANSFER_MODE_DMA  = 0x2  /**< Supports DMA data path */
} dmic_transfer_mode_en;

/**
 * \brief DMIC buffer mode capability bitmask.
 *
 * Multi-channel capture uses interleaved layout.
 * Single-channel capture uses per-channel layout.
*/
typedef enum {
    DMIC_BUFFER_MODE_NONE          = 0x0, /**< No buffer mode available */
    DMIC_BUFFER_MODE_PER_CHANNEL   = 0x1, /**< Separate per-channel buffers */
    DMIC_BUFFER_MODE_INTERLEAVED   = 0x2  /**< Interleaved multi-channel buffer */
} dmic_buffer_mode_en;

/**
* \brief DMIC sample size selector.
*
* Current implementation transfers/stores samples in 32-bit memory words.
* 16-bit and 24-bit formats are 32-bit containerized in memory.
* API values identify logical sample formats; storage sizing follows the
* 32-bit container rule above. Samples may be stored in 32-bit memory
* containers depending on hardware packing requirements.
*/
typedef enum {
    DMIC_SAMPLE_16BIT = 2, /**< 16-bit sample */
    DMIC_SAMPLE_24BIT = 3, /**< 24-bit sample */
    DMIC_SAMPLE_32BIT = 4  /**< 32-bit sample */
} dmic_sample_size_en;


/** \} group_dmic_enums */

/*******************************************************************************
 *                             Type Definitions
 *******************************************************************************/
/**
 * \defgroup group_dmic_data_structures Data Structures
 * \ingroup group_dmic_driver
 * \{
 * \brief Data structures for DMIC driver
 */
/**
* \brief DMIC I/O configuration structure.
*
* Holds the I/O configuration parameters for DMIC operation including
* sample rate, polarity, channel swap, and input phase settings.
*/
typedef struct dmic_io_config_s {
    uint32_t        fs_Hz;              /**< Sample rate in Hz */
    uint32_t        pdm_clk_Hz;         /**< PDM clock rate in Hz */
    bool            polarity_reversal;  /**< Enable polarity reversal */
    bool            channel_swap;       /**< Enable channel swap */
    dmic_in_phase_en input_phase;        /**< Input phase configuration */
} dmic_io_config_t;

/**
* \brief DMIC channel configuration structure.
*
* Holds the channel configuration parameters including filter settings,
* power modes, and data transfer parameters.
*/
typedef struct dmic_channel_config_s {
    dmic_cutoff_freq_t hpf_cutoff_freq; /**< High-pass filter cutoff frequency enum */
    bool               enable;           /**< Enable/disable the channel */
    bool               enable_low_power; /**< Enable low power mode */
    bool               enable_ll_filter; /**< Enable low-latency filter */
    bool               enable_hpf;       /**< Enable high-pass filter */
    bool               enable_iir;       /**< Enable IIR filter */
} dmic_channel_config_t;

/**
 * \brief DMIC RX FIFO configuration structure.
 *
 * Holds the FIFO configuration parameters including almost-full threshold
 * and interrupt enable flags for various FIFO conditions.
 */
typedef struct dmic_fifo_config_s {
    bool               enable;                 /**< Enable/disable FIFO for channel */
    uint16_t           threshold;              /**< Almost-full threshold level (0-511) */
    bool               int_almost_full_enable; /**< Enable almost-full interrupt */
    bool               int_full_enable;        /**< Enable full FIFO interrupt */
    bool               int_overflow_enable;    /**< Enable overflow interrupt */
} dmic_fifo_config_t;

/**
 * \brief Generic DMA configuration.
 */
typedef struct dmic_dma_config_s {
    /* Linux-style runtime layout */
    void               *buffer;       /**< Required DMA-capable circular ring buffer for DMA mode */
    uint32_t           buffer_bytes;  /**< Total ring buffer size in bytes; non-zero, >= period_bytes, and multiple of period_bytes */
    uint32_t           period_bytes;  /**< Interrupt period size in bytes; non-zero, >= frame_bytes, multiple of frame_bytes */
    uint32_t           frame_bytes;   /**< Bytes per audio frame; non-zero and multiple of 4-byte sample containers; samples may be stored in 32-bit containers depending on hardware packing configuration */
} dmic_dma_config_t;

/**
 * \brief Unified DMIC data-path configuration.
 *
 * Use this structure with ::dmic_config_data_path to configure data path from
 * a single API.
 * Buffer layout policy:
 * - Single-channel capture uses per-channel layout.
 * - Multi-channel capture uses interleaved layout.
 *   Example: ch0_s0, ch1_s0, ch0_s1, ch1_s1, ...
 * The driver automatically selects interleaved mode when more than one
 * channel is active.
 */
typedef struct dmic_data_path_config_s {
    uint8_t              channel;        /**< DMIC channel index (SoC-defined; must be less than DMIC_CH_COUNT) */
    dmic_transfer_mode_en transfer_mode; /**< Selected transfer mode */
    union {
        dmic_dma_config_t  dma;           /**< DMA configuration */
        dmic_fifo_config_t fifo;          /**< FIFO configuration */
    } cfg;
} dmic_data_path_config_t;

/**
 * \brief DMIC buffer context structure
 *
 * Holds runtime buffer information for each DMIC channel including pointer,
 * size, sample count, and available-byte metadata.
 */
typedef struct dmic_buffer_context_s {
    uint8_t  channel;        /**< DMIC channel number */
    uint8_t *buffer;         /**< FIFO: application output buffer. DMA: same ring buffer configured through dmic_dma_config_t.buffer */
    uint32_t buffer_size;    /**< Total buffer size in bytes */
    uint32_t offset_bytes;   /**< Data offset in bytes. DMA mode: offset of ready DMA period inside the ring buffer. FIFO mode normally returns 0 */
    uint32_t available_bytes;/**< Number of bytes currently available from offset_bytes. A value of 0 indicates no data available in nonblocking mode */
} dmic_buffer_context_t;

/**
 * \brief DMIC instance capability description.
 *
 * This structure reports the static/runtime capabilities exposed by a DMIC
 * instance such as transfer paths, channel count, supported buffer models,
 * and max clock information.
 */
typedef struct dmic_capability_s {
    uint8_t          num_channels;   /**< Maximum supported channels for instance */
    uint32_t         transfer_modes; /**< Bitmask of \ref dmic_transfer_mode_en */
    uint32_t         buffer_modes;   /**< Bitmask of \ref dmic_buffer_mode_en */
    bool             has_fifo;       /**< true if FIFO API/data path is supported */
    bool             has_dma;        /**< true if DMA API/data path is supported */
    bool             has_hwvad;      /**< true if HWVAD controls are supported */
    bool             has_gain;       /**< true if per-channel gain control is supported */
    bool             has_boost;      /**< true if per-channel boost control is supported */
    bool             has_iir;        /**< true if IIR filtering is supported */
    uint32_t         clk_id;         /**< DMIC clock source ID (0 if unavailable) */
    uint32_t         max_clk_hz;     /**< Maximum supported/available DMIC clock in Hz (0 if unknown) */
} dmic_capability_t;


/**
 * \brief DMIC event callback function type.
 *
 * Callback function invoked for DMIC transfer-ready notifications and runtime
 * error conditions.
 *
 * \param instance   DMIC instance identifier
 * \param channel    DMIC channel index
 * \param event      Event code (typically ::DMIC_EVENT_READ_COMPLETE for
 *                   transfer-ready notification)
 * \param offset     Offset in bytes from the start of the active circular
 *                   capture buffer for transfer events
 * \param size       Data size in bytes for transfer events
 * \param user_data  Pointer to user-specific data
 *
 */
typedef void (*dmic_event_cb_t)(
    dmic_instance_en instance,
    uint8_t channel,
    dmic_event_en event,
    uint32_t offset,
    uint32_t size,
    void *user_data);

/** \} group_dmic_data_structures */

/*******************************************************************************
 *                             Function Prototypes
 *******************************************************************************/
/**
 * \defgroup group_dmic_functions General Functions
 * \ingroup group_dmic_driver
 * \{
 * \brief General functions for DMIC driver
 */

/*******************************************************************************
*                           Function Name: dmic_init
****************************************************************************//**
 *
 * Initialize the DMIC peripheral and internal driver structures.
 *
 * This function initializes the specified DMIC instance by setting up the
 * hardware, configuring internal data structures, and preparing the peripheral
 * for further configuration and use. It must be called before any other DMIC
 * operations such as setting the configuration or starting transfers.
 *
 * \param instance  DMIC instance identifier (e.g., DMIC0, DMIC1)
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK              : Initialization successful
 * - DMIC_ERROR_INVALID_CONTEXT : Invalid instance identifier
 *
*******************************************************************************/
INIT_CODE dmic_status_en dmic_init(dmic_instance_en instance);

/*******************************************************************************
*                     Function Name: dmic_get_capability
****************************************************************************//**
 *
 * Query capabilities of a DMIC instance.
 *
 * This function reports whether the instance supports FIFO and/or DMA paths,
 * channel count, buffer model support, maximum clock information,
 * gain/boost/IIR filter support, and other relevant capability fields.
 *
 * \param instance   DMIC instance identifier.
 * \param capability Pointer to capability output structure.
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : Capability query successful
 * - DMIC_ERROR_INVALID_PARAM  : Null capability pointer
 * - DMIC_ERROR_INVALID_CONTEXT: Invalid DMIC instance identifier
 *
*******************************************************************************/
dmic_status_en dmic_get_capability(dmic_instance_en instance, dmic_capability_t *capability);

/*******************************************************************************
*                    Function Name: dmic_config_channel
****************************************************************************//**
 *
 * Configure the channel settings for a given DMIC instance.
 *
 * This function sets up the channel configuration for a specified channel of the
 * given DMIC instance. It writes user-provided configuration values to the
 * internal context structure and prepares the channel for data conversion. This
 * function should be called before starting capture operations or transferring data
 * to hardware registers.
 *
 * \param instance   DMIC instance identifier (e.g., DMIC0, DMIC1)
 * \param channel    Channel number to configure
 * \param cfg        Pointer to the channel configuration structure \ref dmic_channel_config_t
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : Configuration successful
 * - DMIC_ERROR_INVALID_PARAM  : Null configuration pointer or invalid channel
 * - DMIC_ERROR_INVALID_CONTEXT: Invalid DMIC instance identifier
 *
*******************************************************************************/
dmic_status_en dmic_config_channel(dmic_instance_en instance, uint8_t channel,
    const dmic_channel_config_t* cfg);

/*******************************************************************************
*                        Function Name: dmic_configure_io
****************************************************************************//**
 *
 * Configure the I/O settings for a given DMIC instance.
 *
 * This function sets up the I/O configuration for the given DMIC instance.
 * It writes user-provided timing and polarity values to the internal context
 * structure and prepares the interface for capture. This function should be
 * called before starting capture operations or transferring data to hardware
 * registers.
 *
 * \param instance    DMIC instance identifier (e.g., DMIC0, DMIC1)
 * \param dmic_config  Pointer to the I/O configuration structure \ref dmic_io_config_t
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : Configuration successful
 * - DMIC_ERROR_INVALID_PARAM  : Null configuration pointer
 * - DMIC_ERROR_INVALID_CONTEXT: Invalid DMIC instance identifier
 *
*******************************************************************************/
dmic_status_en dmic_configure_io(dmic_instance_en instance, 
    const dmic_io_config_t* dmic_config);

/*******************************************************************************
*                     Function Name: dmic_enable_interrupts
****************************************************************************//**
 *
 * Enables specific interrupt sources.
 * 
 * This function enables interrupts represented by the provided bitmask.
 * Interrupt status is typically acknowledged in backend ISR flow and/or
 * through low-level interrupt acknowledge APIs where available.
 *
 * \param instance DMIC instance identifier.
 * \param mask Bitwise OR of \ref dmic_int_en values to enable.
 * \return Error type \ref dmic_status_en:
 * - DMIC_ERROR_INVALID_CONTEXT : Invalid DMIC instance identifier
 *
*******************************************************************************/
dmic_status_en dmic_enable_interrupts(dmic_instance_en instance, uint32_t mask /* bitmask of dmic_int_en */);

/*******************************************************************************
*                             Function Name: dmic_reset
****************************************************************************//**
 *
 * Reset the DMIC module and its associated components.
 *
 * This function resets the specified DMIC instance and its associated components, including:
 * - DMIC Interface
 * - Input channels for the selected instance
 * - Driver runtime/software state defaults
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK               : Reset successful
 *
*******************************************************************************/
dmic_status_en dmic_reset(dmic_instance_en instance);

/*******************************************************************************
*                           Function Name: dmic_enable
****************************************************************************//**
 *
 * Enable the specified DMIC instance.
 *
 * This function powers/enables the DMIC hardware interface for the given
 * instance. Streaming does not begin until ::dmic_start is called.
 * It should be called after all necessary configurations such as clock and
 * input-path setup are completed.
 *
 * \param instance   DMIC instance identifier (e.g., DMIC0, DMIC1)
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : DMIC enabled successfully
 * - DMIC_ERROR_INVALID_CONTEXT: Invalid DMIC instance identifier
 *
*******************************************************************************/
dmic_status_en dmic_enable(dmic_instance_en instance);

/*******************************************************************************
*                           Function Name: dmic_disable
****************************************************************************//**
 *
 * Disable the specified DMIC instance.
 *
 * This function disables the DMIC hardware interface for the given instance.
 * Stop-vs-disable semantics:
 * - ::dmic_stop is the streaming control API and, in current implementation,
 *   it also performs hardware disable as part of stop.
 * - ::dmic_disable is a direct hardware disable API.
 * Calling ::dmic_disable after a successful ::dmic_stop is allowed and
 * behaves as an idempotent no-op on already-disabled hardware state.
 * It is typically used during shutdown, reconfiguration, or power management
 * sequences.
 *
 * \param instance   DMIC instance identifier (e.g., DMIC0, DMIC1)
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : DMIC disabled successfully
 * - DMIC_ERROR_INVALID_CONTEXT: Invalid DMIC instance identifier
 *
*******************************************************************************/
dmic_status_en dmic_disable(dmic_instance_en instance);

/*******************************************************************************
*                         Function Name: dmic_isr
****************************************************************************//**
 *
 * Interrupt Service Routine (ISR) for the DMIC interface.
 *
 * This function handles interrupts triggered by the DMIC interface.
 * It retrieves the context for the specified DMIC instance and processes
 * the data. If the context is invalid, it returns an error.
 *
 * \param instance The DMIC instance identifier.
 * \return dmic_status_en Returns DMIC_ERROR_INVALID_CONTEXT if the context is
 * null, otherwise returns the result of the backend ISR handler.
 *
*******************************************************************************/
dmic_status_en dmic_isr(dmic_instance_en instance);

/*******************************************************************************
*                         Function Name: dmic_start
****************************************************************************//**
 *
 * Start the DMIC operation for the specified instance.
 *
 * This function starts capture/streaming for the given instance after it has
 * already been enabled and configured.
 *
 * Ensure that all required configurations are completed before calling this
 * function.
 *
 * \param instance   DMIC instance identifier (e.g., DMIC0, DMIC1)
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : DMIC started successfully
 * - DMIC_ERROR_INVALID_CONTEXT: Invalid or uninitialized DMIC instance
 *
*******************************************************************************/
dmic_status_en dmic_start(dmic_instance_en instance);

/*******************************************************************************
*                        Function Name: dmic_stop
****************************************************************************//**
 *
 * Stop the DMIC operation for the specified instance.
 *
 * This function stops capture/streaming for the given instance, halting
 * audio data capture.
 * Stop-vs-disable semantics:
 * - Current implementation performs stop + hardware disable in this API.
 * - After ::dmic_stop returns DMIC_OK, the instance is no longer capturing
 *   and is also hardware-disabled.
 * - To resume capture, call ::dmic_enable and then ::dmic_start.
 *
 * All active transfers will be terminated, and the interface will enter an idle
 * state. Current implementation also disables the DMIC hardware instance
 * (equivalent to stop + disable).
 *
 * \param instance   DMIC instance identifier (e.g., DMIC0, DMIC1)
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : DMIC stopped successfully
 * - DMIC_ERROR_INVALID_CONTEXT: Invalid DMIC instance identifier
 *
*******************************************************************************/
dmic_status_en dmic_stop(dmic_instance_en instance);

/*******************************************************************************
*                           Function Name: dmic_read
****************************************************************************//**
 *
 * Poll and read audio data for an instance.
 *
 * This API is intended for polling-based data collection.
 * In DMA mode, a successful read returns one completed period from the active
 * DMA ring buffer (zero-copy buffer contract applies).
 * Timeout behavior in DMA mode:
 * - timeout < 0: wait indefinitely for next completed period.
 * - timeout > 0: wait until timeout expires.
 * - timeout == 0: return immediately; if no completed period is available,
 *   return DMIC_OK with offset_bytes=0 and available_bytes=0.
 * In FIFO mode, depending on availability and backend policy, data may be
 * returned as a complete request or a partial chunk.
 *
 * \param instance DMIC instance identifier.
 * \param buf      Buffer descriptor. Caller provides channel/buffer/size and
 *                  receives filled data according to available_bytes. `buf->buffer_size`
 *                  is treated as maximum writable bytes and is not exceeded.
 *                  Size calculations must use 4 bytes per sample container.
 *                  In DMA mode, `buf->buffer` must reference the same DMA
 *                  ring buffer configured through ::dmic_dma_config_t.buffer.
 * \param timeout   Timeout in milliseconds. If timeout < 0, wait indefinitely.
 *
 * \return Error type \ref dmic_status_en.
 *
*******************************************************************************/
dmic_status_en dmic_read(dmic_instance_en instance, dmic_buffer_context_t *buf,
                        int32_t timeout);

/*******************************************************************************
*                      Function Name: dmic_read_nonblocking
****************************************************************************//**
 *
 * Non-blocking audio data query/read for an instance.
 *
 * This API checks for available captured data and returns immediately without
 * waiting.
 * - FIFO mode: performs an immediate read of currently available samples.
 * - DMA mode: same semantics as ::dmic_read(..., timeout=0) and returns
 *   immediately with available period data (or zero bytes if none are ready).
 *
 * \param instance DMIC instance identifier.
 * \param buf      Buffer descriptor to receive currently available data
 *                 information and payload metadata.
 *
* \return Error type \ref dmic_status_en.
* - DMIC_OK : Data was available and returned in \p buf, or no data was
*             available (indicated by `available_bytes == 0`).
*             In FIFO mode, if a callback is registered, the driver may also
*             report ::DMIC_EVENT_READ_NOT_READY for immediate no-data reads.
*
*******************************************************************************/
dmic_status_en dmic_read_nonblocking(dmic_instance_en instance,
                                    dmic_buffer_context_t *buf);

/*******************************************************************************
*                     Function Name: dmic_set_channel_volume
****************************************************************************//**
 *
 * Sets input volume for a channel.
 *
 * \param instance DMIC instance identifier.
 * \param channel Channel number.
 * \param volume_db Volume level in dB. The driver quantizes this value
 *                  to the nearest supported register step.
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : DMIC Volume Set successfully
 * - DMIC_ERROR_INVALID_PARAM  : Invalid channel
 *
*******************************************************************************/
dmic_status_en dmic_set_channel_volume(dmic_instance_en instance, 
    uint8_t channel, float volume_db);

/*******************************************************************************
*                  Function Name: dmic_set_channel_gain
****************************************************************************//**
 *
 * Sets microphone gain for a channel.
 *
 * \param instance DMIC instance identifier.
 * \param channel Channel number.
 * \param gain_ctrl Gain control setting.
 *
 *  \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : DMIC Gain Set successfully
 * - DMIC_ERROR_INVALID_PARAM  : Invalid channel
 * - DMIC_ERROR_INVALID_GAIN   : DMIC Gain Level Invalid
 *
*******************************************************************************/
dmic_status_en dmic_set_channel_gain(dmic_instance_en instance, 
    dmic_channel_en channel, dmic_gain_ctrl_en gain_ctrl);

/*******************************************************************************
*                     Function Name: dmic_set_channel_boost
****************************************************************************//**
 *
 * Sets digital boost level for a channel.
 *
 * \param instance DMIC instance identifier.
 * \param channel Channel number.
 * \param boost_level Boost setting value.
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : DMIC Boost Set successfully
 * - DMIC_ERROR_INVALID_PARAM  : Invalid channel
 * - DMIC_ERROR_INVALID_BOOST  : DMIC Boost Level Invalid
 *
*******************************************************************************/
dmic_status_en dmic_set_channel_boost(dmic_instance_en instance, 
    dmic_channel_en channel, dmic_boost_en boost_level);

/*******************************************************************************
*                   Function Name: dmic_register_callback
****************************************************************************//**
 *
 * Registers a callback for DMIC events.
 *
 * \param instance DMIC instance identifier.
 * \param callback User-defined callback function.
 * \param user_data User context to pass to callback.
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : Callback Registered
 *
*******************************************************************************/
dmic_status_en dmic_register_callback(dmic_instance_en instance, 
    dmic_event_cb_t event_cb, void* user_data);


/*******************************************************************************
*                    Function Name: dmic_config_data_path
****************************************************************************//**
 *
 * Unified data-path configuration API for FIFO or DMA.
 *
 * The API internally selects FIFO or DMA based on active backend
 * capability and applies the matching portion of \ref dmic_data_path_config_t.
 *
 * \param instance  DMIC instance identifier.
 * \param cfg       Pointer to unified data-path configuration.
 *
 * \return Error type \ref dmic_status_en:
 * - DMIC_OK                   : Configuration successful
 * - DMIC_ERROR_INVALID_PARAM  : Invalid argument(s)
 * - DMIC_ERROR_INVALID_CONTEXT: Invalid DMIC context/backend
 * - DMIC_ERROR_NOT_SUPPORTED  : Operation or option not supported in active backend
 *                               (including FIFO threshold and interrupt flags)
 * \note For DMA mode, invalid argument(s) include violating DMA memory,
 *       size, alignment, or descriptor/ring constraints documented above.
 *
*******************************************************************************/
dmic_status_en dmic_config_data_path(dmic_instance_en instance,
    const dmic_data_path_config_t *cfg);

/** \} group_dmic_functions */
/** \} group_dmic_driver */

#ifdef __cplusplus
}
#endif

#endif     /* DMIC_H */
