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

#ifndef APPLICATIONS_USECASES_UC_VISION_PRE_PROCESS_H_
#define APPLICATIONS_USECASES_UC_VISION_PRE_PROCESS_H_

#ifdef __cplusplus
extern "C" {
#endif


/* ****************************** Include files ********************************* */

#include <stdint.h>
#include "logger.h"

/*******************************************************************************
*                             Structure definitions
*******************************************************************************/

/**
 * \brief Structure to store input and output dimensions
 *
 * This structure contains the width and height for both input and output,
 * commonly used in image or tensor resizing.
 */
typedef struct
{
    uint32_t    input_width;            /* Input width */
    uint32_t    input_height;           /* Input height */
    uint32_t    output_width;           /* Output width */
    uint32_t    output_height;          /* Output height */
} in_out_sizes_t;

/* *************************** Function Declarations **************************** */

/*
 * Function: image_padding
 * ----------------------------
 * @details         Padding of a Bayer format image in-place and symmetrically from each direction (right-left, top-bottom)
 *
 *                     Image before padding                     Image after padding
 *                         | * | * | * |                        | - | - | - | - | - |
 *                         | * | * | * |                        | - | * | * | * | - |
 *                         | * | * | * |                        | - | * | * | * | - |
 *                         | * | * | * |                        | - | * | * | * | - |
 *                                                              | - | - | - | - | - |
 *
 *This function makes the following assumptions:
 *- The size of the frame buffer matches to the required output size (size.output_width * size.output_height)
 *- The image frame is located at the beginning of the buffer and it is consecutive (frame[0] -> frame[output_size-1])
 *
 * /param size  - A structure that contains information about the image size (h,w) and the padded output size (h,w)
 * /param frame - The buffer that contains the image you want to pad
 *
 * /return None
 *
 */
void image_padding(in_out_sizes_t size, uint8_t* frame);

/*
 * Function: image_crop
 * ----------------------------
 * @details            Crops the top-left part of a Bayer format image in-place
 *
 *                    Image before crop                     Image after crop
 *                     | A | B | C | D |                    | A | B | C |
 *                     | E | F | G | H |                    | E | F | G |
 *                     | I | J | K | L |                    | I | J | K |
 *                     | M | N | O | P |
 *
 * /param size  - A structure that contains information about the image size (h,w) and the cropped output size (h,w)
 * /param frame - The buffer that contains the image you want to crop
 *
 * /return None
 *
 */
void image_crop(in_out_sizes_t size, uint8_t* frame);

/**
 * \brief Crops a rectangular region from an image in-place.
 * \details This function extracts a specified rectangular region (defined by starting
 * coordinates `x`, `y` and output dimensions) from an input image `frame`.
 * The cropped image data overwrites the original data in the `frame` buffer,
 * effectively modifying the image in place.
 *
 * This function is suitable for cropping any part of an image
 * if `x` and `y` define the top-left corner of the desired crop.
 *
 * \param size - A structure that contains information about the image's
 * original dimensions (`input_width`) and the desired cropped
 * output dimensions (`output_width`, `output_height`).
 * \param frame - The buffer that contains the image you want to crop.
 * This buffer is modified in place to contain the cropped image.
 * \param x - The starting x-coordinate (column) for the crop.
 * \param y - The starting y-coordinate (row) for the crop.
 *
 * \return None
 */
void image_cropxy(in_out_sizes_t size, uint8_t* frame, int x, int y);

#ifdef __cplusplus
}
#endif
#endif /* APPLICATIONS_USECASES_UC_VISION_PRE_PROCESS_H_ */
