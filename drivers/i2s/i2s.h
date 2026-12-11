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

#ifndef I2S_DRIVER_H_
#define I2S_DRIVER_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "syna_device.h"
#include "i2s_registers.h"
#include "cache.h"
#include "logger.h" /* To Remove Once SEC1 Vaidation is completed */
#include "clk.h"

/*******************************************************************************
*                               Macro definitions
*******************************************************************************/
#define I2S_DMA_CHANNEL_INVALID   (0xFFFFFFFFU)

#ifndef I2S_TX_POOL_MAX_BLOCKS
#define I2S_TX_POOL_MAX_BLOCKS 4U
#endif

#ifndef I2S_TX_POOL_BLOCK_BYTES
#define I2S_TX_POOL_BLOCK_BYTES 8000U
#endif

/***************************************************************************//**
* \defgroup group_i2s_driver I2S
* \ingroup api_ref
* \addtogroup group_i2s_driver
* \{
*
* \details
*
* The I2S (Inter-IC Sound) driver provides a complete interface for audio and
* serial data streaming using industry-standard I2S protocol and common variants.
* The driver supports multiple hardware instances, flexible data formats, and
* both master and slave operation modes.
*
* The I2S interface can operate in several data format modes including standard
* I2S (MSB-first with WS transition before data), Left/Right Justified formats,
 * and TDM (Time Division Multiplexing) for multi-channel applications.
*
* Features:
* - Standard I2S, Left Justified, and Right Justified data formats

* - TDM (Time Division Multiplexing) for multi-channel operation
* - Master and Slave clock modes with independent bit and frame clock control
* - Configurable word sizes: 8, 16, 24, and 32 bits
* - Multi-channel support (mono, stereo, and multi-channel TDM)
* - Automatic DMA integration for efficient asynchronous data transfer
* - Asynchronous, callback-driven operation
* - Event-driven callback system for TX complete, RX complete, and error events
* - Configurable clock polarity and phase
*
* \note
 * The I2S driver uses a callback-based DMA architecture:
 *
 * - All data transfers are performed asynchronously using DMA
 * - Buffers are queued using ::i2s_write_async and ::i2s_read_async
 * - App-managed transfers use caller buffers directly, while driver-managed
 *   TX may copy or replicate data into an internal pool before submission
 * - Buffer ownership passes to the driver until completion
 * - Completion is signaled via registered callbacks
 * - This design minimizes CPU overhead and enables real-time streaming
 *   with deterministic latency
 *
 * \attention
 * **DMA Buffer Requirements:**
 * - Buffers must be allocated in a DMA-accessible memory region (typically SRAM; not flash, not tightly-coupled cache-only RAM, not memory-mapped peripherals).
 * - Buffers must be naturally aligned for the target DMA hardware (commonly 4, 8, or 16 bytes; see hardware manual for details).
 * - Buffers must not be allocated on the stack. Use static, global, or heap-allocated memory.
 * - If the system uses data/instruction caches, the caller is responsible for:
 *     - Cleaning (write-back) the cache for TX buffers before queuing (if not uncached memory).
 *     - Invalidating the cache for RX buffers after completion (if not uncached memory).
 *   The driver does not perform cache maintenance unless explicitly documented.
 * - Buffers must remain valid and DMA-safe for the entire duration of the transfer.
 * - Failure to meet these requirements may result in data corruption, missed transfers, or hard faults.
*
* \warning
* The I2S hardware operates as a continuous streaming interface. Changing
* configuration while the interface is running may result in data corruption,
* audio glitches, or synchronization loss. Software should always stop the
* interface using ::i2s_trigger with I2S_TRIGGER_STOP and verify the state is
* READY before reconfiguring. When operating in slave mode, ensure the external
* clock source is stable before starting the interface.
*
********************************************************************************
* \section group_i2s_configuration Configuration Considerations
********************************************************************************
* To initialize and operate the I2S driver:
*
* -# Call ::i2s_init to initialize the I2S instance hardware.
* -# DMA channel assignment is hardware-dependent and not part of the portable API. The driver will auto-allocate channels as needed, or consult platform-specific documentation for static assignment if required.
* -# Call ::i2s_configure to configure parameters for TX or RX direction (DMA auto-configured).
* -# Register buffer callback using ::i2s_register_buffer_callback to receive
*    completed buffers for processing or reuse.
* -# Optionally register event callback using ::i2s_register_callback for error
*    notification and state change events.
* -# Start the interface using ::i2s_trigger with I2S_TRIGGER_START command.
* -# Queue buffers for transfer using ::i2s_write_async and ::i2s_read_async.
*    Buffers are returned via callbacks when transfer completes.
* -# Monitor state using ::i2s_get_state.
* -# Stop the interface using ::i2s_trigger with I2S_TRIGGER_STOP before
*    reconfiguration or shutdown.
 * -# Call ::i2s_deinit to release all resources when done.
 *
 * \note
 *   \b Clocking Model (Hardware Considerations):
 *   - BCLK (bit clock) and LRCLK (frame clock) are calculated internally by the driver based on sample_rate, word_size, and channels.
 *   - MCLK (master clock) support is controlled via mclk_present, mclk_required, and mclk_ratio in the config struct. See MCLK note above.
 *   - If clock_mode = MASTER:
 *       - The driver attempts to derive BCLK and LRCLK from the main clock source using integer divisors (unless hardware supports fractional divisors or PLL).
 *       - Most hardware supports only integer divisors; if the requested sample rate cannot be generated exactly, the driver will use the closest supported rate or return an error (see below).
 *       - If the hardware supports fractional divisors or a fractional PLL, this is not currently configurable via the API; the driver will use hardware defaults or best match.
 *       - MCLK is generated at mclk_ratio × sample_rate if supported; not all hardware supports all ratios (e.g., 256fs, 384fs, 512fs).
 *   - If clock_mode = SLAVE:
 *       - The driver expects external BCLK/LRCLK (and optionally MCLK) to be provided.
 *       - Acceptable external clock frequency ranges and tolerances are hardware-dependent; consult the hardware manual for min/max rates and jitter tolerance.
 *       - The driver does not validate external clock quality; it is the application's responsibility to ensure clocks are within spec.
 *   - If the requested sample rate cannot be generated exactly (in master mode):
 *       - The driver will select the closest supported rate if possible, or return I2S_ERROR_NOT_SUPPORTED.
 *       - Applications should check the actual rate set via i2s_get_config after configuration.
 *   - bit_clk_gated:
 *       - When true, BCLK is only active during data transfer; when false, BCLK is continuous.
 *       - Some codecs and I2S devices require continuous BCLK/LRCLK (bit_clk_gated = false) for proper operation; enabling gating may violate I2S spec for such devices.
 *       - Only enable bit_clk_gated if you are certain your external device supports it (typically for power savings in embedded use).
 *   - Advanced clocking features (manual divisor selection, fractional PLL, external clock muxing) are not exposed in this API. For special requirements, contact the driver maintainer.
 *   - Always verify actual clock signals with an oscilloscope or logic analyzer when integrating with new hardware.
*
* \warning
* The I2S hardware operates as a continuous streaming interface. Changing
* configuration while the interface is running may result in data corruption,
* audio glitches, or synchronization loss. Software should always stop the
* interface using ::i2s_trigger with I2S_TRIGGER_STOP and verify the state is
* READY before reconfiguring. When operating in slave mode, ensure the external
* clock source is stable before starting the interface.
*
********************************************************************************
* \section group_i2s_callback_context Callback Execution Context and Concurrency Rules
********************************************************************************
* \note
* **Callback Execution Context:**
* - All I2S buffer and event callbacks (\ref i2s_buffer_callback_t, \ref i2s_event_callback_t) are invoked from interrupt context (ISR) unless otherwise noted for a specific platform.
* - Callbacks are executed at the priority of the I2S peripheral's DMA or data-ready interrupt.
* - Callbacks are not invoked from a dedicated driver thread or deferred work queue unless explicitly documented for a given port.
*
* **Reentrancy and API Calls from Callbacks:**
* - It is safe to call \ref i2s_write_async and \ref i2s_read_async from within a buffer callback to re-queue buffers (see usage examples).
* - All other API functions (configuration, trigger, deinit, etc.) must NOT be called from within a callback.
* - Callbacks must execute quickly and must not block, allocate memory, or perform lengthy processing.
* - If additional processing is required, defer work to a lower-priority thread or task.
*
* **Locking and Concurrency:**
* - The driver guarantees that callbacks for a given instance/direction (TX or RX) are never invoked concurrently (no reentrancy for the same direction).
* - However, TX and RX callbacks for the same instance may be invoked independently and may nest if both TX and RX interrupts occur simultaneously.
* - Applications must ensure that any shared data accessed from both TX and RX callbacks is protected (e.g., with atomic operations or critical sections).
* - Callbacks for different I2S instances may be invoked concurrently if multiple I2S peripherals generate interrupts at the same time.
*
* **Stack Usage and Priorities:**
* - Callbacks run on the interrupt stack of the I2S peripheral's DMA or data-ready interrupt.
* - Stack size is hardware- and RTOS-dependent; callbacks must use minimal stack and avoid recursion or large local variables.
* - The priority of the callback is determined by the I2S/DMA interrupt priority; avoid lengthy processing to prevent interrupt latency issues.
*
* **Summary Table:**
* | Context         | Callback Type         | API Calls Allowed         | Concurrency/Nesting         |
* |-----------------|----------------------|--------------------------|-----------------------------|
* | ISR (default)   | buffer/event         | i2s_write/read_async     | TX/RX may nest, not reentrant|
* | Thread (rare)   | (if ported)          | See port documentation   | Platform-specific           |
*
* For advanced use cases or porting to an RTOS with thread-based driver model, consult the platform-specific documentation or contact the driver maintainer.

* For continuous streaming applications:
*
* **Multi-buffer Queue**:
* - Pre-queue multiple buffers (typically 2-4) using ::i2s_read_async
* - As each buffer completes, the callback receives it for processing
* - Application re-queues the buffer to maintain continuous reception
* - This approach prevents gaps and RX overruns during callback processing
*
********************************************************************************
 * \section group_i2s_format_timing Audio Format Timing and Framing (Critical)
 ********************************************************************************
 * The I2S driver supports multiple serial audio formats (I2S, Left/Right Justified, TDM),
 * but not all timing/framing parameters are currently configurable. The following details
 * are critical for correct interoperability and must be verified against your hardware:
 *
 * **Standard I2S Format:**
 * - Frame sync (WS/LRCLK) is low for left channel, high for right channel.
 * - WS transitions one bit clock before MSB of left channel.
 * - Data is valid on the rising edge of bit clock (default; see bit_clk_inv).
 * - For mono (channels=1): Most hardware still outputs 2 slots per frame; right slot is zeroed/muted.
 *   True mono (single slot per frame) is not supported unless hardware provides a mode for this.
 *
 * **Left Justified Format:**
 * - WS transitions with MSB of left channel; data is left-aligned to WS edge.
 * - Otherwise, timing is as above.
 *
 * **Right Justified Format:**
 * - WS transitions just before LSB of right channel; data is right-aligned to WS edge.
 * - Otherwise, timing is as above.
 *
 * **TDM (Time Division Multiplexing):**
 * - Frame sync (FS) is typically a single bit clock wide (pulse) at start of frame, but some hardware uses 50% duty.
 * - Number of slots per frame is fixed by hardware or not currently configurable via this API.
 * - Only 'channels' field is configurable; it sets the number of active channels, not total slots.
 * - Slot width is assumed equal to word size; 24-bit samples in 32-bit slots is not directly supported unless hardware pads automatically.
 * - No support for slot mask, slot offset, or frame alignment in current config struct.
 *
 * **Slot Width vs Word Size:**
 * - The config struct only allows setting word_size; slot width is assumed to match word size.
 * - If your hardware requires 24-bit samples in 32-bit slots, ensure your hardware pads automatically, or use 32-bit word size and pack data accordingly.
 *
 * **Bit Clock Edge (bit_clk_inv):**
 * - By default, data is sampled on the rising edge of bit clock.
 * - Setting bit_clk_inv inverts the clock polarity, but does not change launch/sample edge semantics.
 * - If your hardware requires data to be launched/sampled on a specific edge, verify the actual behavior in the hardware manual.
 *
 * **Frame Sync Polarity and Pulse Width:**
 * - Not currently configurable; assumed to match standard for each format (see above).
 * - For TDM, frame sync is assumed to be a single bit clock pulse at start of frame.
 *
 * **TDM Slot Mask, Offset, and Alignment:**
 * - Not currently supported in config struct; all slots up to 'channels' are active, others are zeroed/muted.
 * - If your use case requires custom slot mapping, contact the driver maintainer.
 *
 * **Limitations and Recommendations:**
 * - The current API does not expose all timing/framing options required for advanced TDM or non-standard I2S modes.
 * - Always verify the actual wire protocol with a logic analyzer when integrating with external codecs or DSPs.
 * - If you require additional configurability (slot width, slot mask, frame sync width, etc.), file a feature request.
 *
* - Both directions operate independently with separate queues
* - Configure TX and RX separately using I2S_DIR_TX and I2S_DIR_RX
* - Queue TX buffers: i2s_write_async(tx_buf0), i2s_write_async(tx_buf1)
* - Queue RX buffers: i2s_read_async(rx_buf0), i2s_read_async(rx_buf1)
* - Start both: i2s_trigger(I2S_DIR_TX, I2S_TRIGGER_START); i2s_trigger(I2S_DIR_RX, I2S_TRIGGER_START)
* - Callbacks deliver completed buffers for each direction independently
*
* **Contiguous Buffer Strategy:**
* - Application manages a large ring buffer (e.g., 16KB)
* - Queue fixed-size chunks: i2s_read_async(&ringbuf[0], 2KB)
* - On callback, queue next chunk: i2s_read_async(&ringbuf[2KB], 2KB)
* - Application tracks read/write positions within the ring buffer
* - More memory efficient but requires careful pointer management
*
* \note
* - Multi-buffer approach is recommended for simplicity and safety
* - Minimum 2 buffers required to prevent underrun/overrun
* - Buffer size should be: (sample_rate × channels × word_size × duration) / 8
* - Example: 48kHz, stereo, 16-bit, 10ms = 48000 × 2 × 2 × 0.01 = 1920 bytes
*
********************************************************************************
* \section group_i2s_usage_examples Usage Examples
********************************************************************************
*
* \subsection i2s_app_managed_rx Application-Managed Multi-buffer RX (Recommended)
* \code
* #define NUM_RX_BUFFERS  3
* #define BUFFER_SIZE     2048
*
* uint8_t rx_buffers[NUM_RX_BUFFERS][BUFFER_SIZE];
*
* void rx_buffer_callback(i2s_instance_en inst, i2s_direction_en dir,
*                         void *buffer, size_t size, void *user_data)
* {
*     if (dir == I2S_DIR_RX) {
*         // Process received audio data
*         process_audio(buffer, size);
*
*         // Re-queue buffer to continue reception
*         i2s_read_async(inst, buffer, size);
*     }
* }
*
* void start_continuous_capture(void)
* {
*     i2s_config_t config = {
*         .data_format = I2S_FMT_STANDARD_I2S,
*         .clock_mode = I2S_MODE_MASTER,
*         .word_size = I2S_WORD_SIZE_16BIT,
*         .channels = 2,
*         .sample_rate = 48000,
*         .clock_config = {
*             .bit_clk_gated = false,
*             .bit_clk_inv = false,
*             .frame_clk_inv = false
*         },
*         .mclk_present = true,      // Set true if hardware can output MCLK
*         .mclk_required = true,     // Set true if codec/DAC requires MCLK
*         .mclk_ratio = 384,         // Example: 384fs (MCLK = 384 * sample_rate)
*         .block_size = BUFFER_SIZE,
 *         .num_blocks = 0,           // Application-managed buffers
 *         .enable_dma = true         // Auto-configure DMA
*     };
*
*     // Initialize and configure
*     i2s_init(I2S_INSTANCE_0);
*     i2s_configure(I2S_INSTANCE_0, I2S_DIR_RX, &config);
*     i2s_register_buffer_callback(I2S_INSTANCE_0, rx_buffer_callback, NULL);
*
*     // Pre-queue all buffers before starting
*     for (int i = 0; i < NUM_RX_BUFFERS; i++) {
*         i2s_read_async(I2S_INSTANCE_0, rx_buffers[i], BUFFER_SIZE);
*     }
*
*     // Start reception - DMA fills buffers continuously
*     i2s_trigger(I2S_INSTANCE_0, I2S_DIR_RX, I2S_TRIGGER_START);
* }
* \endcode
*
*
* \subsection i2s_contiguous_buffer Contiguous Ring Buffer (Memory Efficient)
* \code
* #define RING_BUFFER_SIZE  16384  // 16KB total
* #define CHUNK_SIZE        2048   // Queue 2KB at a time
*
* uint8_t ring_buffer[RING_BUFFER_SIZE];
* uint32_t write_offset = 0;
*
* void ring_callback(i2s_instance_en inst, i2s_direction_en dir,
*                    void *buffer, size_t size, void *user_data)
* {
*     // Process completed chunk
*     process_audio(buffer, size);
*
*     // Queue next chunk from ring buffer
*     write_offset = (write_offset + CHUNK_SIZE) % RING_BUFFER_SIZE;
*     i2s_read_async(inst, &ring_buffer[write_offset], CHUNK_SIZE);
* }
*
* void setup_ring_buffer_rx(void)
* {
*     i2s_config_t config = {
*         .data_format = I2S_FMT_STANDARD_I2S,
*         .clock_mode = I2S_MODE_MASTER,
*         .word_size = I2S_WORD_SIZE_16BIT,
*         .channels = 2,
*         .sample_rate = 48000,
*         .clock_config = { .bit_clk_gated = false, .bit_clk_inv = false, .frame_clk_inv = false },
*         .mclk_present = true,      // Set true if hardware can output MCLK
*         .mclk_required = true,     // Set true if codec/DAC requires MCLK
*         .mclk_ratio = 384,         // Example: 384fs (MCLK = 384 * sample_rate)
*         .block_size = CHUNK_SIZE,
 *         .num_blocks = 0,  // Application manages ring buffer
 *         .enable_dma = true  // Auto-configure DMA
*     };
*
*     i2s_init(I2S_INSTANCE_0);
*     i2s_configure(I2S_INSTANCE_0, I2S_DIR_RX, &config);
*     i2s_register_buffer_callback(I2S_INSTANCE_0, ring_callback, NULL);
*
*     // Pre-queue initial chunks
*     for (uint32_t i = 0; i < 3; i++) {
*         i2s_read_async(I2S_INSTANCE_0, &ring_buffer[i * CHUNK_SIZE], CHUNK_SIZE);
*     }
*     write_offset = 3 * CHUNK_SIZE;
*
*     i2s_trigger(I2S_INSTANCE_0, I2S_DIR_RX, I2S_TRIGGER_START);
* }
* \endcode
*
* \subsection i2s_full_duplex Full Duplex TX/RX
* \code
* #define BUFFER_SIZE  2048
* uint8_t tx_buf[3][BUFFER_SIZE];
* uint8_t rx_buf[3][BUFFER_SIZE];
*
* void duplex_callback(i2s_instance_en inst, i2s_direction_en dir,
*                      void *buffer, size_t size, void *user_data)
* {
*     if (dir == I2S_DIR_TX) {
*         // Prepare next TX buffer with audio data
*         prepare_tx_data(buffer, size);
*         i2s_write_async(inst, buffer, size);
*     } else if (dir == I2S_DIR_RX) {
*         // Process received audio
*         process_audio(buffer, size);
*         i2s_read_async(inst, buffer, size);
*     }
* }
*
void setup_full_duplex(void)
{
    i2s_config_t config = {
        .data_format = I2S_FMT_STANDARD_I2S,
        .clock_mode = I2S_MODE_MASTER,
        .word_size = I2S_WORD_SIZE_16BIT,
        .channels = 2,
        .sample_rate = 48000,
        .clock_config = { .bit_clk_gated = false, .bit_clk_inv = false, .frame_clk_inv = false },
        .mclk_present = true,      // Set true if hardware can output MCLK
        .mclk_required = true,     // Set true if codec/DAC requires MCLK
        .mclk_ratio = 256,         // Typical: 256fs (MCLK = 256 * sample_rate)
        .block_size = BUFFER_SIZE,
        .num_blocks = 0,
        .enable_dma = true         // Auto-configure DMA
    };

    i2s_init(I2S_INSTANCE_0);
    // Configure TX and RX independently
    i2s_configure(I2S_INSTANCE_0, I2S_DIR_TX, &config);
    i2s_configure(I2S_INSTANCE_0, I2S_DIR_RX, &config);
    i2s_register_buffer_callback(I2S_INSTANCE_0, duplex_callback, NULL);

    // Queue TX and RX buffers
    for (int i = 0; i < 3; i++) {
        prepare_tx_data(tx_buf[i], BUFFER_SIZE);
        i2s_write_async(I2S_INSTANCE_0, tx_buf[i], BUFFER_SIZE);
        i2s_read_async(I2S_INSTANCE_0, rx_buf[i], BUFFER_SIZE);
    }

    // Start TX and RX independently
    i2s_trigger(I2S_INSTANCE_0, I2S_DIR_TX, I2S_TRIGGER_START);
    i2s_trigger(I2S_INSTANCE_0, I2S_DIR_RX, I2S_TRIGGER_START);
}
* \endcode
*
********************************************************************************
*
* \defgroup group_i2s_enums Enumerated Types
* \brief Enumerated types for I2S driver
*
* \defgroup group_i2s_data_structures Data Structures
* \brief Data structures for the I2S driver.
*
* \defgroup group_i2s_functions Functions
* \brief Functions for the I2S driver.
*
* \}
*******************************************************************************/

/*******************************************************************************
*                               Enumerated Types
*******************************************************************************/

/**
 * \addtogroup group_i2s_enums
 * \{
 */
/**
 * \brief I2S return status codes.
 *
 * This enumeration defines various return and error codes used by
 * the I2S driver to indicate operation success, failure, and specific error conditions.
 */
typedef enum {
    I2S_OK = 0,                     /**< Operation successful */
    I2S_ERROR,                      /**< Generic error */
    I2S_ERROR_INVALID_PARAM,        /**< Invalid parameter */
    I2S_ERROR_NOT_READY,            /**< Driver not initialized or ready */
    I2S_ERROR_BUSY,                 /**< Resource busy or operation in progress */
    I2S_ERROR_TIMEOUT,              /**< Operation timed out */
    I2S_ERROR_NO_MEMORY,            /**< Out of memory or buffer space */
    I2S_ERROR_INVALID_STATE,        /**< Invalid state for requested operation */
    I2S_ERROR_UNDERRUN,             /**< TX buffer underrun error */
    I2S_ERROR_OVERRUN,              /**< RX buffer overrun error */
    I2S_ERROR_NOT_SUPPORTED,        /**< Feature or operation not supported */
    I2S_ERROR_HW_FAULT              /**< Hardware fault or communication error */
} i2s_status_en;

/**
 * \brief I2S Data Format selection.
 *
 * This enumeration defines the serial data format for I2S communication.
 * Different formats vary in timing relationships between data, bit clock,
 * and word select (frame sync) signals.
 */
typedef enum {
    I2S_FMT_STANDARD_I2S            = 0,  /**< Standard I2S format (MSB first, WS transition before data) */
    I2S_FMT_LEFT_JUSTIFIED          = 1,  /**< Left Justified format (MSB aligned with WS transition) */
    I2S_FMT_RIGHT_JUSTIFIED         = 2,  /**< Right Justified format (LSB aligned before WS transition) */
    I2S_FMT_TDM                     = 3   /**< TDM format (Time Division Multiplexing) */
} i2s_data_format_en;

/**
 * \brief I2S data format capability flags.
 *
 * Use these flags to describe supported data formats.
 * Multiple flags can be combined using bitwise OR.
 */
typedef enum {
    I2S_FMT_CAP_STANDARD_I2S        = (1 << 0), /**< Standard I2S format supported */
    I2S_FMT_CAP_LEFT_JUSTIFIED      = (1 << 1), /**< Left Justified format supported */
    I2S_FMT_CAP_RIGHT_JUSTIFIED     = (1 << 2), /**< Right Justified format supported */
    I2S_FMT_CAP_TDM                 = (1 << 3)  /**< TDM format supported */
} i2s_data_format_caps_en;

/**
 * \brief I2S Clock Mode selection.
 *
 * This enumeration defines whether the I2S controller operates as master
 * (generating clocks) or slave (receiving clocks from external source).
 */
typedef enum {
    I2S_MODE_MASTER                 = 0,  /**< Controller generates bit clock and frame clock */
    I2S_MODE_SLAVE                  = 1   /**< Controller receives bit clock and frame clock */
} i2s_clock_mode_en;

/**
 * \brief I2S transfer direction.
 *
 * This enumeration defines the data transfer direction for I2S operations.
 * Full duplex (simultaneous TX and RX) is not represented as a single direction value;
 * configure and operate TX and RX independently for full-duplex use cases.
 */
typedef enum {
    I2S_DIR_TX                      = 0,  /**< Transmit direction only */
    I2S_DIR_RX                      = 1,  /**< Receive direction only */
} i2s_direction_en;

/**
 * \brief I2S operational state.
 *
 * This enumeration represents the current operational state of an I2S channel.
 * State transitions follow a defined sequence: NOT_READY -> READY -> RUNNING
 * -> STOPPING -> READY. ERROR state may be entered from any state and requires
 * recovery using I2S_TRIGGER_PREPARE before returning to READY.
 */
typedef enum {
    I2S_STATE_NOT_READY             = 0,  /**< Not initialized or configured */
    I2S_STATE_READY                 = 1,  /**< Initialized and ready to start */
    I2S_STATE_RUNNING               = 2,  /**< Currently running (transmitting/receiving) */
    I2S_STATE_STOPPING              = 3,  /**< Stopping - draining buffers */
    I2S_STATE_ERROR                 = 4   /**< Error state - requires recovery */
} i2s_state_en;

/**
 * \brief I2S trigger commands.
 *
 * This enumeration defines commands to control I2S stream operation.
 * These commands change the operational state and control data flow.
 */
typedef enum {
    I2S_TRIGGER_START               = 0,  /**< Start transmission/reception */
    I2S_TRIGGER_STOP                = 1,  /**< Stop at end of current buffer */
    I2S_TRIGGER_PREPARE             = 2,  /**< Prepare after error recovery */
    I2S_TRIGGER_PAUSE               = 3,  /**< Pause transmission (can resume) */
    I2S_TRIGGER_RESUME              = 4   /**< Resume from pause */
} i2s_trigger_cmd_en;

/**
 * \brief I2S event types.
 *
 * This enumeration defines events that trigger callbacks. Multiple events
 * can be combined using bitwise OR for event masks.
 */
typedef enum {
    I2S_EVENT_TX_COMPLETE           = (1 << 0),  /**< TX buffer transfer complete */
    I2S_EVENT_RX_COMPLETE           = (1 << 1),  /**< RX buffer transfer complete */
    I2S_EVENT_TX_UNDERRUN           = (1 << 2),  /**< TX buffer underrun error */
    I2S_EVENT_RX_OVERRUN            = (1 << 3),  /**< RX buffer overrun error */
    I2S_EVENT_FRAME_ERROR           = (1 << 4),  /**< Frame synchronization error */
    I2S_EVENT_ERROR                 = (1 << 5)   /**< Generic hardware error */
} i2s_event_en;

/**
 * \brief I2S word size (bits per sample).
 *
 * This enumeration defines supported sample word sizes in bits.
 */
typedef enum {
    I2S_WORD_SIZE_8BIT              = 8,   /**< 8-bit samples */
    I2S_WORD_SIZE_16BIT             = 16,  /**< 16-bit samples */
    I2S_WORD_SIZE_24BIT             = 24,  /**< 24-bit samples */
    I2S_WORD_SIZE_32BIT             = 32   /**< 32-bit samples */
} i2s_word_size_en;

/**
 * \brief I2S word size capability flags.
 *
 * This enumeration defines bitmask flags for indicating supported word sizes
 * in hardware capabilities. Multiple flags can be combined using bitwise OR.
 */
typedef enum {
    I2S_WORD_SIZE_CAP_8BIT          = (1 << 0),  /**< 8-bit word size supported */
    I2S_WORD_SIZE_CAP_16BIT         = (1 << 1),  /**< 16-bit word size supported */
    I2S_WORD_SIZE_CAP_24BIT         = (1 << 2),  /**< 24-bit word size supported */
    I2S_WORD_SIZE_CAP_32BIT         = (1 << 3)   /**< 32-bit word size supported */
} i2s_word_size_caps_en;

/**
 * \brief Supported sample Rates.
 */
typedef enum {
    I2S_SAMPLE_RATE_8000 = 8000U,
    I2S_SAMPLE_RATE_11025 = 11025U,
    I2S_SAMPLE_RATE_12000 = 12000U,
    I2S_SAMPLE_RATE_16000 = 16000U,
    I2S_SAMPLE_RATE_22050 = 22050U,
    I2S_SAMPLE_RATE_24000 = 24000U,
    I2S_SAMPLE_RATE_32000 = 32000U,
    I2S_SAMPLE_RATE_44100 = 44100U,
    I2S_SAMPLE_RATE_48000 = 48000U,
    I2S_SAMPLE_RATE_64000 = 64000U,
    I2S_SAMPLE_RATE_88200 = 88200U,
    I2S_SAMPLE_RATE_96000 = 96000U,
    I2S_SAMPLE_RATE_176400 = 176400U,
    I2S_SAMPLE_RATE_192000 = 192000U,
    I2S_SAMPLE_RATE_384000 = 384000U
} i2s_sample_rate_en;

/**
 * \}
 */

/*******************************************************************************
*                               Type Definitions
*******************************************************************************/

/**
 * \addtogroup group_i2s_data_structures
 * \{
 */

/**
 * \brief I2S clock configuration structure.
 *
 * This structure contains clock-specific settings for the I2S interface.
 * These settings control clock gating and inversion of bit and frame clocks.
 */
typedef struct {
    bool                bit_clk_gated;    /**< true=gated (only during data), false=continuous */
    bool                bit_clk_inv;      /**< Invert bit clock polarity */
    bool                frame_clk_inv;    /**< Invert frame clock polarity */
} i2s_clock_mode_t;


/**
 * \brief I2S configuration structure.
 *
 * This structure contains complete configuration parameters for an I2S channel.
 * All fields must be properly initialized before passing to ::i2s_configure.
 *
 * \note Buffer configuration parameters (block_size, num_blocks) usage:
 *
 * **Multi-buffer Queue Mode (Driver-managed):**
 * - block_size: Size of each buffer (e.g., 2048 bytes)
 * - num_blocks: Number of buffers driver allocates (2-4 typical)
 * - Driver manages internal buffer pool and rotation
 * - Example: block_size=2048, num_blocks=3 â†’ driver allocates 3Ã—2KB buffers
 *
 * **Contiguous Buffer Mode (Application-managed):**
 * - block_size: Size of each chunk queued via i2s_read_async/i2s_write_async
 * - num_blocks: Set to 0 (driver does not allocate buffers)
 * - Application manages large ring buffer and queues chunks manually
 * - Example: block_size=2048, num_blocks=0 â†’ app provides 16KB ring buffer,
 *   queues 2KB chunks at offsets 0, 2KB, 4KB, etc.
 *
 * \note DMA is automatically configured based on sample rate, word size, and
 * channel count. Channels are auto-assigned by the driver.
 *
 * \note MCLK configuration:
 * - Set mclk_present/mclk_required to enable MCLK output when supported.
 * - Set mclk_ratio to the desired MCLK ratio; a value of 0 leaves hardware default.
 */
typedef struct {
    i2s_data_format_en  data_format;    /**< Data format (I2S, Left/Right Justified, TDM) */
    i2s_clock_mode_en   clock_mode;     /**< Clock mode (Master or Slave) */
    i2s_word_size_en    word_size;      /**< Number of bits per word (sample) */
    uint8_t             channels;       /**< Number of channels (1=mono, 2=stereo, >2=TDM) */
    uint32_t            sample_rate;    /**< Sample rate in Hz (e.g., 8000, 16000, 48000) */
    i2s_clock_mode_t    clock_config;   /**< Clock-specific configuration (gating, polarity) */
    bool                mclk_present;   /**< true if MCLK (master clock) output is available */
    bool                mclk_required;  /**< true if external device requires MCLK (ignored if not present) */
    uint16_t            mclk_ratio;     /**< MCLK to sample rate ratio (e.g., 256, 384, 512). Set 0 for auto or unused. */
    size_t              block_size;     /**< Block/buffer size for DMA transfers (in bytes) */
    uint8_t             num_blocks;     /**< Number of blocks to allocate (0=app-managed) */
    bool                enable_dma;     /**< Enable DMA-backed transfers (false=interrupt-driven) */
} i2s_config_t;

/**
 * \brief I2S capabilities structure.
 *
 * This structure reports hardware capabilities and limitations for an I2S instance.
 * Use ::i2s_get_capabilities to query instance-specific capabilities at runtime.
 */
typedef struct {
    uint32_t                formats;          /**< Supported data formats (bitmask of i2s_data_format_t) */
    bool                    master_mode;      /**< Can operate as clock master */
    bool                    slave_mode;       /**< Can operate as clock slave */
    uint8_t                 max_channels;     /**< Maximum number of channels supported */
    uint32_t                min_sample_rate;  /**< Minimum sample rate in Hz */
    uint32_t                max_sample_rate;  /**< Maximum sample rate in Hz */
    i2s_word_size_caps_en   word_sizes;       /**< Supported word sizes (bitmask of i2s_word_size_caps_en) */
} i2s_capabilities_t;

/**
 * \brief I2S memory interface operations.
 *
 * This structure defines the backend memory interface operations used by the
 * I2S driver to transfer audio data between memory and the I2S FIFO.
 *
 * The implementation can vary depending on the selected memory interface,
 * such as DMA or any future memory interface mechanism.
 *
 * The I2S core driver interacts with the memory interface only through
 * this abstraction layer, enabling backend pluggability without modifying
 * the core I2S logic.
 */
typedef struct
{
    i2s_status_en (*init)(void *backend);
    i2s_status_en (*submit)(void *backend, int channel, uint32_t addr, uint32_t size);
    i2s_status_en (*wait_complete)(void *backend, int channel, int timeout_ms);
    i2s_status_en (*clear)(void *backend, int channel);
    int (*get_channel)(void *backend, bool is_tx);
    int (*intr_status)(void *backend, int channel);
} i2s_mem_if_ops_t;

/**
 * \}
 */

/*******************************************************************************
*                               Callback Types
*******************************************************************************/

/**
 * \addtogroup group_i2s_functions
 * \{
 */

/**
 * \brief I2S event callback function type.
 *
 * This callback is invoked when an I2S event occurs (completion, error, etc.).
 *
 * \param instance      I2S instance that generated the event
 * \param direction     Transfer direction (TX or RX)
 * \param event         Event type (bitmask of i2s_event_en values)
 * \param user_data     User-provided context pointer
 */
typedef void (*i2s_event_cb_t)(i2s_instance_en instance, i2s_direction_en direction,\
                                i2s_event_en event,  void *user_data);

/**
 * \brief I2S buffer completion callback function type.
 *
 * This callback is invoked when a buffer transfer completes successfully.
 * It provides direct access to the completed buffer for processing or reuse.
 *
 * \param instance      I2S instance
 * \param direction     Transfer direction (TX or RX)
 * \param buffer        Pointer to completed buffer
 * \param size          Number of bytes transferred
 * \param user_data     User-provided context pointer
 */
typedef void (*i2s_buffer_cb_t)(i2s_instance_en instance, i2s_direction_en direction,\
                                    void *buffer, size_t size, void *user_data);

/*******************************************************************************
 *                             Function Prototypes
 *******************************************************************************/

/**
* \defgroup group_i2s_functions General Functions
* \ingroup group_i2s_driver
* \{
* \brief General functions for I2S driver
*/
/*******************************************************************************
*                          Function Name: i2s_init
****************************************************************************//**
 *
 * Initialize I2S instance.
 *
 * Initializes the specified I2S hardware instance and its associated
 * driver context. This function must be invoked before any configuration
 * or data transfer APIs are called for the given instance.
 *
 * The function performs basic peripheral reset, context initialization,
 * and prepares the hardware for subsequent configuration via
 * ::i2s_configure.
 *
 * \param instance
 * I2S instance identifier.
 *
 * \return \ref i2s_status_en
 * Status code indicating success or failure.
 *
 * \retval I2S_OK
 * Initialization successful.
 *
 * \retval I2S_ERROR_INVALID_PARAM
 * Invalid I2S instance.
 *
 * \retval I2S_ERROR_BUSY
 * Instance already initialized.
 *
 * \retval I2S_ERROR_HW_FAULT
 * Hardware initialization failed.
 *
*******************************************************************************/
INIT_CODE i2s_status_en i2s_init(i2s_instance_en instance);

/*******************************************************************************
*                          Function Name: i2s_get_fifo_depth
****************************************************************************//**
 *
 * Query FIFO depth for TX or RX direction.
 *
 * Retrieves the hardware FIFO depth (in words) for the specified
 * I2S instance and data direction.
 *
 * \param instance
 * I2S instance identifier.
 *
 * \param direction
 * Data direction (TX or RX).
 *
 * \param depth
 * Pointer to store the FIFO depth (in words).
 *
 * \return \ref i2s_status_en
 * Status code indicating success or failure.
 *
 * \retval I2S_OK
 * FIFO depth retrieved successfully.
 *
 * \retval I2S_ERROR_INVALID_PARAM
 * Invalid instance, direction, or depth pointer.
 *
 * \retval I2S_ERROR_NOT_READY
 * Instance not initialized.
 *
*******************************************************************************/
i2s_status_en i2s_get_fifo_depth(i2s_instance_en instance, i2s_direction_en direction,\
                                            uint32_t *depth);


/*******************************************************************************
*                          Function Name: i2s_set_fifo_depth
****************************************************************************//**
 *
 * Set FIFO depth used as the maximum submit size.
 *
 * Configures the maximum number of words that can be submitted
 * to the FIFO per transfer for the specified I2S instance and
 * direction. The configured depth must not exceed the period
 * size configured for the instance.
 *
 * \param instance
 * I2S instance identifier.
 *
 * \param direction
 * Data direction (TX or RX).
 *
 * \param depth_words
 * FIFO depth value in words.
 *
 * \return \ref i2s_status_en
 * Status code indicating success or failure.
 *
 * \retval I2S_OK
 * FIFO depth configured successfully.
 *
 * \retval I2S_ERROR_INVALID_PARAM
 * Invalid instance, direction, or depth value.
 *
 * \retval I2S_ERROR_NOT_READY
 * Instance not initialized.
 *
*******************************************************************************/
i2s_status_en i2s_set_fifo_depth(i2s_instance_en instance, i2s_direction_en direction,\
                                            uint32_t depth_words);

/*******************************************************************************
*                          Function Name: i2s_deinit
****************************************************************************//**
 *
 * Deinitialize I2S instance.
 *
 * Stops ongoing I2S operations, disables the peripheral, and resets
 * the internal driver context for the specified instance. After this
 * call, the instance must be reinitialized using ::i2s_init before
 * performing further configuration or data transfer operations.
 *
 * \param instance
 * I2S instance identifier.
 *
 * \return \ref i2s_status_en
 * Status code indicating success or failure.
 *
 * \retval I2S_OK
 * Deinitialization successful.
 *
 * \retval I2S_ERROR_PARAMETER
 * Invalid I2S instance.
 *
 * \retval I2S_ERROR_NOT_INITIALIZED
 * Instance not initialized.
 *
*******************************************************************************/
i2s_status_en i2s_deinit(i2s_instance_en instance);

/*******************************************************************************
*                          Function Name: i2s_intr_enable
****************************************************************************//**
 *
 * Enable or disable I2S interrupts.
 *
 * Configures the interrupt generation for the specified I2S instance.
 * This function enables or disables the interrupt at the peripheral
 * level based on the value of the \p enable parameter.
 *
 * \param id
 * I2S instance identifier.
 *
 * \param enable
 * Interrupt control flag.
 *  - 1 : Enable interrupts.
 *  - 0 : Disable interrupts.
 *
 * \return \ref i2s_status_en
 * Status code indicating success or failure.
 *
 * \retval I2S_OK
 * Interrupt configuration successful.
 *
 * \retval I2S_ERROR_INVALID_PARAM
 * Invalid I2S instance or parameter.
 *
 * \retval I2S_ERROR_NOT_READY
 * Instance not initialized.
 *
*******************************************************************************/
i2s_status_en i2s_intr_enable(i2s_instance_en id, int enable);

/*******************************************************************************
*                          Function Name: i2s_get_config
****************************************************************************//**
 *
 * Get I2S configuration.
 *
 * Retrieves the current configuration for the specified instance.
 *
 * \note Returned configuration reflects the most recent settings applied
 * via ::i2s_configure. Fields not tracked by hardware will reflect the
 * driver-side cached values.
 *
 * \param instance
 * I2S instance identifier.
 *
 * \param direction
 * I2S direction (TX or RX).
 *
 * \param config
 * Pointer to configuration structure to populate.
 *
 * \return \ref i2s_status_en
 * Status code indicating success or failure.
 *
 * \retval I2S_OK
 * Configuration returned successfully (scalar fields only).
 *
 * \retval I2S_ERROR_INVALID_PARAM
 * Invalid instance or config pointer.
 *
*******************************************************************************/
i2s_status_en i2s_get_config(i2s_instance_en instance, i2s_direction_en direction,
                             i2s_config_t *config);

/*******************************************************************************
*                          Function Name: i2s_get_capabilities
****************************************************************************//**
 *
 * Get I2S capabilities.
 *
 * Queries the hardware capabilities of the specified I2S instance.
 *
 * \param instance
 * I2S instance identifier.
 *
 * \param caps
 * Pointer to capabilities structure to populate.
 *
 * \return \ref i2s_status_en
 * Status code indicating success or failure.
 *
 * \retval I2S_OK
 * Capabilities returned successfully.
 *
 * \retval I2S_ERROR_INVALID_PARAM
 * Invalid instance or caps pointer.
 *
*******************************************************************************/
i2s_status_en i2s_get_capabilities(i2s_instance_en instance, i2s_capabilities_t *caps);

/*******************************************************************************
*                          Function Name: i2s_trigger
****************************************************************************//**
 *
 * Control I2S stream state.
 *
 * Issues a trigger command to control the operational state of the
 * specified I2S direction (TX or RX). Supported commands include
 * START, STOP, PAUSE, RESUME, and PREPARE.
 *
 * State transitions are validated against the current instance state.
 * Invalid transitions are rejected.
 *
 * \param instance
 * I2S instance identifier.
 *
 * \param direction
 * I2S direction (TX or RX).
 *
 * \param cmd
 * Trigger command (::i2s_trigger_cmd_en).
 *
 * \return \ref i2s_status_en
 *
 * \retval I2S_OK
 * Trigger command executed successfully.
 *
 * \retval I2S_ERROR_PARAMETER
 * Invalid instance, direction, or command.
 *
 * \retval I2S_ERROR_INVALID_STATE
 * Command not allowed in current state.
 *
*******************************************************************************/
i2s_status_en i2s_trigger(i2s_instance_en instance, i2s_direction_en direction,
                            i2s_trigger_cmd_en cmd);

/*******************************************************************************
*                          Function Name: i2s_register_callback
****************************************************************************//**
*
* Register or unregister I2S event callback.
*
* Registers a single event callback for the specified I2S instance.
* The callback is invoked on transfer completion, error conditions,
* or other driver-generated events.
*
* Only one callback may be active per instance. Passing NULL
* unregisters the currently registered callback.
*
* \param instance
* I2S instance identifier.
*
* \param callback
* Event callback function pointer. Set to NULL to unregister.
*
* \param user_data
* User-defined context pointer passed to the callback during invocation.
*
* \return \ref i2s_status_en
*
* \retval I2S_OK
* Callback registered or unregistered successfully.
*
* \retval I2S_ERROR_INVALID_PARAM
* Invalid instance.
*
* \retval I2S_ERROR_NOT_INITIALIZED
* Instance not initialized.
*
*******************************************************************************/
i2s_status_en i2s_register_callback(i2s_instance_en instance, i2s_event_cb_t callback,
                                    void *user_data);

/*******************************************************************************
*                          Function Name: i2s_register_buffer_callback
****************************************************************************//**
 *
 * Register or unregister buffer completion callback.
 *
 * Registers a callback function that is invoked when a transmit or
 * receive buffer transfer completes. The callback provides direct
 * access to the completed buffer for processing, reuse, or release.
 *
 * Only one buffer callback may be registered per instance.
 * Passing NULL unregisters the current callback.
 *
 * \param instance
 * I2S instance identifier.
 *
 * \param callback
 * Buffer completion callback function pointer.
 * Set to NULL to unregister.
 *
 * \param user_data
 * User-defined context pointer passed to the callback.
 *
 * \return \ref i2s_status_en
 *
 * \retval I2S_OK
 * Callback registered or unregistered successfully.
 *
 * \retval I2S_ERROR_INVALID_PARAM
 * Invalid instance.
 *
 * \retval I2S_ERROR_NOT_INITIALIZED
 * Instance not initialized.
 *
*******************************************************************************/
i2s_status_en i2s_register_buffer_callback(i2s_instance_en instance, i2s_buffer_cb_t callback,
                                           void *user_data);

/*******************************************************************************
*                          Function Name: i2s_config
****************************************************************************//**
 *
 * Configure I2S module parameters.
 *
 * Applies configuration parameters to the active I2S direction
 * (TX or RX) of the given instance.
 *
 * \param id
 * I2S instance identifier.
 *
 * \param direction
 * I2S direction (TX or RX).
 *
 * \param cfg
 * Pointer to I2S configuration structure.
 *
 * \return \ref i2s_status_en
 *
 * \retval I2S_OK
 * Configuration applied successfully.
 *
 * \retval I2S_ERROR_INVALID_PARAM
 * Invalid instance, module, or NULL configuration pointer.
 *
 * \retval I2S_ERROR_INVALID_STATE
 * Instance not initialized or module in active state.
 *
 * \retval I2S_ERROR_NOT_SUPPORTED
 * Unsupported configuration parameter.
 *
*******************************************************************************/
/**
 * \brief Configure I2S (clock + bit clock + mode + format).
 *
 * Wrapper that applies clock tree, bit clock divider, mode select, and
 * format/config settings in one call.
 *
 * \param id             I2S instance identifier.
 * \param direction      I2S direction (TX or RX).
 * \param cfg            I2S configuration structure.
 * \return \ref i2s_status_en
 */
i2s_status_en i2s_configure(i2s_instance_en id, i2s_direction_en direction,
                            const i2s_config_t *cfg);

/*******************************************************************************
*                          Function Name: i2s_write_async
****************************************************************************//**
 *
 * Write data to the I2S transmitter asynchronously (buffered copy).
 *
 * Copies the provided data into the internal TX buffer. The caller must
 * start streaming separately via ::i2s_trigger with ::I2S_TRIGGER_START.
 * During streaming, this API can be called from the TX buffer callback to
 * refill the completed buffer for the next transfer.
 *
 * \param instance
 * I2S instance identifier.
 *
 * \param buffer
 * Pointer to the source buffer.
 *
 * \param size
 * Size of the buffer in bytes.
 *
 * \return \ref i2s_status_en
 *
 * \retval I2S_OK
 * Buffer queued successfully for transmission.
 *
 * \retval I2S_ERROR_INVALID_PARAM
 * Invalid instance or buffer parameters.
 *
 * \retval I2S_ERROR_INVALID_STATE
 * I2S module not in READY or RUNNING state.
 *
 * \retval I2S_ERROR_NO_MEMORY
 * No space available in the transmit queue.
 *
*******************************************************************************/
i2s_status_en i2s_write_async(i2s_instance_en instance, const void *buffer, size_t size);

/*******************************************************************************
*                          Function Name: i2s_read_async
****************************************************************************//**
 *
 * Queue a receive buffer for asynchronous RX.
 *
 * Provides a pre-allocated buffer for non-blocking reception. The buffer must
 * remain valid until the registered buffer callback signals completion.
 *
 * \param instance
 * I2S instance identifier.
 *
 * \param buffer
 * Pointer to the receive buffer.
 *
 * \param size
 * Size of the buffer in bytes.
 *
 * \return \ref i2s_status_en
 *
 * \retval I2S_OK
 * Buffer queued successfully for reception.
 *
 * \retval I2S_ERROR_INVALID_PARAM
 * Invalid instance or buffer parameters.
 *
 * \retval I2S_ERROR_INVALID_STATE
 * I2S module not in READY or RUNNING state.
 *
 * \retval I2S_ERROR_NO_MEMORY
 * No space available in the receive queue.
 *
*******************************************************************************/
i2s_status_en i2s_read_async(i2s_instance_en instance, void *buffer, size_t size);

/*******************************************************************************
*                          Function Name: i2s_get_state
****************************************************************************//**
 *
 * Get the current state of the I2S driver for a specific direction.
 *
 * Returns the internal driver state associated with the specified
 * I2S instance and data direction (TX or RX). This can be used by
 * the application to determine whether the driver is idle, running,
 * or in an error condition before initiating new operations.
 *
 * The returned state reflects the status of the transfer engine
 * maintained by the driver and may be used for synchronization
 * or flow control in higher-level application logic.
 *
 * \param instance
 * I2S instance identifier.
 *
 * \param direction
 * Data direction for which the state is requested (TX or RX).
 *
 * \return \ref i2s_state_en
 *
 * \retval I2S_STATE_IDLE
 * No active transfer in the specified direction.
 *
 * \retval I2S_STATE_READY
 * I2S direction is configured and ready for transfer.
 *
 * \retval I2S_STATE_RUNNING
 * A transfer is currently in progress.
 *
 * \retval I2S_STATE_ERROR
 * The driver encountered an error condition.
 *
*******************************************************************************/
i2s_state_en i2s_get_state(i2s_instance_en instance, i2s_direction_en direction);

/*******************************************************************************
*                          Function Name: i2s_flush
****************************************************************************//**
 *
 * Flush the I2S FIFO and reset transfer state for a direction.
 *
 * Clears the hardware FIFO and resets the internal driver transfer
 * state associated with the specified direction (TX or RX). This
 * operation discards any pending or partially transferred data and
 * prepares the direction for a fresh transfer sequence.
 *
 * This function can be used to recover from underrun/overrun
 * conditions or to ensure that stale data does not remain in the
 * FIFO before starting a new transfer.
 *
 * \note
 * Flushing during an active transfer may result in data loss.
 * Applications should ensure that the transfer is stopped or
 * in an appropriate state before invoking this API.
 *
 * \param instance
 * I2S instance identifier.
 *
 * \param direction
 * Data direction to flush (TX or RX).
 *
 * \return \ref i2s_status_en
 *
 * \retval I2S_OK
 * FIFO and transfer state successfully flushed.
 *
 * \retval I2S_ERROR_INVALID_PARAM
 * Invalid instance or direction parameter.
 *
 * \retval I2S_ERROR_INVALID_STATE
 * I2S module not initialized or not in a valid state.
 *
*******************************************************************************/
i2s_status_en i2s_flush(i2s_instance_en instance, i2s_direction_en direction);

#if CONFIG_MODULE_DMA_ENABLED
/*******************************************************************************
*                          Function Name: i2s_set_dma_instance
****************************************************************************//**
 *
 * Configure DMA instance for the I2S peripheral.
 *
 * Associates a DMA controller instance with the specified I2S instance.
 * This configuration enables the I2S driver to use the selected DMA
 * instance for data transfers in DMA mode.
 *
 * \param id
 * I2S instance identifier.
 *
 * \param dma_instance
 * DMA instance to be used for I2S transfers.
 *
 * \return \ref i2s_status_en
 * Status code indicating success or failure.
 *
 * \retval I2S_OK
 * DMA instance configured successfully.
 *
 * \retval I2S_ERROR_INVALID_PARAM
 * Invalid I2S instance or DMA instance.
 *
 * \retval I2S_ERROR_NOT_READY
 * I2S instance not initialized.
 *
*******************************************************************************/
i2s_status_en i2s_set_dma_instance(i2s_instance_en id, dma_instance_en dma_instance);

#endif

/**  \} group_i2s_functions */
/** \} group_i2s_driver */

#ifdef __cplusplus
}
#endif

#endif /* I2S_H_ */
