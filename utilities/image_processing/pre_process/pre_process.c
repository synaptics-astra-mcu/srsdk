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

#include "pre_process.h"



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
void image_padding(in_out_sizes_t size, uint8_t* frame)
{
    if (frame == NULL)
    {
        LOG_ERROR(LOG_MOD_GENERIC, "image_padding: frame is NULL");
        return;
    }
    if (size.input_width == 0 || size.input_height == 0 ||
        size.output_width == 0 || size.output_height == 0)
    {
        LOG_ERROR(LOG_MOD_GENERIC, "image_padding: invalid dimensions");
        return;
    }
    if (size.output_width < size.input_width || size.output_height < size.input_height)
    {
        LOG_ERROR(LOG_MOD_GENERIC, "image_padding: output dimensions must be greater than or equal to input dimensions");
        return;
    }

    uint32_t pad_width = size.output_width - size.input_width;
    uint32_t pad_height = size.output_height - size.input_height;

    uint32_t start_col_in_output = pad_width / 2;
    uint32_t start_row_in_output = pad_height / 2;

    /* Copy image frame from its original position to the center of the padded output.
     * Copying from the last pixel first is crucial to prevent overwriting
     * source data when the input and output regions overlap within the same buffer. */
    for (int row = size.input_height - 1; row >= 0; row--)
    {
        for (int col = size.input_width - 1; col >= 0; col--)
        {
            uint32_t input_flat_index = (uint32_t)row * size.input_width + col;
            uint32_t output_flat_index = (start_row_in_output + row) * size.output_width + (start_col_in_output + col);
            frame[output_flat_index] = frame[input_flat_index];
        }
    }

    /* Initialize padding areas to zero (black).
     * This is vital as the moved image leaves stale data in the padding regions. */
    
    /* Clear top padding */
    for (uint32_t r = 0; r < start_row_in_output; ++r)
    {
        memset(&frame[r * size.output_width], 0, size.output_width);
    }
    
    /* Clear bottom padding */
    for (uint32_t r = start_row_in_output + size.input_height; r < size.output_height; ++r)
    {
        memset(&frame[r * size.output_width], 0, size.output_width);
    }

    /* Clear left and right padding within the image rows */
    for (uint32_t r = start_row_in_output; r < start_row_in_output + size.input_height; ++r)
    {
        /* Clear left padding */
        memset(&frame[r * size.output_width], 0, start_col_in_output);
        /* Clear right padding */
        memset(&frame[r * size.output_width + start_col_in_output + size.input_width], 0, size.output_width - (start_col_in_output + size.input_width));
    }
}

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
void image_crop(in_out_sizes_t size, uint8_t* frame)
{
    if (frame == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC,"image_crop: frame is NULL");
        return;
    }
    if (size.input_width == 0 || size.input_height == 0 ||
        size.output_width == 0 || size.output_height == 0) {
        LOG_ERROR(LOG_MOD_GENERIC,"image_crop: invalid dimensions");
        return;
    }
    int frame_pixel_id = 0;

    for (int row = 0; row < size.output_height; row++)
    {
        for (int col = 0; col < size.output_width; col++)
        {
            frame[frame_pixel_id] = frame[col + row*size.input_width];
            frame_pixel_id++;
        }
    }
}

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
void image_cropxy(in_out_sizes_t size, uint8_t* frame, int x, int y)
{
    int frame_pixel_id = 0;
    for (int row = y; row < (size.output_height + y); row++)
    {
        for (int col = x; col < (size.output_width + x); col++)
        {
            frame[frame_pixel_id] = frame[col + row * size.input_width];
            frame_pixel_id++;
        }
    }
}
