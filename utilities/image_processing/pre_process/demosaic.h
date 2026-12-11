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

#pragma once

#include "dev_common.h"
#include "logger.h"
#include <stdint.h>

/*******************************************************************************
*                             Macro definitions
*******************************************************************************/

#define PADD 2    /**< Padding size used in the demosaicing algorithm */

/**
 * \brief Macros to enable/disable UC features and models
 */

#define ENABLED                         1                           /* Macro for enabling a feature */
#define DISABLED                        0                           /* Macro for disabling a feature */
#define DEMOSAIC                        ENABLED                     /* Enable demosaic processing */
#define MOTION_DETECTION               	DISABLED		            /* Allocate motion detection static buffers */

#define IMAGE_WIDTH				        CONFIG_IMAGE_WIDTH
#define IMAGE_HEIGHT				    CONFIG_IMAGE_HEIGHT

/**
 * \addtogroup group_uc_demosaic
 * \{
 * \brief Macros and enums for demosaic operation
 */

#define R_PIXEL                         0                           /* Red pixel index */
#define G_PIXEL                         1                           /* Green pixel index */
#define B_PIXEL                         2                           /* Blue pixel index */
#define RGB_CHANNELS                    3                           /* Total number of RGB channels */

#define UINT8_TO_INT8(x)               ((int8_t)((uint8_t)(x) - 128)) /* Convert uint8 to int8 */
#define INDEX_2D_TO_1D(i, j, cols)     (((i) * cols) + (j))           /* 2D to 1D index conversion */
#define INDEX_3D_TO_1D(i, j, c, cols)  (((i) * cols * RGB_CHANNELS) + ((j) * RGB_CHANNELS) + (c)) /* 3D to 1D RGB */
#define INPUT_RGB                       0                           /* RGB input type */
#define INPUT_BGGR                      1                           /* BGGR Bayer input type */
#define INPUT_GRBG                      2                           /* GRBG Bayer input type */
#define INPUT_GBRG                      3                           /* GBRG Bayer input type */
#define INPUT_TYPE                      INPUT_GRBG                  /* Selected Bayer format */

typedef enum
{
    FAST_DEMOSAIC = 0,                  /* Fast demosaic */
    HQ_DEMOSAIC = 1,                    /* High-quality demosaic */
    RAW_OUTPUT = 2                      /* Raw output without demosaic */
} en_demosaic_t;

#define DEMOSAIC_UINT_UINT              0                           /* Define cast mode */

#if DEMOSAIC_UINT_UINT
#define CAST_TYPE(x)                    (x)                         /* No casting */
#else
#define CAST_TYPE(x)                    UINT8_TO_INT8(x)            /* Cast to int8 */
#endif

/** \} group_uc_demosaic */


/*******************************************************************************
*                             Structure definitions
*******************************************************************************/

/**
 * \brief Structure representing a grayscale or Bayer frame.
 *
 * This structure contains the frame dimensions and the actual
 * pixel data along with memory allocation status.
 */
typedef struct
{
    int32_t   rows;               /**< Frame height in pixels */
    int32_t   cols;               /**< Frame width in pixels */
    uint8_t** pixel;             /**< Two-dimensional pixel array */
    int32_t   memory_allocated;   /**< Memory allocation flag */
} frame_strc_t;

/**
 * \brief Structure representing the model for demosaicing.
 *
 * It includes the original input frame, padded frame, and the
 * metadata such as height and width of the frame.
 */
typedef struct
{
    int32_t      memory_allocated;   /**< Memory allocation flag */
    frame_strc_t in_frame;           /**< Original input frame */
    frame_strc_t padded_in_frame;    /**< Padded input frame */
    int32_t      frame_height;       /**< Number of rows */
    int32_t      frame_width;        /**< Number of columns */
} demosaic_model_t;


/*******************************************************************************
*                             Function declarations
*******************************************************************************/

/**
 * \brief Initializes memory and parameters required for the demosaicing process.
 *
 * \param None
 * 
 * \return None
 */
void demosaic_bayer_init();

/**
 * \brief Frees memory allocated during the demosaicing process.
 *
 * \param None
 * 
 * \return None
 */
void demosaic_bayer_kill();

#if DEMOSAIC_UINT_UINT
/**
 * \brief Performs demosaicing on the input Bayer image using the specified algorithm type.
 *
 * \param Pointer to the input Bayer image.
 * \param Pointer to the output RGB image.
 * \param demosaic_type Enum specifying the demosaicing algorithm.
 *
 * \return None
 */
void demosaic(uint8_t* in, uint8_t* out, en_demosaic_t demosaic_type);
#else
/**
 * \brief Performs demosaicing on the input Bayer image using the specified algorithm type.
 *
 * \param  Pointer to the input Bayer image.
 * \param  Pointer to the output RGB image (signed 8-bit).
 * \param demosaic_type Enum specifying the demosaicing algorithm.
 *
 * \return None
 */
void demosaic(uint8_t* in, int8_t* out, en_demosaic_t demosaic_type);

/**
 * \brief Performs demosaicing on the input Bayer image using the specified algorithm
 *        and custom frame width/height.
 *
 * \param in Input image buffer (Bayer).
 * \param out Output image buffer (RGB, int8).
 * \param demosaic_type Enum specifying the demosaicing algorithm.
 * \param fw Frame width.
 * \param fh Frame height.
 */
void demosaic_w_h(uint8_t* in, int8_t* out, en_demosaic_t demosaic_type, int fw, int fh);
#endif /* DEMOSAIC_UINT_UINT */
