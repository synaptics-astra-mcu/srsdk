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

#if CONFIG_VISION_SAMPLE_APP_ENABLED
#include "motion_detector.h"
#include "dev_common.h"

#if MOTION_DETECTION
#if defined(__ARMCC_VERSION)
__attribute__((section(".bss.NoInit.motion_detection"))) static uint8_t volatile p_motion_map[MOTION_IMAGE_SIZE];
__attribute__((section(".bss.NoInit.motion_detection"))) static uint8_t volatile p_last_frame_grayscale[MOTION_IMAGE_SIZE];
__attribute__((section(".bss.NoInit.motion_detection"))) static uint8_t volatile p_in_image_grayscale[MOTION_IMAGE_SIZE];
__attribute__((section(".bss.NoInit.motion_detection"))) static uint8_t volatile p_process_image[MOTION_IMAGE_SIZE];
__attribute__((section(".bss.NoInit.motion_detection"))) static uint8_t volatile p_grayscale[MOTION_IMAGE_SIZE];
#else
NO_INIT_ATTRIBUTE static uint8_t volatile p_motion_map[MOTION_IMAGE_SIZE];
NO_INIT_ATTRIBUTE static uint8_t volatile p_last_frame_grayscale[MOTION_IMAGE_SIZE];
NO_INIT_ATTRIBUTE static uint8_t volatile p_in_image_grayscale[MOTION_IMAGE_SIZE];
NO_INIT_ATTRIBUTE static uint8_t volatile p_process_image[MOTION_IMAGE_SIZE];
NO_INIT_ATTRIBUTE static uint8_t volatile p_grayscale[MOTION_IMAGE_SIZE];
#endif
#endif
st_motion_params *g_motion_params;

#if (INPUT_TYPE == INPUT_RGB)
static void rgb_to_grayscale(int8_t* p_rgb, int8_t* p_grayscale, int width, int height)
{
	int i, j;
	int8_t r, g, b, gray;

	for (i = 0; i < height; i++)
	{
		for (j = 0; j < width; j++)
		{
			/* Get the RGB values for the current pixel */
			r = p_rgb[(i * width + j) * 3];
			g = p_rgb[(i * width + j) * 3 + 1];
			b = p_rgb[(i * width + j) * 3 + 2];

			/* Calculate the grayscale value using the luminosity formula */
			/* (weighted average of R, G, and B components) */
			gray = (int8_t)((0.299 * r + 0.587 * g + 0.114 * b));

			/* Store the grayscale value in the gray_array */
			p_grayscale[i * width + j] = gray;
		}
	}
}
#endif

static void bayer_to_grayscale(uint8_t* p_bayer_frame)
{
	uint8_t sum, * p_grayscale;
	uint16_t r, g, b;
	int i, j, row0, row1, out_row, out_width, in_width, in_height, grayscale_pos;

	p_grayscale = g_motion_params->p_in_image_grayscale;
	out_width = g_motion_params->motion_map_width;
	in_width = g_motion_params->image_width;
	in_height = g_motion_params->image_height;

	for (i = 0; i < in_height; i += BAYER_STRIDE_STEP)
	{
		row0 = i * in_width;
		row1 = row0 + in_width;
		out_row = i >> 1;
		grayscale_pos = out_row * out_width;
		for (j = 0; j < in_width; j += BAYER_STRIDE_STEP)
		{
#if (INPUT_TYPE == INPUT_BGGR)
			r = p_bayer_frame[row1 + (j + 1)];										/* red value */
			g = (p_bayer_frame[row0 + (j + 1)] + p_bayer_frame[row1 + j]) >> 1;		/* 2 values of green */
			b = p_bayer_frame[row0 + j];											/* blue value */
#elif (INPUT_TYPE == INPUT_GRBG)
			r = p_bayer_frame[row0 + (j + 1)];										/* red value */
			g = (p_bayer_frame[row0 + j] + p_bayer_frame[row1 + (j + 1)]) >> 1;		/* 2 values of green */
			b = p_bayer_frame[row1 + j];											/* blue value */
#endif
			sum = (uint8_t)(0.299 * r + 0.587 * g + 0.114 * b);									/* avarage of the rgb values for the grayscale pixel */
			p_grayscale[grayscale_pos + (j >> 1)] = sum;							/* output shape is half of the input shape */
		}
	}
}


static void copy_last_frame()
{
	int i, size;
	uint8_t* p_in_frame, * p_last_frame;

	p_in_frame = g_motion_params->p_in_image_grayscale;
	p_last_frame = g_motion_params->p_last_frame_grayscale;
	size = g_motion_params->motion_map_size;

	for (i = 0; i < size; i++)
	{
		p_last_frame[i] = p_in_frame[i];
	}
}


static void conv_2d_motion_map()
{
#if MOTION_DETECTION
	int i, j, m, n, mm, nn, ii, jj, pass_thresh_sum, pos, motion_map_size;
	float sum, illumination_change, thresh, * p_kernel;
	uint16_t height, width;
	uint8_t* p_process_image, * p_motion_map;

	height = g_motion_params->motion_map_height;
	width = g_motion_params->motion_map_width;
	thresh = g_motion_params->open_close_thresh;
	p_process_image = g_motion_params->p_process_image;
	p_motion_map = g_motion_params->p_motion_map;
	p_kernel = g_motion_params->p_open_close_kernel;
	motion_map_size = g_motion_params->motion_map_size;
	pass_thresh_sum = 0;

	for (i = 0; i < height; ++i)
	{
		pos = i * width;
		for (j = 0; j < width; ++j)
		{
			sum = 0;
			for (m = 0; m < KERNEL_SIZE; ++m)
			{
				mm = KERNEL_SIZE - 1 - m;
				for (n = 0; n < KERNEL_SIZE; ++n)
				{
					nn = KERNEL_SIZE - 1 - n;
					ii = i + (m - 1);
					jj = j + (n - 1);
					if (ii >= 0 && ii < height && jj >= 0 && jj < width)
					{
						sum += p_process_image[ii * width + jj] * p_kernel[mm * KERNEL_SIZE + nn];
					}
				}
			}

			/* if (sum > thresh) */
			/* { */
			/* 	p_motion_map[pos + j] = 1; */
			/* 	pass_thresh_sum++; */
			/* } */
			/* else */
			/* { */
			/* 	p_motion_map[pos + j] = 0; */
			/* } */
			/* optimization: */
			p_motion_map[pos + j] = (uint8_t)(sum > thresh);
			pass_thresh_sum += (uint8_t)(sum > thresh);
		}
	}
	illumination_change = (float)pass_thresh_sum / motion_map_size;
	if (illumination_change > ILLUMINATION_THRESH)
	{
		/* return zero motion map */
		for (i = 0; i < motion_map_size; i++)
		{
			p_motion_map[i] = 0;
		}
	}
#endif /* MOTION_DETECTION */
}


static int clip(int min, int max, int value)
{
	int ret_val = value;
	if (value > max)
	{
		ret_val = max;
	}
	else if (value < min)
	{
		ret_val = min;
	}
	return ret_val;
}


static float calc_box_movement_value(int p_box[BOX_POINTS])
{
#if MOTION_DETECTION
	int  x, y, x_max, y_max, x_min, y_min, movement_sum, box_pixels, height, width;
	float box_movement_val;

#if (INPUT_TYPE == INPUT_RGB)
	/*
	width = g_motion_params->image_width;
	height = g_motion_params->image_height;
	x_min = clip(0, width - 1, p_box[X1_POS]);
	y_min = clip(0, height - 1, p_box[Y1_POS]);
	x_max = clip(0, width - 1, p_box[X2_POS]);
	y_max = clip(0, height - 1, p_box[Y2_POS]);
	*/
	/* Temp change */
	height = g_motion_params->motion_map_height;
	width = g_motion_params->motion_map_width;
	x_min = clip(0, width - 1, (p_box[X1_POS] >> 1));
	y_min = clip(0, height - 1, (p_box[Y1_POS] >> 1));
	x_max = clip(0, width - 1, (p_box[X2_POS] >> 1));
	y_max = clip(0, height - 1, (p_box[Y2_POS] >> 1));
#elif (INPUT_TYPE == INPUT_BGGR) || (INPUT_TYPE == INPUT_GRBG)
	height = g_motion_params->motion_map_height;
	width = g_motion_params->motion_map_width;
	x_min = clip(0, width - 1, (p_box[X1_POS] >> 1));
	y_min = clip(0, height - 1, (p_box[Y1_POS] >> 1));
	x_max = clip(0, width - 1, (p_box[X2_POS] >> 1));
	y_max = clip(0, height - 1, (p_box[Y2_POS] >> 1));
#endif

	movement_sum = 0;
	box_pixels = 0;
	/* iterate over the box pixels and sum the motion value of each pixel */
	for (y = y_min; y < y_max; y++)
	{
		for (x = x_min; x < x_max; x++)
		{
			box_pixels++;
			movement_sum += g_motion_params->p_motion_map[y * width + x];
		}
	}
	/* avoid division by 0 */
	if (box_pixels == 0)
	{
		box_movement_val = 0;
	}
	else
	{
		box_movement_val = (float)movement_sum / box_pixels;
	}
	return box_movement_val;
#else /* If MOTION_DETECTION is NOT defined */
    return 0.0f; /* Return a default value when motion detection is disabled */
#endif /* MOTION_DETECTION */
}


void motion_detector_calc_motion_map(int enable, uint8_t* p_image)
{
#if MOTION_DETECTION
	if (!enable)
		return;

	uint16_t abs_diff;
	int i, motion_map_size;

	motion_map_size = g_motion_params->motion_map_size;

	/* reset the detections array */
	for (i = 0; i < MAX_DETECTION; i++)
	{
		g_motion_params->p_valid_detection[i] = 0;
	}

#if (INPUT_TYPE == INPUT_RGB)
	rgb_to_grayscale(p_image, p_grayscale, (MOTION_WIDTH), (MOTION_HEIGHT));
#else
	bayer_to_grayscale(p_image);
#endif

	if (g_motion_params->last_frame_valid == false)
	{
		/* First Frame */
		copy_last_frame();
		g_motion_params->last_frame_valid = true;
		/* return zero motion map */
		for (i = 0; i < motion_map_size; i++)
		{
			g_motion_params->p_motion_map[i] = 0;
		}
	}
	else
	{
		for (i = 0; i < motion_map_size; i++)
		{
			/* calculate abs diff between the images and compare to threshold */
			abs_diff = ABS_DIFF(g_motion_params->p_in_image_grayscale[i], g_motion_params->p_last_frame_grayscale[i]);
			g_motion_params->p_process_image[i] = (uint8_t)(abs_diff > g_motion_params->diff_thresh);
		}
		conv_2d_motion_map();
		copy_last_frame();
	}
#endif /* MOTION_DETECTION */
}


void motion_detector_filter(int enable, matrix_t *detection_matrix)
{
#if MOTION_DETECTION
	if (!enable)
		return;

	int i, j, box_pos, write_idx, p_box[BOX_POINTS];
	float box_movement, conf;

	write_idx = 0;

	if (g_motion_params->first_frame == true)
	{
		g_motion_params->first_frame = false;
	}
	else
	{
		for (i = 0; i < detection_matrix->rows; i++)
		{
			box_pos = i * detection_matrix->cols;
			p_box[X1_POS] = (int)detection_matrix->p_array[box_pos + X1_POS];
			p_box[Y1_POS] = (int)detection_matrix->p_array[box_pos + Y1_POS];
			p_box[X2_POS] = (int)detection_matrix->p_array[box_pos + X2_POS];
			p_box[Y2_POS] = (int)detection_matrix->p_array[box_pos + Y2_POS];
			conf = detection_matrix->p_array[box_pos + CONF_POS];
			box_movement = calc_box_movement_value(p_box);

			if (box_movement > g_motion_params->box_movement_thresh || conf > g_motion_params->static_conf_thresh)
			{
				/* detection is valid */
				g_motion_params->p_valid_detection[i] = 1;
			}
		}

		for (i = 0; i < detection_matrix->rows; i++)
		{
			if (g_motion_params->p_valid_detection[i] == 1)
			{
				if (write_idx != i)
				{
					/* Copy the row that we want to the new position in the matrix */
					for (j = 0; j < detection_matrix->cols; j++)
					{
						detection_matrix->p_array[write_idx * detection_matrix->cols + j] = detection_matrix->p_array[i * detection_matrix->cols + j];
					}
				}
				write_idx++;
			}
		}
		/* update the new number of valid boxes at the detection matrix */
		detection_matrix->rows = write_idx;
	}
#endif /* MOTION_DETECTION */
}


void motion_detector_init(int enable)
{
#if MOTION_DETECTION
	if (!enable)
		return;

	int i;
	float kernel_value;

	g_motion_params = NULL;
	g_motion_params = (st_motion_params*)malloc(sizeof(st_motion_params));
	if (g_motion_params == NULL)
	{
		LOG_ERROR(LOG_MOD_GENERIC, "st_motion_params NULL pointer\n");
	}

	g_motion_params->image_height = IMAGE_HEIGHT;
	g_motion_params->image_width = IMAGE_WIDTH;
	g_motion_params->motion_map_height = IMAGE_HEIGHT >> 1;
	g_motion_params->motion_map_width = IMAGE_WIDTH >> 1;
	g_motion_params->static_conf_thresh = STATIC_CONF_THRESH;
	g_motion_params->first_frame = true;
	g_motion_params->box_movement_thresh = MOTION_BOX_MOVMENT_THRESH;
	g_motion_params->diff_thresh = MOTION_DIFF_THRESH_INT8;
	g_motion_params->last_frame_valid = false;
	g_motion_params->open_close_thresh = MOTION_OPEN_CLOSE_THRESH;
	g_motion_params->motion_map_size = MOTION_IMAGE_SIZE;

	kernel_value = 1 / ((float)2.0 * KERNEL_SIZE);
	for (i = 0; i < KERNEL_SIZE * KERNEL_SIZE; i++)
	{
		g_motion_params->p_open_close_kernel[i] = kernel_value;
	}

	g_motion_params->p_motion_map = (uint8_t*)p_motion_map;
	g_motion_params->p_last_frame_grayscale = (uint8_t*)p_last_frame_grayscale;
	g_motion_params->p_in_image_grayscale = (uint8_t*)p_in_image_grayscale;
	g_motion_params->p_process_image = (uint8_t*)p_process_image;
#endif /* MOTION_DETECTION */
}


void motion_detector_kill(int enable)
{
#if MOTION_DETECTION
	if (!enable)
		return;

	/* release memory */
	free(g_motion_params->p_motion_map);
	free(g_motion_params->p_last_frame_grayscale);
	free(g_motion_params->p_in_image_grayscale);
	free(g_motion_params->p_process_image);
	free(g_motion_params);

#endif /* MOTION_DETECTION */
}
#endif
