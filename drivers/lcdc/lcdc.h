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
* \file    lcdc.h
*
* \brief   This file contains the API definitions and data structures for the
*          LCDC driver.
*
*/

#ifndef _LCDC_H_
#define _LCDC_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

/***************************************************************************//**
* \defgroup group_lcdc_driver LCDC Driver
* \ingroup  api_ref
* \{
*
* The LCDC driver provides a comprehensive API
* for managing the display hardware on Synaptics MCUs. It supports various
* display formats, resolutions, frame synchronization modes, and power management.
*
* \section group_lcdc_features Key Features
* - 1BPP pixel formats support
* - Configurable display timing and resolution
* - Frame buffer queue management for efficient display updates
* - BCM buffer pool management
* - Interrupt handling and frame synchronization
* - Power state management (suspend/resume)
* - Display content scaling support (horizontal, vertical, or both)
*
* \section group_lcdc_api_organization API Organization
* - Device Management
*       - lcdc_create(), lcdc_deinitialize()
*       - lcdc_start(), lcdc_stop_display()
* - Frame Operations
*       - lcdc_display_frame()
*       - lcdc_recycle_frame()
* - Power Management
*       - lcdc_suspend(), lcdc_resume()
* - Status and Statistics
*       - lcdc_get_interrupt_count()
*
* \section group_lcdc_usage Typical Usage
* 1. Call lcdc_create() to initialize the device and allocate display configuration.
* 2. Customize the display configuration as needed (format, timing, polarity, etc.).
* 3. Call lcdc_start() with the configured settings to begin display operations.
* 4. Submit frame buffers using lcdc_display_frame() to update the display.
* 5. Recycle completed frames using lcdc_recycle_frame() for buffer reuse.
* 6. Manage power transitions with lcdc_suspend() and lcdc_resume().
* 7. Call lcdc_stop_display() and lcdc_deinitialize() when shutting down the display.
*
* \note
* For detailed register descriptions and hardware specifications, refer to
* the device Technical Reference Manual.
*
*/

/*******************************************************************************
*                              Macro Definitions
*******************************************************************************/

/** \brief LCDC power state selector used to hand off display ownership. */
#define LCDC_POWER_SUSPEND          1
/** \brief LCDC power state selector used to resume display ownership. */
#define LCDC_POWER_RESUME           2

/***************************************************************************//**
* \defgroup group_lcdc_enums Enumerated Types
* \ingroup group_lcdc_driver
* \{ 
* \brief Enumerated types for LCDC driver configuration.
*/

/***************************************************************************//**
*                              Enumerations
 ******************************************************************************/

/**
 * \brief LCDC operation result codes.
 *
 * This enumeration defines the return codes for LCDC API functions
 * indicating success or various error conditions.
 */
typedef enum {
    MV_LCDC_OK             = 0x0000,   /**< Success. */
    MV_LCDC_ENOTIMPL       = 0x0001,   /**< Function/feature not implementated. */
    MV_LCDC_EBADPARAM      = 0x0002,   /**< Function parameter error. */
    MV_LCDC_ENOMEM         = 0x0003,   /**< Not enough memory. */
    MV_LCDC_ENODEV         = 0x1001,   /**< No device. */
    MV_LCDC_EBADCALL       = 0x1002,   /**< channel not connected to DV. */
    MV_LCDC_EUNSUPPORT     = 0x1003,   /**< plane not connected in configuration. */
    MV_LCDC_ECMDQFULL      = 0x1005,   /**< Command Queue is full. */
    MV_LCDC_EFRAMEQFULL    = 0x1006,   /**< Frame Queue is full. */
    MV_LCDC_EBCMBUFFULL    = 0x1007,   /**< BCM Buffer is full. */
    MV_LCDC_EVBIBUFFULL    = 0x1008,   /**< VBI Buffer is full. */
} MV_LCDC_ERROR;

/**
 * \brief Pixel format enumeration.
 *
 * Supported color formats for frame buffer data.
 */
enum lcdc_pix_fmt {
    LCDC_PIXFMT_ARGB32,    /**< 32-bit ARGB with alpha channel. */
    LCDC_PIXFMT_ARGB32_PM, /**< 32-bit ARGB premultiplied alpha. */
    LCDC_PIXFMT_RGB565,    /**< 16-bit RGB 5:6:5 format. */
    LCDC_PIXFMT_RGB888,    /**< 24-bit RGB 8:8:8 format. */
    LCDC_PIXFMT_YUV444,    /**< YUV 4:4:4 format. */
    LCDC_PIXFMT_YUV422,    /**< YUV 4:2:2 format. */
    LCDC_PIXFMT_YUV422_SP, /**< YUV 4:2:2 semi-planar format. */
    LCDC_PIXFMT_YUV420_SP, /**< YUV 4:2:0 semi-planar format. */
    LCDC_PIXFMT_1BPP,      /**< 1-bit per pixel monochrome format. */
    LCDC_PIXFMT_MAX        /**< Maximum pixel format count. */
};

/**
 * \brief Pixel ordering enumeration.
 *
 * Specifies the byte order for RGB/BGR data within pixels.
 */
#define LCDC_PIX_ORDER_MAX 4
enum lcdc_pix_order {
    LCDC_PIXORDER_XRGB = 0, /**< XRGB component order. */
    LCDC_PIXORDER_XBGR = 1, /**< XBGR component order. */
    LCDC_PIXORDER_RGBX = 2, /**< RGBX component order. */
    LCDC_PIXORDER_BGRX = 3, /**< BGRX component order. */
    LCDC_PIXORDER_MAX       /**< Maximum pixel order count. */
};

/**
 * \brief RGB format configuration enumeration.
 *
 * Predefined RGB color format configurations.
 */
typedef enum {
    RGB888_CONFIG1, /**< RGB888 configuration variant 1. */
    RGB565_CONFIG1, /**< RGB565 configuration variant 1. */
    RGB565_CONFIG2, /**< RGB565 configuration variant 2. */
    RGB565_CONFIG3, /**< RGB565 configuration variant 3. */
    RGB666_CONFIG1, /**< RGB666 configuration variant 1. */
    RGB666_CONFIG2  /**< RGB666 configuration variant 2. */
} lcdc_format_t;

/**
 * \brief RGB component swap configuration enumeration.
 *
 * Controls whether to swap RGB to BGR order for the display output.
 */
typedef enum {
    LCDC_SWAP_NONE = 0, /**< No swapping, use RGB order. */
    LCDC_SWAP_BGR       /**< Swap to BGR order. */
} lcdc_swap_config_t;

/**
 * \brief Frame synchronization type enumeration.
 *
 * Specifies the type of sync signal used for frame updates.
 */
typedef enum {
    FRAME_SYNC_VSYNC,      /**< Vertical sync (VSYNC) based synchronization. */
    FRAME_SYNC_TE,         /**< Tearing Effect (TE) based synchronization. */
    FRAME_SYNC_FRAME_DONE  /**< Frame done interrupt based synchronization. */
} frame_sync_type_t;

/** \} */  /* end of group_lcdc_enums */

/*******************************************************************************
*                              Data Structures
*******************************************************************************/

/**
* \defgroup group_lcdc_structures Data Structures
* \ingroup group_lcdc_driver
* \{
* \brief Data structure definitions for LCDC driver.
*/

/**
 * \brief LCD signal polarity configuration.
 *
 * Defines the active polarity for sync signals and pixel clock.
 */
typedef struct {
    uint8_t hsync_active_high    : 1;  /**< 1 = HSYNC active high, 0 = active low. */
    uint8_t vsync_active_high    : 1;  /**< 1 = VSYNC active high, 0 = active low. */
    uint8_t de_active_high       : 1;  /**< 1 = Data Enable active high, 0 = active low. */
    uint8_t pclk_active_rising   : 1;  /**< 1 = rising edge active, 0 = falling edge. */
} lcdc_polarity_config_t;

/**
 * \brief Horizontal or vertical sync pulse timing configuration.
 *
 * Defines timing parameters for synchronization signals.
 */
typedef struct {
    uint16_t pulse_width;   /**< Sync pulse width in pixels/lines. */
    uint16_t back_porch;    /**< Back porch duration in pixels/lines. */
    uint16_t front_porch;   /**< Front porch duration in pixels/lines. */
} lcdc_sync_timing_t;

/**
 * \brief Complete LCDC display timing configuration.
 *
 * Specifies resolution, pixel clock, and synchronization timing parameters.
 */
typedef struct {
    uint16_t width;               /**< Active display width in pixels. */
    uint16_t height;              /**< Active display height in pixels. */

    lcdc_sync_timing_t hsync;     /**< Horizontal sync timing configuration. */
    lcdc_sync_timing_t vsync;     /**< Vertical sync timing configuration. */

    uint32_t pixel_clock_hz;      /**< Pixel clock frequency in Hz. */
} lcdc_timing_t;

/**
 * \brief Main LCDC display configuration structure.
 *
 * Contains all configuration parameters for LCDC display operations.
 */
typedef struct {
    lcdc_format_t format;                  /**< Color format and bit packing. */
    lcdc_swap_config_t swap_mode;          /**< RGB/BGR swap control. */
    bool color_invert;                     /**< Enable color inversion. */
    uint32_t background_color;             /**< Background color in RGB565 format. */
    lcdc_polarity_config_t polarity;       /**< Signal polarity configuration. */
    frame_sync_type_t frame_sync_type;     /**< Frame sync mode. */
    lcdc_timing_t timing;                  /**< Resolution and timing information. */
    unsigned int position;                 /**< Display position: lower 16bit x, upper 16bit y. */
    uint32_t color_1bpp_0;                 /**< 1BPP color for bit value 0 (24-bit RGB). */
    uint32_t color_1bpp_1;                 /**< 1BPP color for bit value 1 (24-bit RGB). */
} lcdc_display_config_t;

/**
 * \brief LCDC device handle (opaque).
 *
 * Holds the complete runtime state, configuration, and resources for an LCDC instance.
 */
typedef struct lcdc_device lcdc_device_t;

/**
 * \brief LCDC scaling mode enumeration.
 *
 * Specifies which dimensions to apply scaling to.
 */
typedef enum {
    LCDC_SCALE_NONE = 0,  /**< No scaling. */
    LCDC_SCALE_H,         /**< Horizontal scaling only. */
    LCDC_SCALE_V,         /**< Vertical scaling only. */
    LCDC_SCALE_HV         /**< Both horizontal and vertical scaling. */
} lcdc_scale_mode_t;

/** \} */  /* end of group_lcdc_structures */

/*******************************************************************************
*                              Public Functions
*******************************************************************************/

/**
* \defgroup group_lcdc_functions Public Functions
* \ingroup group_lcdc_driver
* \{
* \brief Public API functions for LCDC driver.
*/

/*******************************************************************************
*                          Function Name: lcdc_create
****************************************************************************//**
*
* Creates and initializes an LCDC device instance. Allocates memory for the
* LCDC device handle and display configuration, initializing them with
* default values.
*
* \param dev
* Pointer to device handle pointer (will be allocated).
*
* \param dCfg
* Pointer to display config pointer (will be allocated).
*
* \return MV_LCDC_OK on success, MV_LCDC_ENOMEM if memory allocation fails.
*
*******************************************************************************/
int lcdc_create(lcdc_device_t **dev, lcdc_display_config_t **dCfg);

/*******************************************************************************
*                           Function Name: lcdc_start
****************************************************************************//**
*
* Starts LCDC operation with the specified display configuration.
* Initializes the LCDC hardware and begins display operations using
* the provided configuration.
*
* \param dev
* LCDC device handle.
*
* \param config_out
* Display configuration to apply.
*
* \return None.
*
*******************************************************************************/
void lcdc_start(lcdc_device_t *dev, lcdc_display_config_t *config_out);

/*******************************************************************************
*                       Function Name: lcdc_stop_display
****************************************************************************//**
*
* Stops LCDC display operations. Halts the LCDC hardware and terminates
* display updates.
*
* \param dev
* LCDC device handle.
*
* \return None.
*
*******************************************************************************/
void lcdc_stop_display(lcdc_device_t *dev);

/*******************************************************************************
*                       Function Name: lcdc_deinitialize
****************************************************************************//**
*
* Deinitializes the LCDC device and frees associated resources. Releases
* all memory and resources allocated for the LCDC device and display
* configuration.
*
* \param dev
* LCDC device handle.
*
* \param dCfg
* Display configuration handle.
*
* \return None.
*
*******************************************************************************/
void lcdc_deinitialize(lcdc_device_t *dev, lcdc_display_config_t *dCfg);

/*******************************************************************************
*                      Function Name: lcdc_display_frame
****************************************************************************//**
*
* Submits a frame buffer for display. Enqueues the specified frame buffer for
* rendering on the display. The operation is asynchronous; the frame is
* displayed when the display hardware processes it.
*
* \param dev
* LCDC device handle.
*
* \param framebuffer
* Frame buffer address to display.
*
* \return true on successful submission, false if rejected (e.g., queue full).
*
*******************************************************************************/
bool lcdc_display_frame(lcdc_device_t *dev, void *framebuffer);

/*******************************************************************************
*                      Function Name: lcdc_recycle_frame
****************************************************************************//**
*
* Recycles a frame buffer after display completion. Retrieves a frame buffer
* that has finished display operations, making it available for reuse. This
* implements a pop operation from the output frame queue.
*
* \param dev
* LCDC device handle.
*
* \return Pointer to the recycled frame buffer, or NULL if no frame is available.
*
*******************************************************************************/
void *lcdc_recycle_frame(lcdc_device_t *dev);

/*******************************************************************************
*                       Function Name: lcdc_alloc_frame
****************************************************************************//**
*
* Allocates a frame buffer and its descriptor for LCDC display use. Allocates
* the pixel buffer plus the internal frame descriptor used by the LCDC frame
* queue. The returned handle is opaque to the caller and must be passed to
* lcdc_update_frame(), lcdc_get_frame_buffer(), lcdc_display_frame(), and
* lcdc_free_frame().
*
* \param size
* Pixel buffer size in bytes.
*
* \param stride_bytes
* Buffer stride in bytes (per line).
*
* \param src_fmt
* Source pixel format (only LCDC_PIXFMT_1BPP is supported).
*
* \return Opaque frame handle on success, NULL on allocation failure or
* unsupported format.
*
*******************************************************************************/
void *lcdc_alloc_frame(unsigned int size, unsigned int stride_bytes, unsigned int src_fmt);

/*******************************************************************************
*                       Function Name: lcdc_update_frame
****************************************************************************//**
*
* Updates content dimensions and scale mode for an allocated frame.
*
* \param frame
* Frame handle returned by lcdc_alloc_frame().
*
* \param width
* Content width in pixels.
*
* \param height
* Content height in pixels.
*
* \param stride_bytes
* Buffer stride in bytes (per line).
*
* \param scale_mode
* LCDC scale mode to apply.
*
* \return None.
*
*******************************************************************************/
void lcdc_update_frame(void *frame, unsigned int width, unsigned int height,
                      unsigned int stride_bytes, unsigned int scale_mode);

/*******************************************************************************
*                     Function Name: lcdc_get_frame_buffer
****************************************************************************//**
*
* Retrieves the pixel buffer address for an allocated frame.
*
* \param frame
* Frame handle returned by lcdc_alloc_frame().
*
* \return Pointer to the pixel buffer, or NULL if frame is NULL.
*
*******************************************************************************/
void *lcdc_get_frame_buffer(void *frame);

/*******************************************************************************
*                        Function Name: lcdc_free_frame
****************************************************************************//**
*
* Frees a frame previously allocated with lcdc_alloc_frame().
*
* \param frame
* Frame handle to free. Safe to call with NULL.
*
* \return None.
*
*******************************************************************************/
void lcdc_free_frame(void *frame);

/*******************************************************************************
*                          Function Name: lcdc_suspend
****************************************************************************//**
*
* Suspends the LCDC device and hands display ownership to the A55. Disables
* the LCDC IRQ and transfers display responsibility to the other processor,
* e.g., prior to a low-power suspend transition.
*
* \param dev
* LCDC device handle.
*
* \return 0 on success, 1 on failure.
*
*******************************************************************************/
unsigned int lcdc_suspend(lcdc_device_t *dev);

/*******************************************************************************
*                           Function Name: lcdc_resume
****************************************************************************//**
*
* Resumes the LCDC device and arms the resume-sync handshake. Re-enables the
* LCDC IRQ, returns display ownership to the M52, and arms the resume-sync
* gate so a caller can wait for the LCDC interrupt handler to signal that the
* post-resume sync point has been reached.
*
* \param dev
* LCDC device handle.
*
* \return 0 on success, 1 on failure.
*
*******************************************************************************/
unsigned int lcdc_resume(lcdc_device_t *dev);

/*******************************************************************************
*                   Function Name: lcdc_get_interrupt_count
****************************************************************************//**
*
* Retrieves the current interrupt count for the LCDC device. Returns the
* total number of LCDC interrupts handled since initialization.
*
* \param dev
* LCDC device handle.
*
* \return Current interrupt count, or 0 if dev is NULL.
*
*******************************************************************************/
uint32_t lcdc_get_interrupt_count(lcdc_device_t *dev);

/** \} */  /* end of group_lcdc_functions */
/** \} */  /* end of group_lcdc_driver */

#ifdef __cplusplus
}
#endif

#endif //_LCDC_H_
