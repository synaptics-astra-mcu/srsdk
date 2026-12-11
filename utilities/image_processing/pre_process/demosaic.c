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

#include "demosaic.h"

/**
 * \brief Global pointer to the demosaicing model.
 */
demosaic_model_t *g_demosaic_model;

#if DEMOSAIC
	static unsigned char* padded_image;
#endif /* DEMOSAIC */
/**
 * \brief Global variable representing the Bayer pattern type.
 */
extern int bayer_patern_type;

/**
 * \brief Initializes the frame structure with given dimensions.
 *
 * Allocates memory for storing the pixel rows.
 *
 * \param frame Pointer to the frame structure.
 * \param rows Number of rows in the frame.
 * \param cols Number of columns in the frame.
 *
 * \return None
 */
static void frame_init(frame_strc_t* frame, int rows, int cols)
{
    frame->rows = rows;
    frame->cols = cols;
    frame->pixel = (uint8_t**)malloc(rows * sizeof(uint8_t*));
    frame->memory_allocated = 1;
}

/**
 * \brief Deallocates memory for a frame's 1D pixel array pointer.
 *
 * Frees only the outer pointer of the 2D pixel array.
 *
 * \param frame Pointer to the frame structure.
 *
 * \return None
 */
static void frame_memeory_deallocation_1d(frame_strc_t *frame)
{
    if (frame->memory_allocated == 1)
    {
        free(frame->pixel);
        frame->memory_allocated = 0;
    }
}

/**
 * \brief Assigns a 1D pixel array to the frame structure.
 *
 * Converts a flat 1D array into a 2D pixel array for easier access in row-column format.
 *
 * \param frame Pointer to the frame structure to assign the pixel data.
 * \param frame_1d Pointer to the 1D array containing pixel data.
 *
 * \return None
 */
static void frame_assign_array(frame_strc_t* frame, uint8_t* frame_1d)
{
    int i;

    for (i = 0; i < frame->rows; i++)
    {
        frame->pixel[i] = &frame_1d[i * frame->cols];
    }

}

/**
 * \brief Pads the input frame with the specified padding size.
 *
 * Applies symmetric padding to all four sides of the input frame
 * and stores the result in the padded frame.
 *
 * \param frame Pointer to the original input frame.
 * \param padded_frame Pointer to the frame where padded data will be stored.
 * \param padd_size Number of pixels to pad on each side.
 *
 * \return None
 */
static void padd_frame(frame_strc_t* frame, frame_strc_t* padded_frame, int padd_size) 
{
	int i, j;
    /* Copy input frame frame to padded frame */
    for (i = 0; i < frame->rows; i++)
    {
        for (j = 0; j < frame->cols; j++)
        {
            padded_frame->pixel[i + padd_size][j + padd_size] = frame->pixel[i][j];
        }
    }

    /* Padding padd_size left columns and padd_size right columns */
    for (i = 0; i < padded_frame->rows; i++)
    {

        /* Limit the row index to the range of the original frame rows. */
        int il = i - padd_size;
        il = MAX(il, 0);
        il = MIN(il, frame->rows - 1);

        for (j = 0; j < padd_size; j++)
        {
            padded_frame->pixel[i][j] = frame->pixel[il][0];
            padded_frame->pixel[i][padded_frame->cols - j - 1] = frame->pixel[il][frame->cols - 1];
        }
    }

    /* Padding padd_size top rows and padd_size bottom rows */
    for (j = padd_size; j < (padded_frame->cols - padd_size); j++)
    {
        for (i = 0; i < padd_size; i++)
        {
            padded_frame->pixel[i][j] = frame->pixel[0][j - padd_size];
            padded_frame->pixel[padded_frame->rows - i - 1][j] = frame->pixel[frame->rows - 1][j - padd_size];
        }
    }

}


/**
 * \brief Initializes memory and parameters required for the demosaicing process.
 *
 * \param None
 * 
 * \return None
 */
void demosaic_bayer_init()
{
#if DEMOSAIC
    g_demosaic_model = NULL;
    g_demosaic_model = (demosaic_model_t*)malloc(sizeof(demosaic_model_t));
    if (g_demosaic_model == NULL)
    {
        LOG_ERROR(LOG_MOD_GENERIC, "g_demosaic_model NULL pointer\n");
    }
    g_demosaic_model->frame_height = IMAGE_HEIGHT;
    g_demosaic_model->frame_width = IMAGE_WIDTH;

    frame_init(&g_demosaic_model->in_frame, g_demosaic_model->frame_height, g_demosaic_model->frame_width);
    /* to evaluate the edges pixel values we need to create a padded frame in order to apply the filter on the edges of the frame */
    frame_init(&g_demosaic_model->padded_in_frame, g_demosaic_model->in_frame.rows + 2 * PADD, g_demosaic_model->in_frame.cols + 2 * PADD);
#endif /* DEMOSAIC */
}

/**
 * \brief Frees memory allocated during the demosaicing process.
 *
 * \param None
 * 
 * \return None
 */
void demosaic_bayer_kill()
{
#if DEMOSAIC
    /* release memory */
    frame_memeory_deallocation_1d(&g_demosaic_model->in_frame);
    frame_memeory_deallocation_1d(&g_demosaic_model->padded_in_frame);
	free(g_demosaic_model);
#endif /* DEMOSAIC */
}

#if DEMOSAIC_UINT_UINT
static void demosaic_bayer_process(uint8_t* in, uint8_t* out)
#else
static void demosaic_bayer_process(uint8_t* in, int8_t* out)
#endif /* DEMOSAIC_UINT_UINT */
{
#if DEMOSAIC
    int i, j;
    uint16_t cols,x3_cols, relevant_padd_rows, relevant_padd_cols;
    int16_t R, G, B, dw_tmp;
    int32_t out_pos_gr_line, out_pos_bg_line; /* blue green line and green red line */
    frame_strc_t* padded_in_frame;

    cols = g_demosaic_model->frame_width;
    x3_cols = 3 * cols;
    out_pos_gr_line = 0;
    out_pos_bg_line = 0;
    padded_in_frame = &g_demosaic_model->padded_in_frame;
    relevant_padd_rows = (padded_in_frame->rows - PADD);
    relevant_padd_cols = (padded_in_frame->cols - PADD);

    frame_assign_array(&g_demosaic_model->in_frame, in);
    /* Create a new frame that contains the input frame + padding. */
    frame_assign_array(&g_demosaic_model->padded_in_frame, padded_image);
    padd_frame(&g_demosaic_model->in_frame, &g_demosaic_model->padded_in_frame, PADD);

    if (bayer_patern_type == INPUT_GRBG)
    {
		for (i = PADD; i < relevant_padd_rows; i = i + 2)
		{
			out_pos_gr_line = (i - PADD) * x3_cols;
			out_pos_bg_line = out_pos_gr_line + x3_cols;
			for (j = PADD; j < relevant_padd_cols; j = j + 2)
			{

				/* green pixel red row */
				/* Color Calculation */
				G = padded_in_frame->pixel[i][j];
				dw_tmp = padded_in_frame->pixel[i - 1][j - 1] + padded_in_frame->pixel[i - 1][j + 1] + padded_in_frame->pixel[i + 1][j + 1] + padded_in_frame->pixel[i + 1][j - 1];
				R = (8 * (padded_in_frame->pixel[i][j - 1] + padded_in_frame->pixel[i][j + 1]) + 10 * padded_in_frame->pixel[i][j] + padded_in_frame->pixel[i - 2][j] + padded_in_frame->pixel[i + 2][j] - 2 * (padded_in_frame->pixel[i][j - 2] + padded_in_frame->pixel[i][j + 2] + dw_tmp)) >> 4;
				B = (8 * (padded_in_frame->pixel[i - 1][j] + padded_in_frame->pixel[i + 1][j]) + 10 * padded_in_frame->pixel[i][j] + padded_in_frame->pixel[i][j - 2] + padded_in_frame->pixel[i][j + 2] - 2 * (padded_in_frame->pixel[i - 2][j] + padded_in_frame->pixel[i + 2][j] + dw_tmp)) >> 4;

				/* Limiter */
				R = MAX(R, 0);
				R = MIN(R, 255);
				B = MAX(B, 0);
				B = MIN(B, 255);

				/* Store in output frame - out is int8_t -> need to change from uint8_t to int8_t */
				out[out_pos_gr_line++] = CAST_TYPE(R);
				out[out_pos_gr_line++] = CAST_TYPE(G);
				out[out_pos_gr_line++] = CAST_TYPE(B);

				/* red pixel */
				/* Color Calculation */
				R = padded_in_frame->pixel[i][j + 1];
				dw_tmp = padded_in_frame->pixel[i][j - 1] + padded_in_frame->pixel[i - 2][j + 1] + padded_in_frame->pixel[i][j + 3] + padded_in_frame->pixel[i + 2][j + 1];
				G = (2 * (padded_in_frame->pixel[i][j] + padded_in_frame->pixel[i - 1][j + 1] + padded_in_frame->pixel[i][j + 2] + padded_in_frame->pixel[i + 1][j + 1]) + 4 * padded_in_frame->pixel[i][j + 1] - dw_tmp) >> 3;
				B = (4 * (padded_in_frame->pixel[i - 1][j] + padded_in_frame->pixel[i - 1][j + 2] + padded_in_frame->pixel[i + 1][j] + padded_in_frame->pixel[i + 1][j + 2]) + 12 * padded_in_frame->pixel[i][j + 1] - 3 * dw_tmp) >> 4;

				/* Limiter */
				G = MAX(G, 0);
				G = MIN(G, 255);
				B = MAX(B, 0);
				B = MIN(B, 255);

				/* Store in output frame - out is int8_t -> need to change from uint8_t to int8_t */
				out[out_pos_gr_line++] = CAST_TYPE(R);
				out[out_pos_gr_line++] = CAST_TYPE(G);
				out[out_pos_gr_line++] = CAST_TYPE(B);


				/* blue pixel */
				/* Color Calculation */
				B = padded_in_frame->pixel[i + 1][j];
				dw_tmp = padded_in_frame->pixel[i + 1][j - 2] + padded_in_frame->pixel[i - 1][j] + padded_in_frame->pixel[i + 1][j + 2] + padded_in_frame->pixel[i + 3][j];
				G = (2 * (padded_in_frame->pixel[i + 1][j - 1] + padded_in_frame->pixel[i][j] + padded_in_frame->pixel[i + 1][j + 1] + padded_in_frame->pixel[i + 2][j]) + 4 * padded_in_frame->pixel[i + 1][j] - dw_tmp) >> 3;
				R = (4 * (padded_in_frame->pixel[i][j - 1] + padded_in_frame->pixel[i][j + 1] + padded_in_frame->pixel[i + 2][j - 1] + padded_in_frame->pixel[i + 2][j + 1]) + 12 * padded_in_frame->pixel[i + 1][j] - 3 * dw_tmp) >> 4;

				/* Limiter */
				R = MAX(R, 0);
				R = MIN(R, 255);
				G = MAX(G, 0);
				G = MIN(G, 255);

				/* Store in output frame - out is int8_t -> need to change from uint8_t to int8_t */
				out[out_pos_bg_line++] = CAST_TYPE(R);
				out[out_pos_bg_line++] = CAST_TYPE(G);
				out[out_pos_bg_line++] = CAST_TYPE(B);


				/* green pixel blue line */
				/* Color Calculation */
				G = padded_in_frame->pixel[i + 1][j + 1];
				dw_tmp = padded_in_frame->pixel[i][j] + padded_in_frame->pixel[i][j + 2] + padded_in_frame->pixel[i + 2][j + 2] + padded_in_frame->pixel[i + 2][j];
				R = (8 * (padded_in_frame->pixel[i][j + 1] + padded_in_frame->pixel[i + 2][j + 1]) + 10 * padded_in_frame->pixel[i + 1][j + 1] + padded_in_frame->pixel[i + 1][j - 1] + padded_in_frame->pixel[i + 1][j + 3] - 2 * (padded_in_frame->pixel[i - 1][j + 1] + padded_in_frame->pixel[i + 3][j + 1] + dw_tmp)) >> 4;
				B = (8 * (padded_in_frame->pixel[i + 1][j] + padded_in_frame->pixel[i + 1][j + 2]) + 10 * padded_in_frame->pixel[i + 1][j + 1] + padded_in_frame->pixel[i - 1][j + 1] + padded_in_frame->pixel[i + 3][j + 1] - 2 * (padded_in_frame->pixel[i + 1][j - 1] + padded_in_frame->pixel[i + 1][j + 3] + dw_tmp)) >> 4;

				/* Limiter */
				R = MAX(R, 0);
				R = MIN(R, 255);
				B = MAX(B, 0);
				B = MIN(B, 255);

				/* Store in output frame - out is int8_t -> need to change from uint8_t to int8_t */
				out[out_pos_bg_line++] = CAST_TYPE(R);
				out[out_pos_bg_line++] = CAST_TYPE(G);
				out[out_pos_bg_line++] = CAST_TYPE(B);
			}
		}
    }
    else /* bayer_patern_type == INPUT_BGGR */
    {
		for (i = PADD; i < relevant_padd_rows; i = i + 2)
		{
			out_pos_bg_line = (i - PADD) * cols * 3;
			out_pos_gr_line = (i + 1 - PADD) * cols * 3;
			for (j = PADD; j < relevant_padd_cols; j = j + 2)
			{
				/* blue pixel */
				/* Color Calculation */
				B = padded_in_frame->pixel[i][j];
				dw_tmp = padded_in_frame->pixel[i][j - 2] + padded_in_frame->pixel[i - 2][j] + padded_in_frame->pixel[i][j + 2] + padded_in_frame->pixel[i + 2][j];
				G = (2 * (padded_in_frame->pixel[i][j - 1] + padded_in_frame->pixel[i - 1][j] + padded_in_frame->pixel[i][j + 1] + padded_in_frame->pixel[i + 1][j]) + 4 * padded_in_frame->pixel[i][j] - dw_tmp) >> 3;
				R = (4 * (padded_in_frame->pixel[i - 1][j - 1] + padded_in_frame->pixel[i - 1][j + 1] + padded_in_frame->pixel[i + 1][j - 1] + padded_in_frame->pixel[i + 1][j + 1]) + 12 * padded_in_frame->pixel[i][j] - 3 * dw_tmp) >> 4;

				/* Limiter */
				R = MAX(R, 0);
				R = MIN(R, 255);
				G = MAX(G, 0);
				G = MIN(G, 255);

				/* Store in output frame - out is int8_t -> need to change from uint8_t to int8_t */
				out[out_pos_bg_line++] = CAST_TYPE(R);
				out[out_pos_bg_line++] = CAST_TYPE(G);
				out[out_pos_bg_line++] = CAST_TYPE(B);

				/* green pixel blue line */
				/* Color Calculation */
				G = padded_in_frame->pixel[i][j + 1];
				dw_tmp = padded_in_frame->pixel[i - 1][j] + padded_in_frame->pixel[i - 1][j + 2] + padded_in_frame->pixel[i + 1][j + 2] + padded_in_frame->pixel[i + 1][j];
				R = (8 * (padded_in_frame->pixel[i - 1][j + 1] + padded_in_frame->pixel[i + 1][j + 1]) + 10 * padded_in_frame->pixel[i][j + 1] + padded_in_frame->pixel[i][j - 1] + padded_in_frame->pixel[i][j + 3] - 2 * (padded_in_frame->pixel[i - 2][j + 1] + padded_in_frame->pixel[i + 2][j + 1] + dw_tmp)) >> 4;
				B = (8 * (padded_in_frame->pixel[i][j] + padded_in_frame->pixel[i][j + 2]) + 10 * padded_in_frame->pixel[i][j + 1] + padded_in_frame->pixel[i - 2][j + 1] + padded_in_frame->pixel[i + 2][j + 1] - 2 * (padded_in_frame->pixel[i][j - 1] + padded_in_frame->pixel[i][j + 3] + dw_tmp)) >> 4;

				/* Limiter */
				R = MAX(R, 0);
				R = MIN(R, 255);
				B = MAX(B, 0);
				B = MIN(B, 255);

				/* Store in output frame - out is int8_t -> need to change from uint8_t to int8_t */
				out[out_pos_bg_line++] = CAST_TYPE(R);
				out[out_pos_bg_line++] = CAST_TYPE(G);
				out[out_pos_bg_line++] = CAST_TYPE(B);

				/* green pixel red line */
				/* Color Calculation */
				G = padded_in_frame->pixel[i + 1][j];
				dw_tmp = padded_in_frame->pixel[i][j - 1] + padded_in_frame->pixel[i][j + 1] + padded_in_frame->pixel[i + 2][j + 1] + padded_in_frame->pixel[i + 2][j - 1];
				R = (8 * (padded_in_frame->pixel[i + 1][j - 1] + padded_in_frame->pixel[i + 1][j + 1]) + 10 * padded_in_frame->pixel[i + 1][j] + padded_in_frame->pixel[i - 1][j] + padded_in_frame->pixel[i + 3][j] - 2 * (padded_in_frame->pixel[i + 1][j - 2] + padded_in_frame->pixel[i + 1][j + 2] + dw_tmp)) >> 4;
				B = (8 * (padded_in_frame->pixel[i][j] + padded_in_frame->pixel[i + 2][j]) + 10 * padded_in_frame->pixel[i + 1][j] + padded_in_frame->pixel[i + 1][j - 2] + padded_in_frame->pixel[i + 1][j + 2] - 2 * (padded_in_frame->pixel[i - 1][j] + padded_in_frame->pixel[i + 3][j] + dw_tmp)) >> 4;

				/* Limiter */
				R = MAX(R, 0);
				R = MIN(R, 255);
				B = MAX(B, 0);
				B = MIN(B, 255);

				/* Store in output frame - out is int8_t -> need to change from uint8_t to int8_t */
				out[out_pos_gr_line++] = CAST_TYPE(R);
				out[out_pos_gr_line++] = CAST_TYPE(G);
				out[out_pos_gr_line++] = CAST_TYPE(B);

				/* red pixel */
				/* Color Calculation */
				R = padded_in_frame->pixel[i + 1][j + 1];
				dw_tmp = padded_in_frame->pixel[i + 1][j - 1] + padded_in_frame->pixel[i - 1][j + 1] + padded_in_frame->pixel[i + 1][j + 3] + padded_in_frame->pixel[i + 3][j + 1];
				G = (2 * (padded_in_frame->pixel[i + 1][j] + padded_in_frame->pixel[i][j + 1] + padded_in_frame->pixel[i + 1][j + 2] + padded_in_frame->pixel[i + 2][j + 1]) + 4 * padded_in_frame->pixel[i + 1][j + 1] - dw_tmp) >> 3;
				B = (4 * (padded_in_frame->pixel[i][j] + padded_in_frame->pixel[i][j + 2] + padded_in_frame->pixel[i + 2][j] + padded_in_frame->pixel[i + 2][j + 2]) + 12 * padded_in_frame->pixel[i + 1][j + 1] - 3 * dw_tmp) >> 4;

				/* Limiter */
				G = MAX(G, 0);
				G = MIN(G, 255);
				B = MAX(B, 0);
				B = MIN(B, 255);

				/* Store in output frame - out is int8_t -> need to change from uint8_t to int8_t */
				out[out_pos_gr_line++] = CAST_TYPE(R);
				out[out_pos_gr_line++] = CAST_TYPE(G);
				out[out_pos_gr_line++] = CAST_TYPE(B);
			}
		}
    }
#endif /* DEMOSAIC */
}

#if DEMOSAIC_UINT_UINT
/**
 * \brief Performs a basic demosaicing operation on the input Bayer image.
 *
 * \param in Pointer to the input Bayer image buffer.
 * \param out Pointer to the output RGB image buffer.
 *
 * \return None
 */
static void basic_demosaic(uint8_t* in, uint8_t* out)
#else
/**
 * \brief Performs a basic demosaicing operation on the input Bayer image.
 *
 * \param in Pointer to the input Bayer image buffer.
 * \param out Pointer to the output RGB image buffer(int8_t).
 *
 * \return None
 */
static void basic_demosaic(uint8_t* in, int8_t* out)
#endif /* DEMOSAIC_UINT_UINT */
{
    int r, c, cols, rows, last_row, last_col;

    cols = g_demosaic_model->frame_width;
    rows = g_demosaic_model->frame_height;
    last_row = rows - 1;
    last_col = cols - 1;

    if (bayer_patern_type == INPUT_GRBG)
    {
		/* working on the center of the matrix */
		/*  | - | - | - | - | - | */
		/*  | - | * | * | * | - | */
		/*  | - | * | * | * | - | */
		/*  | - | * | * | * | - | */
		/*  | - | - | - | - | - | */
		/*  leave out 1st and last row */
		for (r = 1; r < last_row; r += 2)
		{
			/* leave out 1st and last cols */
			for (c = 1; c < last_col; c += 2)
			{
				/* green pixel blue line */
				out[INDEX_3D_TO_1D(r, c, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, c, cols)] + in[INDEX_2D_TO_1D(r + 1, c, cols)]) >> 1);
				out[INDEX_3D_TO_1D(r, c, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, c, cols)]);
				out[INDEX_3D_TO_1D(r, c, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c - 1, cols)] + in[INDEX_2D_TO_1D(r, c + 1, cols)]) >> 1);

				/* blue pixel */
				out[INDEX_3D_TO_1D(r, c + 1, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, c, cols)] + in[INDEX_2D_TO_1D(r + 1, c, cols)] + in[INDEX_2D_TO_1D(r - 1, c + 2, cols)] + in[INDEX_2D_TO_1D(r + 1, c + 2, cols)]) >> 2);
				out[INDEX_3D_TO_1D(r, c + 1, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c, cols)] + in[INDEX_2D_TO_1D(r + 1, c + 1, cols)] + in[INDEX_2D_TO_1D(r - 1, c + 1, cols)] + in[INDEX_2D_TO_1D(r, c + 2, cols)]) >> 2);
				out[INDEX_3D_TO_1D(r, c + 1, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, c + 1, cols)]);

				/* red pixel */
				out[INDEX_3D_TO_1D(r + 1, c, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, c, cols)]);
				out[INDEX_3D_TO_1D(r + 1, c, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c, cols)] + in[INDEX_2D_TO_1D(r + 1, c - 1, cols)] + in[INDEX_2D_TO_1D(r + 1, c + 1, cols)] + in[INDEX_2D_TO_1D(r + 2, c, cols)]) >> 2);
				out[INDEX_3D_TO_1D(r + 1, c, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c - 1, cols)] + in[INDEX_2D_TO_1D(r, c + 1, cols)] + in[INDEX_2D_TO_1D(r + 2, c - 1, cols)] + in[INDEX_2D_TO_1D(r + 2, c + 1, cols)]) >> 2);

				/* green pixel red line */
				out[INDEX_3D_TO_1D(r + 1, c + 1, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r + 1, c, cols)] + in[INDEX_2D_TO_1D(r + 1, c + 2, cols)]) >> 1);
				out[INDEX_3D_TO_1D(r + 1, c + 1, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, c + 1, cols)]);
				out[INDEX_3D_TO_1D(r + 1, c + 1, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c + 1, cols)] + in[INDEX_2D_TO_1D(r + 2, c + 1, cols)]) >> 1);
			}
		}
		/* handle edges without corners */

		/* handle first and last rows */
		/*  | - | * | * | * | - | */
		/*  | - | - | - | - | - | */
		/*  | - | - | - | - | - | */
		/*  | - | - | - | - | - | */
		/*  | - | * | * | * | - | */
		for (c = 1; c < last_col; c += 2)
		{
			/* first row red pixel */
			out[INDEX_3D_TO_1D(0, c, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, c, cols)]);
			out[INDEX_3D_TO_1D(0, c, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(0, c - 1, cols)] + in[INDEX_2D_TO_1D(0, c + 1, cols)] + in[INDEX_2D_TO_1D(1, c, cols)]) / 3);
			out[INDEX_3D_TO_1D(0, c, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(1, c - 1, cols)] + in[INDEX_2D_TO_1D(1, c + 1, cols)]) >> 1);
			/* first row green pixel */
			out[INDEX_3D_TO_1D(0, c + 1, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(0, c, cols)] + in[INDEX_2D_TO_1D(0, c + 2, cols)]) >> 1);
			out[INDEX_3D_TO_1D(0, c + 1, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, c + 1, cols)]);
			out[INDEX_3D_TO_1D(0, c + 1, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(1, c + 1, cols)]);
			/* last row green pixel */
			out[INDEX_3D_TO_1D(last_row, c, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row - 1, c, cols)]);
			out[INDEX_3D_TO_1D(last_row, c, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, c, cols)]);
			out[INDEX_3D_TO_1D(last_row, c, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(last_row, c - 1, cols)] + in[INDEX_2D_TO_1D(last_row, c + 1, cols)]) >> 1);
			/* last row blue pixel */
			out[INDEX_3D_TO_1D(last_row, c + 1, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(last_row - 1, c, cols)] + in[INDEX_2D_TO_1D(last_row - 1, c + 2, cols)]) >> 1);
			out[INDEX_3D_TO_1D(last_row, c + 1, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(last_row, c, cols)] + in[INDEX_2D_TO_1D(last_row - 1, c + 1, cols)] + in[INDEX_2D_TO_1D(last_row, c + 2, cols)]) / 3);
			out[INDEX_3D_TO_1D(last_row, c + 1, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, c + 1, cols)]);
		}

		/* handle first and last cols */
		/*  | - | - | - | - | - | */
		/*  | * | - | - | - | * | */
		/*  | * | - | - | - | * | */
		/*  | * | - | - | - | * | */
		/*  | - | - | - | - | - | */
		for (r = 1; r < last_row; r += 2)
		{
			/* first col blue pixel */
			out[INDEX_3D_TO_1D(r, 0, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, 1, cols)] + in[INDEX_2D_TO_1D(r + 1, 1, cols)]) >> 1);
			out[INDEX_3D_TO_1D(r, 0, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, 0, cols)] + in[INDEX_2D_TO_1D(r, 1, cols)] + in[INDEX_2D_TO_1D(r + 1, 0, cols)]) / 3);
			out[INDEX_3D_TO_1D(r, 0, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, 0, cols)]);
			/* first col green pixel */
			out[INDEX_3D_TO_1D(r + 1, 0, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, 1, cols)]);
			out[INDEX_3D_TO_1D(r + 1, 0, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, 0, cols)]);
			out[INDEX_3D_TO_1D(r + 1, 0, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, 0, cols)] + in[INDEX_2D_TO_1D(r + 2, 0, cols)]) >> 1);
			/* last col green pixel */
			out[INDEX_3D_TO_1D(r, last_col, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, last_col, cols)] + in[INDEX_2D_TO_1D(r + 1, last_col, cols)]) >> 1);
			out[INDEX_3D_TO_1D(r, last_col, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, last_col, cols)]);
			out[INDEX_3D_TO_1D(r, last_col, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, last_col - 1, cols)]);
			/* last col red pixel */
			out[INDEX_3D_TO_1D(r + 1, last_col, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, last_col, cols)]);
			out[INDEX_3D_TO_1D(r + 1, last_col, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, last_col, cols)] + in[INDEX_2D_TO_1D(r + 1, last_col - 1, cols)] + in[INDEX_2D_TO_1D(r + 2, last_col, cols)]) / 3);
			out[INDEX_3D_TO_1D(r + 1, last_col, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, last_col - 1, cols)] + in[INDEX_2D_TO_1D(r + 2, last_col - 1, cols)]) >> 1);
		}

		/* handle corners */
		/*  | * | - | - | - | * | */
		/*  | - | - | - | - | - | */
		/*  | - | - | - | - | - | */
		/*  | - | - | - | - | - | */
		/*  | * | - | - | - | * | */
		/* [0,0] - green pixel red line */
		out[INDEX_3D_TO_1D(0, 0, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, 1, cols)]);
		out[INDEX_3D_TO_1D(0, 0, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, 0, cols)]);
		out[INDEX_3D_TO_1D(0, 0, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(1, 0, cols)]);
		/* [last_row,0] - blue pixel */
		out[INDEX_3D_TO_1D(last_row, 0, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row - 1, 1, cols)]);
		out[INDEX_3D_TO_1D(last_row, 0, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(last_row - 1, 0, cols)] + in[INDEX_2D_TO_1D(last_row, 1, cols)]) >> 1);
		out[INDEX_3D_TO_1D(last_row, 0, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, 0, cols)]);
		/* [0,last_col] - red pixel */
		out[INDEX_3D_TO_1D(0, last_col, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, last_col, cols)]);
		out[INDEX_3D_TO_1D(0, last_col, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(0, last_col - 1, cols)] + in[INDEX_2D_TO_1D(1, last_col, cols)]) >> 1);
		out[INDEX_3D_TO_1D(0, last_col, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(1, last_col - 1, cols)]);
		/* [last_row,last_col] - green pixel blue line */
		out[INDEX_3D_TO_1D(last_row, last_col, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row - 1, last_col, cols)]);
		out[INDEX_3D_TO_1D(last_row, last_col, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, last_col, cols)]);
		out[INDEX_3D_TO_1D(last_row, last_col, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, last_col - 1, cols)]);
    }
    else if(bayer_patern_type == INPUT_BGGR)
    {
		/* working on the center of the matrix */
		/*  | - | - | - | - | - | */
		/*  | - | * | * | * | - | */
		/*  | - | * | * | * | - | */
		/*  | - | * | * | * | - | */
		/*  | - | - | - | - | - | */
		/* leave out 1st and last row */
		for (r = 1; r < last_row; r += 2)
		{
			/* leave out 1st and last cols */
			for (c = 1; c < last_col; c += 2)
			{
				/* red pixel */
				out[INDEX_3D_TO_1D(r, c, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, c, cols)]);
				out[INDEX_3D_TO_1D(r, c, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, c, cols)] + in[INDEX_2D_TO_1D(r, c - 1, cols)] + in[INDEX_2D_TO_1D(r, c + 1, cols)] + in[INDEX_2D_TO_1D(r + 1, c, cols)]) >> 2);
				out[INDEX_3D_TO_1D(r, c, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, c - 1, cols)] + in[INDEX_2D_TO_1D(r - 1, c + 1, cols)] + in[INDEX_2D_TO_1D(r + 1, c - 1, cols)] + in[INDEX_2D_TO_1D(r + 1, c + 1, cols)]) >> 2);

				/* green pixel red line */
				out[INDEX_3D_TO_1D(r, c + 1, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c, cols)] + in[INDEX_2D_TO_1D(r, c + 2, cols)]) >> 1);
				out[INDEX_3D_TO_1D(r, c + 1, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, c + 1, cols)]);
				out[INDEX_3D_TO_1D(r, c + 1, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, c + 1, cols)] + in[INDEX_2D_TO_1D(r + 1, c + 1, cols)]) >> 1);

				/* green pixel blue line */
				out[INDEX_3D_TO_1D(r + 1, c, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c, cols)] + in[INDEX_2D_TO_1D(r + 2, c, cols)]) >> 1);
				out[INDEX_3D_TO_1D(r + 1, c, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, c, cols)]);
				out[INDEX_3D_TO_1D(r + 1, c, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r + 1, c - 1, cols)] + in[INDEX_2D_TO_1D(r + 1, c + 1, cols)]) >> 1);

				/* blue pixel */
				out[INDEX_3D_TO_1D(r + 1, c + 1, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c, cols)] + in[INDEX_2D_TO_1D(r, c + 2, cols)] + in[INDEX_2D_TO_1D(r + 2, c, cols)] + in[INDEX_2D_TO_1D(r + 2, c + 2, cols)]) >> 2);
				out[INDEX_3D_TO_1D(r + 1, c + 1, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c + 1, cols)] + in[INDEX_2D_TO_1D(r + 1, c, cols)] + in[INDEX_2D_TO_1D(r + 1, c + 2, cols)] + in[INDEX_2D_TO_1D(r + 2, c + 1, cols)]) >> 2);
				out[INDEX_3D_TO_1D(r + 1, c + 1, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, c + 1, cols)]);

			}
		}
		/* handle edges without corners */

		/* handle first and last rows */
		/*  | - | * | * | * | - | */
		/*  | - | - | - | - | - | */
		/*  | - | - | - | - | - | */
		/*  | - | - | - | - | - | */
		/*  | - | * | * | * | - | */
		for (c = 1; c < last_col; c += 2)
		{
			/* first line green pixel */
			out[INDEX_3D_TO_1D(0, c, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(1, c, cols)]);
			out[INDEX_3D_TO_1D(0, c, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, c, cols)]);
			out[INDEX_3D_TO_1D(0, c, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(0, c - 1, cols)] + in[INDEX_2D_TO_1D(0, c + 1, cols)]) >> 1);
			/* first line blue pixel */
			out[INDEX_3D_TO_1D(0, c + 1, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(1, c, cols)] + in[INDEX_2D_TO_1D(1, c + 2, cols)]) >> 1);
			out[INDEX_3D_TO_1D(0, c + 1, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(0, c, cols)] + in[INDEX_2D_TO_1D(1, c + 1, cols)] + in[INDEX_2D_TO_1D(0, c + 2, cols)]) / 3);
			out[INDEX_3D_TO_1D(0, c + 1, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, c + 1, cols)]);
			/* last line red pixel */
			out[INDEX_3D_TO_1D(last_row, c, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, c, cols)]);
			out[INDEX_3D_TO_1D(last_row, c, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(last_row, c - 1, cols)] + in[INDEX_2D_TO_1D(last_row - 1, c, cols)] + in[INDEX_2D_TO_1D(last_row, c + 1, cols)]) / 3);
			out[INDEX_3D_TO_1D(last_row, c, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(last_row - 1, c - 1, cols)] + in[INDEX_2D_TO_1D(last_row - 1, c + 1, cols)]) >> 1);
			/* last line green pixel */
			out[INDEX_3D_TO_1D(last_row, c + 1, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(last_row, c, cols)] + in[INDEX_2D_TO_1D(last_row, c + 2, cols)]) >> 1);
			out[INDEX_3D_TO_1D(last_row, c + 1, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, c + 1, cols)]);
			out[INDEX_3D_TO_1D(last_row, c + 1, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row - 1, c + 1, cols)]);
		}

		/* handle first and last cols */
		/*  | - | - | - | - | - | */
		/*  | * | - | - | - | * | */
		/*  | * | - | - | - | * | */
		/*  | * | - | - | - | * | */
		/*  | - | - | - | - | - | */
		for (r = 1; r < last_row; r += 2)
		{
			/* first col green pixel */
			out[INDEX_3D_TO_1D(r, 0, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, 1, cols)]);
			out[INDEX_3D_TO_1D(r, 0, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, 0, cols)]);
			out[INDEX_3D_TO_1D(r, 0, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, 0, cols)] + in[INDEX_2D_TO_1D(r + 1, 0, cols)]) >> 1);
			/* first col blue pixel */
			out[INDEX_3D_TO_1D(r + 1, 0, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, 1, cols)] + in[INDEX_2D_TO_1D(r + 2, 1, cols)]) >> 1);
			out[INDEX_3D_TO_1D(r + 1, 0, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, 0, cols)] + in[INDEX_2D_TO_1D(r + 1, 1, cols)] + in[INDEX_2D_TO_1D(r + 2, 0, cols)]) / 3);
			out[INDEX_3D_TO_1D(r + 1, 0, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, 0, cols)]);
			/* last col red pixel */
			out[INDEX_3D_TO_1D(r, last_col, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, last_col, cols)]);
			out[INDEX_3D_TO_1D(r, last_col, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, last_col, cols)] + in[INDEX_2D_TO_1D(r, last_col - 1, cols)] + in[INDEX_2D_TO_1D(r + 1, last_col, cols)]) / 3);
			out[INDEX_3D_TO_1D(r, last_col, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, last_col - 1, cols)] + in[INDEX_2D_TO_1D(r + 1, last_col - 1, cols)]) >> 1);
			/* last col green pixel */
			out[INDEX_3D_TO_1D(r + 1, last_col, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, last_col, cols)] + in[INDEX_2D_TO_1D(r + 2, last_col, cols)]) >> 1);
			out[INDEX_3D_TO_1D(r + 1, last_col, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, last_col, cols)]);
			out[INDEX_3D_TO_1D(r + 1, last_col, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, last_col - 1, cols)]);
		}

		/* handle corners */
		/*  | * | - | - | - | * | */
		/*  | - | - | - | - | - | */
		/*  | - | - | - | - | - | */
		/*  | - | - | - | - | - | */
		/*  | * | - | - | - | * | */
		/* [0,0] - blue pixel */
		out[INDEX_3D_TO_1D(0, 0, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(1, 1, cols)]);
		out[INDEX_3D_TO_1D(0, 0, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(1, 0, cols)] + in[INDEX_2D_TO_1D(0, 1, cols)]) >> 1);
		out[INDEX_3D_TO_1D(0, 0, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, 0, cols)]);
		/* [last_row,0] - green pixel red line */
		out[INDEX_3D_TO_1D(last_row, 0, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, 1, cols)]);
		out[INDEX_3D_TO_1D(last_row, 0, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, 0, cols)]);
		out[INDEX_3D_TO_1D(last_row, 0, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row - 1, 0, cols)]);
		/* [0,last_col] - green pixel blue line */
		out[INDEX_3D_TO_1D(0, last_col, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(1, last_col, cols)]);
		out[INDEX_3D_TO_1D(0, last_col, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, last_col, cols)]);
		out[INDEX_3D_TO_1D(0, last_col, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, last_col - 1, cols)]);
		/* [last_row,last_col] - red pixel */
		out[INDEX_3D_TO_1D(last_row, last_col, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, last_col, cols)]);
		out[INDEX_3D_TO_1D(last_row, last_col, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(last_row, last_col - 1, cols)] + in[INDEX_2D_TO_1D(last_row - 1, last_col, cols)]) >> 1);
		out[INDEX_3D_TO_1D(last_row, last_col, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row - 1, last_col - 1, cols)]);
    }
	else
	{
		LOG_ERROR(LOG_MOD_GENERIC,"Error: Unsupported bayer_patern_type: %d\n", bayer_patern_type);
	}
}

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
void demosaic(uint8_t* in, uint8_t* out, en_demosaic_t demosaic_type)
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
void demosaic(uint8_t* in, int8_t* out, en_demosaic_t demosaic_type)
#endif /* DEMOSAIC_UINT_UINT */
{
    switch (demosaic_type)
    {
    case FAST_DEMOSAIC:
    {
        basic_demosaic(in, out);
        break;
    }
	case HQ_DEMOSAIC:
    {
        demosaic_bayer_process(in, out);
        break;
    }
    default:
        LOG_ERROR(LOG_MOD_GENERIC, "Wrong demosaic type!");
        break;
    }
}

/**
* \brief 	        Perform Bayer demosaicing on an input image buffer for the
*		        specified width and height
*
* \param in	        Pointer to the raw Bayer input buffer.
* \param out            Pointer to the output buffer where the
*                       demosaiced RGB image will be stored.
*                       The buffer must be preallocated with
*                       sufficient size (fw * fh * 3 bytes).
* \param demosaic_type  Type of demosaicing algorithm/pattern to use.
*                       (See ::en_demosaic for supported types,
*                       e.g., GRBG, BGGR, RGGB, GBRG).
* \param fw             Frame width (in pixels).
* \param fh             Frame height (in pixels).
* \return 		None
*/
void demosaic_w_h(uint8_t* in, int8_t* out, en_demosaic_t demosaic_type,int fw,int fh)
{
    int r, c, cols, rows, last_row, last_col;

	cols = fw;
	rows = fh;
    last_row = rows - 1;
    last_col = cols - 1;

    if (bayer_patern_type == INPUT_GRBG)
    {
		/* working on the center of the matrix */
		/*  | - | - | - | - | - | */
		/*  | - | * | * | * | - | */
		/*  | - | * | * | * | - | */
		/*  | - | * | * | * | - | */
		/*  | - | - | - | - | - | */
		/*  leave out 1st and last row */
		for (r = 1; r < last_row; r += 2)
		{
			/* leave out 1st and last cols */
			for (c = 1; c < last_col; c += 2)
			{
				/* green pixel blue line */
				out[INDEX_3D_TO_1D(r, c, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, c, cols)] + in[INDEX_2D_TO_1D(r + 1, c, cols)]) >> 1);
				out[INDEX_3D_TO_1D(r, c, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, c, cols)]);
				out[INDEX_3D_TO_1D(r, c, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c - 1, cols)] + in[INDEX_2D_TO_1D(r, c + 1, cols)]) >> 1);

				/* blue pixel */
				out[INDEX_3D_TO_1D(r, c + 1, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, c, cols)] + in[INDEX_2D_TO_1D(r + 1, c, cols)] + in[INDEX_2D_TO_1D(r - 1, c + 2, cols)] + in[INDEX_2D_TO_1D(r + 1, c + 2, cols)]) >> 2);
				out[INDEX_3D_TO_1D(r, c + 1, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c, cols)] + in[INDEX_2D_TO_1D(r + 1, c + 1, cols)] + in[INDEX_2D_TO_1D(r - 1, c + 1, cols)] + in[INDEX_2D_TO_1D(r, c + 2, cols)]) >> 2);
				out[INDEX_3D_TO_1D(r, c + 1, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, c + 1, cols)]);

				/* red pixel */
				out[INDEX_3D_TO_1D(r + 1, c, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, c, cols)]);
				out[INDEX_3D_TO_1D(r + 1, c, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c, cols)] + in[INDEX_2D_TO_1D(r + 1, c - 1, cols)] + in[INDEX_2D_TO_1D(r + 1, c + 1, cols)] + in[INDEX_2D_TO_1D(r + 2, c, cols)]) >> 2);
				out[INDEX_3D_TO_1D(r + 1, c, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c - 1, cols)] + in[INDEX_2D_TO_1D(r, c + 1, cols)] + in[INDEX_2D_TO_1D(r + 2, c - 1, cols)] + in[INDEX_2D_TO_1D(r + 2, c + 1, cols)]) >> 2);

				/* green pixel red line */
				out[INDEX_3D_TO_1D(r + 1, c + 1, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r + 1, c, cols)] + in[INDEX_2D_TO_1D(r + 1, c + 2, cols)]) >> 1);
				out[INDEX_3D_TO_1D(r + 1, c + 1, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, c + 1, cols)]);
				out[INDEX_3D_TO_1D(r + 1, c + 1, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c + 1, cols)] + in[INDEX_2D_TO_1D(r + 2, c + 1, cols)]) >> 1);
			}
		}
		/* handle edges without corners */

		/* handle first and last rows */
		/*  | - | * | * | * | - | */
		/*  | - | - | - | - | - | */
		/*  | - | - | - | - | - | */
		/*  | - | - | - | - | - | */
		/*  | - | * | * | * | - | */
		for (c = 1; c < last_col; c += 2)
		{
			/* first row red pixel */
			out[INDEX_3D_TO_1D(0, c, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, c, cols)]);
			out[INDEX_3D_TO_1D(0, c, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(0, c - 1, cols)] + in[INDEX_2D_TO_1D(0, c + 1, cols)] + in[INDEX_2D_TO_1D(1, c, cols)]) / 3);
			out[INDEX_3D_TO_1D(0, c, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(1, c - 1, cols)] + in[INDEX_2D_TO_1D(1, c + 1, cols)]) >> 1);
			/* first row green pixel */
			out[INDEX_3D_TO_1D(0, c + 1, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(0, c, cols)] + in[INDEX_2D_TO_1D(0, c + 2, cols)]) >> 1);
			out[INDEX_3D_TO_1D(0, c + 1, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, c + 1, cols)]);
			out[INDEX_3D_TO_1D(0, c + 1, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(1, c + 1, cols)]);
			/* last row green pixel */
			out[INDEX_3D_TO_1D(last_row, c, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row - 1, c, cols)]);
			out[INDEX_3D_TO_1D(last_row, c, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, c, cols)]);
			out[INDEX_3D_TO_1D(last_row, c, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(last_row, c - 1, cols)] + in[INDEX_2D_TO_1D(last_row, c + 1, cols)]) >> 1);
			/* last row blue pixel */
			out[INDEX_3D_TO_1D(last_row, c + 1, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(last_row - 1, c, cols)] + in[INDEX_2D_TO_1D(last_row - 1, c + 2, cols)]) >> 1);
			out[INDEX_3D_TO_1D(last_row, c + 1, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(last_row, c, cols)] + in[INDEX_2D_TO_1D(last_row - 1, c + 1, cols)] + in[INDEX_2D_TO_1D(last_row, c + 2, cols)]) / 3);
			out[INDEX_3D_TO_1D(last_row, c + 1, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, c + 1, cols)]);
		}

		/* handle first and last cols */
		/*  | - | - | - | - | - | */
		/*  | * | - | - | - | * | */
		/*  | * | - | - | - | * | */
		/*  | * | - | - | - | * | */
		/*  | - | - | - | - | - | */
		for (r = 1; r < last_row; r += 2)
		{
			/* first col blue pixel */
			out[INDEX_3D_TO_1D(r, 0, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, 1, cols)] + in[INDEX_2D_TO_1D(r + 1, 1, cols)]) >> 1);
			out[INDEX_3D_TO_1D(r, 0, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, 0, cols)] + in[INDEX_2D_TO_1D(r, 1, cols)] + in[INDEX_2D_TO_1D(r + 1, 0, cols)]) / 3);
			out[INDEX_3D_TO_1D(r, 0, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, 0, cols)]);
			/* first col green pixel */
			out[INDEX_3D_TO_1D(r + 1, 0, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, 1, cols)]);
			out[INDEX_3D_TO_1D(r + 1, 0, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, 0, cols)]);
			out[INDEX_3D_TO_1D(r + 1, 0, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, 0, cols)] + in[INDEX_2D_TO_1D(r + 2, 0, cols)]) >> 1);
			/* last col green pixel */
			out[INDEX_3D_TO_1D(r, last_col, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, last_col, cols)] + in[INDEX_2D_TO_1D(r + 1, last_col, cols)]) >> 1);
			out[INDEX_3D_TO_1D(r, last_col, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, last_col, cols)]);
			out[INDEX_3D_TO_1D(r, last_col, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, last_col - 1, cols)]);
			/* last col red pixel */
			out[INDEX_3D_TO_1D(r + 1, last_col, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, last_col, cols)]);
			out[INDEX_3D_TO_1D(r + 1, last_col, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, last_col, cols)] + in[INDEX_2D_TO_1D(r + 1, last_col - 1, cols)] + in[INDEX_2D_TO_1D(r + 2, last_col, cols)]) / 3);
			out[INDEX_3D_TO_1D(r + 1, last_col, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, last_col - 1, cols)] + in[INDEX_2D_TO_1D(r + 2, last_col - 1, cols)]) >> 1);
		}

		/* handle corners */
		/*  | * | - | - | - | * | */
		/*  | - | - | - | - | - | */
		/*  | - | - | - | - | - | */
		/*  | - | - | - | - | - | */
		/*  | * | - | - | - | * | */
		/* [0,0] - green pixel red line */
		out[INDEX_3D_TO_1D(0, 0, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, 1, cols)]);
		out[INDEX_3D_TO_1D(0, 0, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, 0, cols)]);
		out[INDEX_3D_TO_1D(0, 0, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(1, 0, cols)]);
		/* [last_row,0] - blue pixel */
		out[INDEX_3D_TO_1D(last_row, 0, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row - 1, 1, cols)]);
		out[INDEX_3D_TO_1D(last_row, 0, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(last_row - 1, 0, cols)] + in[INDEX_2D_TO_1D(last_row, 1, cols)]) >> 1);
		out[INDEX_3D_TO_1D(last_row, 0, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, 0, cols)]);
		/* [0,last_col] - red pixel */
		out[INDEX_3D_TO_1D(0, last_col, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, last_col, cols)]);
		out[INDEX_3D_TO_1D(0, last_col, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(0, last_col - 1, cols)] + in[INDEX_2D_TO_1D(1, last_col, cols)]) >> 1);
		out[INDEX_3D_TO_1D(0, last_col, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(1, last_col - 1, cols)]);
		/* [last_row,last_col] - green pixel blue line */
		out[INDEX_3D_TO_1D(last_row, last_col, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row - 1, last_col, cols)]);
		out[INDEX_3D_TO_1D(last_row, last_col, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, last_col, cols)]);
		out[INDEX_3D_TO_1D(last_row, last_col, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, last_col - 1, cols)]);
    }
	else if (bayer_patern_type == INPUT_GBRG)
    {
        /* working on the center of the matrix */
		/*  | - | - | - | - | - | */
		/*  | - | * | * | * | - | */
		/*  | - | * | * | * | - | */
		/*  | - | * | * | * | - | */
		/*  | - | - | - | - | - | */
		/* leave out 1st and last row */

        /* working on the center of the matrix */
        for (r = 1; r < last_row; r += 2)
        {
            for (c = 1; c < last_col; c += 2)
            {
                /* green pixel red line (r,c) */
                out[INDEX_3D_TO_1D(r, c, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r + 1, c, cols)] + in[INDEX_2D_TO_1D(r - 1, c, cols)]) >> 1);
                out[INDEX_3D_TO_1D(r, c, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, c, cols)]);
                out[INDEX_3D_TO_1D(r, c, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c - 1, cols)] + in[INDEX_2D_TO_1D(r, c + 1, cols)]) >> 1);

                /* blue pixel (r, c+1) */
                out[INDEX_3D_TO_1D(r, c + 1, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r + 1, c, cols)] + in[INDEX_2D_TO_1D(r - 1, c, cols)] + in[INDEX_2D_TO_1D(r + 1, c + 2, cols)] + in[INDEX_2D_TO_1D(r - 1, c + 2, cols)]) >> 2);
                out[INDEX_3D_TO_1D(r, c + 1, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c, cols)] + in[INDEX_2D_TO_1D(r - 1, c + 1, cols)] + in[INDEX_2D_TO_1D(r + 1, c + 1, cols)] + in[INDEX_2D_TO_1D(r, c + 2, cols)]) >> 2);
                out[INDEX_3D_TO_1D(r, c + 1, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, c + 1, cols)]);

                /* red pixel (r+1, c) */
                out[INDEX_3D_TO_1D(r + 1, c, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, c, cols)]);
                out[INDEX_3D_TO_1D(r + 1, c, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c, cols)] + in[INDEX_2D_TO_1D(r + 1, c - 1, cols)] + in[INDEX_2D_TO_1D(r + 1, c + 1, cols)] + in[INDEX_2D_TO_1D(r + 2, c, cols)]) >> 2);
                out[INDEX_3D_TO_1D(r + 1, c, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c - 1, cols)] + in[INDEX_2D_TO_1D(r, c + 1, cols)] + in[INDEX_2D_TO_1D(r + 2, c - 1, cols)] + in[INDEX_2D_TO_1D(r + 2, c + 1, cols)]) >> 2);

                /* green pixel blue line (r+1, c+1) */
                out[INDEX_3D_TO_1D(r + 1, c + 1, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r + 1, c, cols)] + in[INDEX_2D_TO_1D(r + 1, c + 2, cols)]) >> 1);
                out[INDEX_3D_TO_1D(r + 1, c + 1, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, c + 1, cols)]);
                out[INDEX_3D_TO_1D(r + 1, c + 1, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c + 1, cols)] + in[INDEX_2D_TO_1D(r + 2, c + 1, cols)]) >> 1);
            }
        }

        /* / handle first and last rows */
		/*  | - | * | * | * | - | */
		/*  | - | - | - | - | - | */
		/*  | - | - | - | - | - | */
		/*  | - | - | - | - | - | */
		/*  | - | * | * | * | - | */
        for (c = 1; c < last_col; c += 2)
        {
            /* first row green pixel */
            out[INDEX_3D_TO_1D(0, c, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(1, c, cols)]);
            out[INDEX_3D_TO_1D(0, c, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, c, cols)]);
            out[INDEX_3D_TO_1D(0, c, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(0, c - 1, cols)] + in[INDEX_2D_TO_1D(0, c + 1, cols)]) >> 1);

            /* first row blue pixel */
            out[INDEX_3D_TO_1D(0, c + 1, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(1, c, cols)] + in[INDEX_2D_TO_1D(1, c + 2, cols)]) >> 1);
            out[INDEX_3D_TO_1D(0, c + 1, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(0, c, cols)] + in[INDEX_2D_TO_1D(1, c + 1, cols)] + in[INDEX_2D_TO_1D(0, c + 2, cols)]) / 3);
            out[INDEX_3D_TO_1D(0, c + 1, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, c + 1, cols)]);

            /* last row red pixel */
            out[INDEX_3D_TO_1D(last_row, c, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, c, cols)]);
            out[INDEX_3D_TO_1D(last_row, c, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(last_row - 1, c, cols)] + in[INDEX_2D_TO_1D(last_row, c - 1, cols)] + in[INDEX_2D_TO_1D(last_row, c + 1, cols)]) / 3);
            out[INDEX_3D_TO_1D(last_row, c, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(last_row - 1, c - 1, cols)] + in[INDEX_2D_TO_1D(last_row - 1, c + 1, cols)]) >> 1);

            /* last row green pixel */
            out[INDEX_3D_TO_1D(last_row, c + 1, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(last_row, c, cols)] + in[INDEX_2D_TO_1D(last_row, c + 2, cols)]) >> 1);
            out[INDEX_3D_TO_1D(last_row, c + 1, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, c + 1, cols)]);
            out[INDEX_3D_TO_1D(last_row, c + 1, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row - 1, c + 1, cols)]);
        }

       /* handle first and last cols */
		/*  | - | - | - | - | - | */
		/*  | * | - | - | - | * | */
		/*  | * | - | - | - | * | */
		/*  | * | - | - | - | * | */
		/*  | - | - | - | - | - | */
        for (r = 1; r < last_row; r += 2)
        {
            /* first col green pixel */
            out[INDEX_3D_TO_1D(r, 0, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, 1, cols)] + in[INDEX_2D_TO_1D(r + 1, 1, cols)]) >> 1);
            out[INDEX_3D_TO_1D(r, 0, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, 0, cols)]);
            out[INDEX_3D_TO_1D(r, 0, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, 1, cols)]);

            /* first col red pixel */
            out[INDEX_3D_TO_1D(r + 1, 0, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, 0, cols)]);
            out[INDEX_3D_TO_1D(r + 1, 0, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, 0, cols)] + in[INDEX_2D_TO_1D(r + 1, 1, cols)] + in[INDEX_2D_TO_1D(r + 2, 0, cols)]) / 3);
            out[INDEX_3D_TO_1D(r + 1, 0, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, 1, cols)] + in[INDEX_2D_TO_1D(r + 2, 1, cols)]) >> 1);

            /* last col blue pixel */
            out[INDEX_3D_TO_1D(r, last_col, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, last_col - 1, cols)] + in[INDEX_2D_TO_1D(r + 1, last_col - 1, cols)]) >> 1);
            out[INDEX_3D_TO_1D(r, last_col, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, last_col, cols)] + in[INDEX_2D_TO_1D(r, last_col - 1, cols)] + in[INDEX_2D_TO_1D(r + 1, last_col, cols)]) / 3);
            out[INDEX_3D_TO_1D(r, last_col, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, last_col, cols)]);

            /* last col green pixel */
            out[INDEX_3D_TO_1D(r + 1, last_col, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, last_col - 1, cols)]);
            out[INDEX_3D_TO_1D(r + 1, last_col, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, last_col, cols)]);
            out[INDEX_3D_TO_1D(r + 1, last_col, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, last_col, cols)] + in[INDEX_2D_TO_1D(r + 2, last_col, cols)]) >> 1);
        }

        /* handle corners */
		/*  | * | - | - | - | * | */
		/*  | - | - | - | - | - | */
		/*  | - | - | - | - | - | */
		/*  | - | - | - | - | - | */
		/*  | * | - | - | - | * | */
        /* [0,0] - green pixel */
        out[INDEX_3D_TO_1D(0, 0, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(1, 0, cols)]);
        out[INDEX_3D_TO_1D(0, 0, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, 0, cols)]);
        out[INDEX_3D_TO_1D(0, 0, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, 1, cols)]);

        /* [last_row,0] - red pixel */
        out[INDEX_3D_TO_1D(last_row, 0, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, 0, cols)]);
        out[INDEX_3D_TO_1D(last_row, 0, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(last_row - 1, 0, cols)] + in[INDEX_2D_TO_1D(last_row, 1, cols)]) >> 1);
        out[INDEX_3D_TO_1D(last_row, 0, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row - 1, 1, cols)]);

        /* [0,last_col] - blue pixel */
        out[INDEX_3D_TO_1D(0, last_col, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(1, last_col - 1, cols)]);
        out[INDEX_3D_TO_1D(0, last_col, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(0, last_col - 1, cols)] + in[INDEX_2D_TO_1D(1, last_col, cols)]) >> 1);
        out[INDEX_3D_TO_1D(0, last_col, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, last_col, cols)]);

        /* [last_row,last_col] - green pixel */
        out[INDEX_3D_TO_1D(last_row, last_col, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, last_col - 1, cols)]);
        out[INDEX_3D_TO_1D(last_row, last_col, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, last_col, cols)]);
        out[INDEX_3D_TO_1D(last_row, last_col, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row - 1, last_col, cols)]);
    } else if (bayer_patern_type == INPUT_BGGR) { /* bayer_patern_type == INPUT_BGGR */
		/* working on the center of the matrix */
		/*  | - | - | - | - | - | */
		/*  | - | * | * | * | - | */
		/*  | - | * | * | * | - | */
		/*  | - | * | * | * | - | */
		/*  | - | - | - | - | - | */
		/* leave out 1st and last row */
		for (r = 1; r < last_row; r += 2)
		{
			/* leave out 1st and last cols */
			for (c = 1; c < last_col; c += 2)
			{
				/* red pixel */
				out[INDEX_3D_TO_1D(r, c, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, c, cols)]);
				out[INDEX_3D_TO_1D(r, c, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, c, cols)] + in[INDEX_2D_TO_1D(r, c - 1, cols)] + in[INDEX_2D_TO_1D(r, c + 1, cols)] + in[INDEX_2D_TO_1D(r + 1, c, cols)]) >> 2);
				out[INDEX_3D_TO_1D(r, c, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, c - 1, cols)] + in[INDEX_2D_TO_1D(r - 1, c + 1, cols)] + in[INDEX_2D_TO_1D(r + 1, c - 1, cols)] + in[INDEX_2D_TO_1D(r + 1, c + 1, cols)]) >> 2);

				/* green pixel red line */
				out[INDEX_3D_TO_1D(r, c + 1, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c, cols)] + in[INDEX_2D_TO_1D(r, c + 2, cols)]) >> 1);
				out[INDEX_3D_TO_1D(r, c + 1, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, c + 1, cols)]);
				out[INDEX_3D_TO_1D(r, c + 1, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, c + 1, cols)] + in[INDEX_2D_TO_1D(r + 1, c + 1, cols)]) >> 1);

				/* green pixel blue line */
				out[INDEX_3D_TO_1D(r + 1, c, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c, cols)] + in[INDEX_2D_TO_1D(r + 2, c, cols)]) >> 1);
				out[INDEX_3D_TO_1D(r + 1, c, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, c, cols)]);
				out[INDEX_3D_TO_1D(r + 1, c, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r + 1, c - 1, cols)] + in[INDEX_2D_TO_1D(r + 1, c + 1, cols)]) >> 1);

				/* blue pixel */
				out[INDEX_3D_TO_1D(r + 1, c + 1, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c, cols)] + in[INDEX_2D_TO_1D(r, c + 2, cols)] + in[INDEX_2D_TO_1D(r + 2, c, cols)] + in[INDEX_2D_TO_1D(r + 2, c + 2, cols)]) >> 2);
				out[INDEX_3D_TO_1D(r + 1, c + 1, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, c + 1, cols)] + in[INDEX_2D_TO_1D(r + 1, c, cols)] + in[INDEX_2D_TO_1D(r + 1, c + 2, cols)] + in[INDEX_2D_TO_1D(r + 2, c + 1, cols)]) >> 2);
				out[INDEX_3D_TO_1D(r + 1, c + 1, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, c + 1, cols)]);

			}
		}
		/* handle edges without corners */

		/* handle first and last rows */
		/*  | - | * | * | * | - | */
		/*  | - | - | - | - | - | */
		/*  | - | - | - | - | - | */
		/*  | - | - | - | - | - | */
		/*  | - | * | * | * | - | */
		for (c = 1; c < last_col; c += 2)
		{
			/* first line green pixel */
			out[INDEX_3D_TO_1D(0, c, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(1, c, cols)]);
			out[INDEX_3D_TO_1D(0, c, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, c, cols)]);
			out[INDEX_3D_TO_1D(0, c, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(0, c - 1, cols)] + in[INDEX_2D_TO_1D(0, c + 1, cols)]) >> 1);
			/* first line blue pixel */
			out[INDEX_3D_TO_1D(0, c + 1, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(1, c, cols)] + in[INDEX_2D_TO_1D(1, c + 2, cols)]) >> 1);
			out[INDEX_3D_TO_1D(0, c + 1, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(0, c, cols)] + in[INDEX_2D_TO_1D(1, c + 1, cols)] + in[INDEX_2D_TO_1D(0, c + 2, cols)]) / 3);
			out[INDEX_3D_TO_1D(0, c + 1, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, c + 1, cols)]);
			/* last line red pixel */
			out[INDEX_3D_TO_1D(last_row, c, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, c, cols)]);
			out[INDEX_3D_TO_1D(last_row, c, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(last_row, c - 1, cols)] + in[INDEX_2D_TO_1D(last_row - 1, c, cols)] + in[INDEX_2D_TO_1D(last_row, c + 1, cols)]) / 3);
			out[INDEX_3D_TO_1D(last_row, c, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(last_row - 1, c - 1, cols)] + in[INDEX_2D_TO_1D(last_row - 1, c + 1, cols)]) >> 1);
			/* last line green pixel */
			out[INDEX_3D_TO_1D(last_row, c + 1, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(last_row, c, cols)] + in[INDEX_2D_TO_1D(last_row, c + 2, cols)]) >> 1);
			out[INDEX_3D_TO_1D(last_row, c + 1, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, c + 1, cols)]);
			out[INDEX_3D_TO_1D(last_row, c + 1, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row - 1, c + 1, cols)]);
		}

		/* handle first and last cols */
		/*  | - | - | - | - | - | */
		/*  | * | - | - | - | * | */
		/*  | * | - | - | - | * | */
		/*  | * | - | - | - | * | */
		/*  | - | - | - | - | - | */
		for (r = 1; r < last_row; r += 2)
		{
			/* first col green pixel */
			out[INDEX_3D_TO_1D(r, 0, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, 1, cols)]);
			out[INDEX_3D_TO_1D(r, 0, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, 0, cols)]);
			out[INDEX_3D_TO_1D(r, 0, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, 0, cols)] + in[INDEX_2D_TO_1D(r + 1, 0, cols)]) >> 1);
			/* first col blue pixel */
			out[INDEX_3D_TO_1D(r + 1, 0, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, 1, cols)] + in[INDEX_2D_TO_1D(r + 2, 1, cols)]) >> 1);
			out[INDEX_3D_TO_1D(r + 1, 0, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, 0, cols)] + in[INDEX_2D_TO_1D(r + 1, 1, cols)] + in[INDEX_2D_TO_1D(r + 2, 0, cols)]) / 3);
			out[INDEX_3D_TO_1D(r + 1, 0, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, 0, cols)]);
			/* last col red pixel */
			out[INDEX_3D_TO_1D(r, last_col, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r, last_col, cols)]);
			out[INDEX_3D_TO_1D(r, last_col, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, last_col, cols)] + in[INDEX_2D_TO_1D(r, last_col - 1, cols)] + in[INDEX_2D_TO_1D(r + 1, last_col, cols)]) / 3);
			out[INDEX_3D_TO_1D(r, last_col, B_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r - 1, last_col - 1, cols)] + in[INDEX_2D_TO_1D(r + 1, last_col - 1, cols)]) >> 1);
			/* last col green pixel */
			out[INDEX_3D_TO_1D(r + 1, last_col, R_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(r, last_col, cols)] + in[INDEX_2D_TO_1D(r + 2, last_col, cols)]) >> 1);
			out[INDEX_3D_TO_1D(r + 1, last_col, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, last_col, cols)]);
			out[INDEX_3D_TO_1D(r + 1, last_col, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(r + 1, last_col - 1, cols)]);
		}

		/* handle corners */
		/*  | * | - | - | - | * | */
		/*  | - | - | - | - | - | */
		/*  | - | - | - | - | - | */
		/*  | - | - | - | - | - | */
		/*  | * | - | - | - | * | */
		/* [0,0] - blue pixel */
		out[INDEX_3D_TO_1D(0, 0, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(1, 1, cols)]);
		out[INDEX_3D_TO_1D(0, 0, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(1, 0, cols)] + in[INDEX_2D_TO_1D(0, 1, cols)]) >> 1);
		out[INDEX_3D_TO_1D(0, 0, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, 0, cols)]);
		/* [last_row,0] - green pixel red line */
		out[INDEX_3D_TO_1D(last_row, 0, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, 1, cols)]);
		out[INDEX_3D_TO_1D(last_row, 0, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, 0, cols)]);
		out[INDEX_3D_TO_1D(last_row, 0, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row - 1, 0, cols)]);
		/* [0,last_col] - green pixel blue line */
		out[INDEX_3D_TO_1D(0, last_col, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(1, last_col, cols)]);
		out[INDEX_3D_TO_1D(0, last_col, G_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, last_col, cols)]);
		out[INDEX_3D_TO_1D(0, last_col, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(0, last_col - 1, cols)]);
		/* [last_row,last_col] - red pixel */
		out[INDEX_3D_TO_1D(last_row, last_col, R_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row, last_col, cols)]);
		out[INDEX_3D_TO_1D(last_row, last_col, G_PIXEL, cols)] = CAST_TYPE((in[INDEX_2D_TO_1D(last_row, last_col - 1, cols)] + in[INDEX_2D_TO_1D(last_row - 1, last_col, cols)]) >> 1);
		out[INDEX_3D_TO_1D(last_row, last_col, B_PIXEL, cols)] = CAST_TYPE(in[INDEX_2D_TO_1D(last_row - 1, last_col - 1, cols)]);
    } else {
		LOG_ERROR(LOG_MOD_GENERIC,"Error: Unsupported bayer_patern_type: %d\n", bayer_patern_type);
	}
}