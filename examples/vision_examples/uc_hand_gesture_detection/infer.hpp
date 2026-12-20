/*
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
 *
 * \file infer.hpp
 *
 * \brief	Vision use case uses Inference APIs to perform
 * 			asynchronous inference of a single model with callback
 * \details	The NN task creates an inference job, loads a model, loads input and initiate
 * 			async call with a callback which is triggered when inference results are ready
 */

#ifndef __INFER_H__
#define __INFER_H__

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                             Include files
*******************************************************************************/

#include <stdint.h>

/*******************************************************************************
*                             Macro definitions
*******************************************************************************/

/**
 * \addtogroup group_tensor_macro_definitions
 * \{
 * \brief Macro definitions for tensor inference configurations.
 */

/** Maximum number of dimensions supported for a tensor */
#define TENSOR_MAX_DIMENSION    4

/** Enable (1) or disable (0) UC profiling information logging */
#define UC_PROFILING_INFO       0

/** \} group_tensor_macro_definitions */


#define HAND_GESTURE_DETECTION_HD_MODEL            1
#define HAND_GESTURE_DETECTION_320_320_MODEL       2

/*******************************************************************************
*                            Structs & Global Variables
*******************************************************************************/
 
/**
 * \addtogroup group_tensor_parameters
 * \{
 * \brief Structures and global variables used for model tensor output handling.
 */

/**
 * \brief Structure holding parameters of an output tensor.
 */
typedef struct
{
    float scale;                               /* Scale factor for dequantization */
    int8_t offset;                             /* Zero-point offset for dequantization */
    int8_t dim_len;                            /* Number of dimensions */
    int32_t dim[TENSOR_MAX_DIMENSION];         /* Dimension sizes of the tensor */
    int8_t *output;                            /* Pointer to the raw output data */
    void *tensor;                              /* Pointer to the output tensor object */
} tens_params_t;

/**
 * \brief Pointer to an array of all output tensor parameters.
 */
extern tens_params_t *g_all_tens_params;

/**
 * \brief Number of output tensors currently available.
 */
extern int g_all_tens_num;

/**
 * \brief Maximum number of output tensors supported.
 */
extern int g_all_tens_max;

/** \} group_tensor_parameters */

/*******************************************************************************
*                             Status codes
*******************************************************************************/

/**
 * \brief Status codes returned by inference functions.
 */
typedef enum
{
    INFER_SUCCESS = 0,        /* Inference operation successful */
    INFER_FAILURE = -1        /* Inference operation failed */
} infer_status_en;

/*******************************************************************************
*                             Type Definitions
*******************************************************************************/

/**
 * \typedef infer_status_t
 * \brief 32-bit signed integer used for inference status codes.
 *
 * Used with \ref INFER_SUCCESS and \ref INFER_FAILURE.
 */
typedef int32_t infer_status_t;

/*******************************************************************************
*                            Function Declarations
*******************************************************************************/

/**
 * \brief Initializes the model and returns a pointer to the input buffer.
 *
 * \param input_size Pointer to integer to store the input buffer size.
 * 
 * \return int8_t* Pointer to the input buffer; NULL on failure.
 */
int8_t *infer_init(int *input_size, int model_idx);

/**
 * \brief Initializes inference environment and resources.
 *
 * \param None
 * 
 * \return infer_status_t INFER_SUCCESS on success, INFER_FAILURE on error.
 */
infer_status_t infer_setup(void);

/**
 * \brief Runs inference on the provided model input.
 *
 * \param model_input Pointer to the input buffer for inference.
 * \param argument Optional argument used during inference.
 * 
 * \return infer_status_t INFER_SUCCESS if inference succeeds, INFER_FAILURE otherwise.
 */
infer_status_t infer_run_hd(int8_t *model_input, void *argument);

/**
 * \brief Runs inference on the provided model input.
 *
 * \param model_input Pointer to the input buffer for inference.
 * \param argument Optional argument used during inference.
 * 
 * \return infer_status_t INFER_SUCCESS if inference succeeds, INFER_FAILURE otherwise.
 */
infer_status_t infer_run_320_320(int8_t *model_input, void *argument);

/**
 * \brief Completes inference for a 320x320 model and extracts output tensor parameters.
 *
 * This function waits until the inference job is completed, verifies the
 * status, and extracts the tensor parameters for all available outputs.
 *
 * \return infer_status_t INFER_SUCCESS on success, INFER_FAILURE on error.
 */
infer_status_t infer_320_320_complete(void);
#endif /* CONFIG_MODULE_ARM_NPU_ENABLED */

#ifdef __cplusplus
}
#endif
