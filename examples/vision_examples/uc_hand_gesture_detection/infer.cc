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
* \file infer.cc
*
* \brief	Vision use case uses Inference APIs to perform
* 		asynchronous inference of a single model with callback
* \details	The NN task creates an inference job, loads a model, loads input and initiate
* 		async call with a callback which is triggered when inference results are ready
*/
/******************************* Include files ********************************* */
#include "infer.hpp"
#include "inference_attributes.hpp"
#include "infer_job.hpp"
#include "logger.h"
#include "syna_device.h"
#if CONFIG_INFRA_PROFILER_ENABLED
#include "Profiler.hpp"
#endif
#include "usb.h"

/***************************** Flash related definitions ************************ */
/* 32byte BootCommand + 96byte Header + 512byte Signature */
#define APP_INFER_FLASH_HEADER_SIZE                 CONFIG_APP_INFER_FLASH_HEADER_SIZE

/* Model offsets relative to XSPI base address */
#define APP_INFER_FLASH_MODEL_A_OFFSET              CONFIG_APP_INFER_FLASH_MODEL_A_OFFSET
#define APP_INFER_NVM_A_OFFSET_IN_FLASH             CONFIG_APP_INFER_NVM_A_OFFSET_IN_FLASH
#define APP_INFER_FLASH_MODEL_B_OFFSET              CONFIG_APP_INFER_FLASH_MODEL_B_OFFSET
#define APP_INFER_NVM_B_OFFSET_IN_FLASH             CONFIG_APP_INFER_NVM_B_OFFSET_IN_FLASH

/* NVM A address in flash: {0x3C00_0000 + 0x94} */
#define INFER_NVM_A_OFFSET                      *(uint32_t*)(MEMMAP_XSPI_XIP_BASE_ADDRESS  + \
                                                APP_INFER_NVM_A_OFFSET_IN_FLASH)

/* NVM B address in flash: {0x3C00_0000 + 0x98} */ 
#define INFER_NVM_B_OFFSET                      *(uint32_t*)(MEMMAP_XSPI_XIP_BASE_ADDRESS  + \
                                                APP_INFER_NVM_B_OFFSET_IN_FLASH)

/* Model A address in flash: 0x3C00_0000 + {0x3C00_0000 + 0x4A000  + 0x1C} + 0x280 */
#define INFER_FLASH_MODEL_A_LOCATION            (MEMMAP_XSPI_XIP_BASE_ADDRESS                    \
                                                + *(uint32_t*)(MEMMAP_XSPI_XIP_BASE_ADDRESS +    \
                                                INFER_NVM_A_OFFSET + APP_INFER_FLASH_MODEL_A_OFFSET) \
                                                + APP_INFER_FLASH_HEADER_SIZE)

/* Model B address in flash: 0x3C00_0000 + {0x3C00_0000 + 0x4B000  + 0x20} + 0x280 */
#define INFER_FLASH_MODEL_B_LOCATION            (MEMMAP_XSPI_XIP_BASE_ADDRESS                    \
                                                + *(uint32_t*)(MEMMAP_XSPI_XIP_BASE_ADDRESS +    \
                                                INFER_NVM_B_OFFSET + APP_INFER_FLASH_MODEL_B_OFFSET) \
                                                + APP_INFER_FLASH_HEADER_SIZE)

/***************************** Macro definitions ******************************* */

/**
* \addtogroup TensorArenaConfig
* \{
* \brief Configuration macros for selecting appropriate tensor arena size 
* based on model resolution.
*/

#define TENSOR_ARENA_HD_SIZE                       1740000    /* Tensor arena size for HD model */
#define OUTPUT_BUFFER_OFFSET                       1300000    /* Offset (in bytes) to store resized cropped image output */
#define TENSOR_ARENA_SECOND_OFFSET                 1050000    /* Offset for second model's tensor arena (inference scratch) */
#define MODEL_WEIGHTS_OFFSET                       640        /* Offset for Model weights */

/** \} TensorArenaConfig */

/* *************************** Variable Definitions ***************************** */
namespace model_hand_gesture_hd_flash {
    extern tflite::MicroOpResolver& get_resolver(void);
}
namespace model_hand_gesture_320_320_flash {
    extern tflite::MicroOpResolver& get_resolver(void);
}
/* Tensor arena used for model inference activations */
uint8_t tensor_arena[TENSOR_ARENA_HD_SIZE] ACTIVATION_BUF_ATTRIBUTE;
/* Signals the application from the callback when inference is finished */
static SemaphoreHandle_t model_sem;	 
static int print_info_once = 1; 	 /* Flag to print model info only once */
extern int8_t* g_infer_output; 		 /* Pointer to inference output data */
extern tens_params_t* g_tens_params; 	 /* Pointer to current tensor parameters */
int g_all_tens_max = CONFIG_APP_MAX_TENSORS; /* Maximum number of tensors supported */
int g_all_tens_num = 0; 		 /* Current number of tensors used */
tens_params_t* g_all_tens_params; 	 /* Pointer to array of all tensor parameters */
const uint8_t* model_ptr = NULL; 	 /* Pointer to the model data in memory */
infer_job *job = NULL; 			 /* Pointer to inference job instance */
uint8_t* second_model_weights = &tensor_arena[0];  /* Base address for second model's weights */
uint8_t* second_model_tensor_arena = &tensor_arena[TENSOR_ARENA_SECOND_OFFSET];  /* Scratch buffer for second model's inference */
uint8_t* output_buffer = &tensor_arena[OUTPUT_BUFFER_OFFSET];  /* Buffer to store resized cropped image */
int parallel_frame_check = 0; /*Parallel frame capture check flag*/

/* **************************** Function definitions **************************** */
/**
 * \brief Initializes inference environment and resources.
 *
 * \param None
 * 
 * \return infer_status_t INFER_SUCCESS on success, INFER_FAILURE on error.
 */
infer_status_t infer_setup(void)
{
    infer_job::setup();
    model_sem = xSemaphoreCreateBinary();
    if (model_sem == nullptr) {
        LOG_ERROR(LOG_MOD_INFERENCE, "Semaphore creation failed\n");
        return INFER_FAILURE;
    }
    g_all_tens_params = (tens_params_t *)malloc(sizeof(g_all_tens_params[0]) * CONFIG_APP_MAX_TENSORS);
    if (g_all_tens_params == nullptr) {
        LOG_ERROR(LOG_MOD_INFERENCE, "Failed to allocate memory for tensor parameters\n");
        return INFER_FAILURE;
    }
    return INFER_SUCCESS;
}

/**
 * \brief Extracts tensor parameters from the output of an inference job.
 *
 * \param job Pointer to inference job.
 * \param tensor_index Index of the output tensor to extract.
 * \param params Structure to hold tensor metadata.
 * 
 * \return infer_status_t INFER_SUCCESS on success, INFER_FAILURE on invalid input or errors.
 */
infer_status_t infer_setup_tens_params(infer_job *job, int tensor_index, tens_params_t *params)
{
    if (!job || !params || tensor_index < 0 || tensor_index >= CONFIG_APP_MAX_TENSORS) {
        LOG_ERROR(LOG_MOD_INFERENCE, "Invalid parameters to infer_setup_tens_params\n");
        return INFER_FAILURE;
    }
    params->output  = job->get_output_buffer(tensor_index);
    params->dim_len = job->get_output_dim_size(tensor_index);
    params->scale   = job->get_output_scale(tensor_index);
    params->offset  = job->get_output_zero_point(tensor_index);
    job->get_output_dims(tensor_index, params->dim);
    params->tensor  = (void *)job->get_output_tensor(tensor_index);
    return INFER_SUCCESS;
}

/**
 * \brief Initializes the model and returns a pointer to the input buffer.
 *
 * \param input_size Pointer to integer to store the input buffer size.
 * 
 * \return int8_t* Pointer to the input buffer; NULL on failure.
 */
int8_t* infer_init(int *input_size, int model_idx)
{
    bool status = false;
    size_t arena_used;
    int8_t *input_data = NULL;
    if (!input_size) {
        LOG_ERROR(LOG_MOD_INFERENCE, "infer_init: input_size is NULL\n");
        return NULL;
    }
    /* Delete previous job if any */
    if (job) {
        delete job;
        job = nullptr;
    }
    job = new infer_job();
    if (!job) {
        LOG_ERROR(LOG_MOD_INFERENCE, "infer_init: failed to allocate infer_job\n");
        return NULL;
    }
    /* Select model based on index */
    switch (model_idx) {
        case HAND_GESTURE_DETECTION_HD_MODEL:
            model_ptr = (uint8_t*)INFER_FLASH_MODEL_A_LOCATION;
            status = job->init(model_ptr, tensor_arena, sizeof(tensor_arena),
                               model_hand_gesture_hd_flash::get_resolver());
            break;
        case HAND_GESTURE_DETECTION_320_320_MODEL:
            model_ptr = (uint8_t*)INFER_FLASH_MODEL_B_LOCATION;
            status = job->init(model_ptr, tensor_arena, sizeof(tensor_arena),
                               model_hand_gesture_320_320_flash::get_resolver());
            break;
        default:
            LOG_ERROR(LOG_MOD_INFERENCE, "infer_init: Invalid model index: %d\n", model_idx);
            delete job;
            job = nullptr;
            return NULL;
    }
    /* Check model init status */
    if (!status) {
        LOG_ERROR(LOG_MOD_INFERENCE, "infer_init: Model init failed\n");
        vTaskDelay(100);
        delete job;
        job = nullptr;
        return NULL;
    }
    /* Log arena usage once */
    if (print_info_once) {
        arena_used = job->get_used_tensor_arena_size();
#if UC_PROFILING_INFO
        LOG_INFO(LOG_MOD_INFERENCE, "Arena size provided : %d bytes\n", sizeof(tensor_arena));
        LOG_INFO(LOG_MOD_INFERENCE, "Memory used by the model : %d bytes\n", arena_used);
#endif
        print_info_once = 1;
    }
    *input_size = job->get_input_size(CONFIG_APP_INFER_INPUT_INDEX);
    input_data = job->get_input_buffer(CONFIG_APP_INFER_INPUT_INDEX);
    if (!input_data) {
        LOG_ERROR(LOG_MOD_INFERENCE, "infer_init: input buffer is NULL\n");
        delete job;
        job = nullptr;
        return NULL;
    }
#if UC_PROFILING_INFO
    LOG_DEBUG(LOG_MOD_GENERIC, "Address for input_data: %p\n", (void *)input_data);
#endif
    return input_data;
}

/**
 * \brief Runs inference on the provided model input.
 *
 * \param model_input Pointer to the input buffer for inference.
 * \param argument Optional argument used during inference.
 * 
 * \return infer_status_t INFER_SUCCESS if inference succeeds, INFER_FAILURE otherwise.
 */
infer_status_t infer_run_hd(int8_t *model_input, void *argument)
{
    model_ptr = (uint8_t*)INFER_FLASH_MODEL_A_LOCATION;
    infer_job job;
    g_all_tens_num = 0;
    if (!job.init(model_ptr, tensor_arena, sizeof(tensor_arena), \
        model_hand_gesture_hd_flash::get_resolver())) {
        LOG_ERROR(LOG_MOD_INFERENCE, "Model init failed\n");
        return INFER_FAILURE;
    }
    if (!model_input) {
        LOG_ERROR(LOG_MOD_INFERENCE, "infer_run: job or input is NULL\n");
        return INFER_FAILURE;
    }
    job.set_input_data(CONFIG_APP_INFER_INPUT_INDEX, model_input);
    int model_rc = job.invoke();
    if (model_rc != kTfLiteOk) {
        LOG_INFO(LOG_MOD_GENERIC, "Failed to run inference\n");
        vTaskDelay(100);
        return INFER_FAILURE;
    }
    while (g_all_tens_num < job.get_num_of_outputs()) {
        if (infer_setup_tens_params(&job, g_all_tens_num, \
            &g_all_tens_params[g_all_tens_num]) != INFER_SUCCESS) {
            LOG_ERROR(LOG_MOD_INFERENCE, "Failed to extract tensor parameters\n");
            return INFER_FAILURE;
        }
        g_all_tens_num++;
    }
    return INFER_SUCCESS;
}

/**
 * \brief Runs inference on the provided model input.
 *
 * \param model_input Pointer to the input buffer for inference.
 * \param argument Optional argument used during inference.
 * 
 * \return infer_status_t INFER_SUCCESS if inference succeeds, INFER_FAILURE otherwise.
 */
infer_status_t infer_run_320_320(int8_t *model_input, void *argument)
{
    /* 1. Model weights are already loaded into second_model_weights */
    uint8_t* model_ptr = second_model_weights + MODEL_WEIGHTS_OFFSET;
    /* 2. Use the offset part of tensor_arena for tensor allocations */
    uint8_t* tensor_buffer = second_model_tensor_arena;
    size_t tensor_buffer_size = TENSOR_ARENA_HD_SIZE - TENSOR_ARENA_SECOND_OFFSET;
    g_all_tens_num = 0;
    // Ensure previous job is deleted before creating a new one
    if (job) {
        delete job;
        job = nullptr;
    }
    job = new infer_job();
    if (!job) {
        LOG_ERROR(LOG_MOD_INFERENCE, "Failed to allocate infer_job\n");
        return INFER_FAILURE;
    }
    if (!job->init(model_ptr, tensor_buffer, tensor_buffer_size,
        model_hand_gesture_320_320_flash::get_resolver())) {
        LOG_ERROR(LOG_MOD_INFERENCE, "Model init failed\n");
        delete job;
        job = nullptr;
        return INFER_FAILURE;
    }
    if (!model_input) {
        LOG_ERROR(LOG_MOD_INFERENCE, "infer_run: input is NULL\n");
        delete job;
        job = nullptr;
        return INFER_FAILURE;
    }
    job->set_input_data(CONFIG_APP_INFER_INPUT_INDEX, model_input);
    job->invoke_async(infer_job::infer_sync_callback,0);
    return INFER_SUCCESS;
}

/**
 * \brief Completes inference for a 320x320 model and extracts output tensor parameters.
 *
 * This function waits until the inference job is completed, verifies the
 * status, and extracts the tensor parameters for all available outputs.
 *
 * \return infer_status_t INFER_SUCCESS on success, INFER_FAILURE on error.
 */
infer_status_t infer_320_320_complete(void) 
{
    parallel_frame_check = 1;
    job->wait_for_infer_done(portMAX_DELAY);
    while (g_all_tens_num < job->get_num_of_outputs()) {
        if (infer_setup_tens_params(job, g_all_tens_num, \
            &g_all_tens_params[g_all_tens_num]) != INFER_SUCCESS) {
            LOG_ERROR(LOG_MOD_INFERENCE, "Failed to extract tensor parameters\n");
            return INFER_FAILURE;
        }
        g_all_tens_num++;
    }
    return INFER_SUCCESS;
}
