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


/******************************* Include files ********************************* */

#include "infer.hpp"
#include "inference_attributes.hpp"
#include "infer_job.hpp"
#include "logger.h"
#include "syna_device.h"
#if CONFIG_MODULE_PROFILER_ENABLED
#include "Profiler.hpp"
#endif
#include "syna_system_init.h"
#include "usb.h"

/***************************** Flash related definitions ************************ */

/* 32byte BootCommand + 96byte Header + 512byte Signature */

#define INFER_FLASH_HEADER_SIZE                 CONFIG_INFER_FLASH_HEADER_SIZE

/* Model offsets relative to XSPI base address */
#define INFER_FLASH_MODEL_A_OFFSET              CONFIG_INFER_FLASH_MODEL_A_OFFSET
#define INFER_NVM_A_OFFSET_IN_FLASH             CONFIG_INFER_NVM_A_OFFSET_IN_FLASH

#define INFER_FLASH_MODEL_B_OFFSET              CONFIG_INFER_FLASH_MODEL_B_OFFSET
#define INFER_NVM_B_OFFSET_IN_FLASH             CONFIG_INFER_NVM_B_OFFSET_IN_FLASH

/* NVM A address in flash: {0x3C00_0000 + 0x94} */
#define INFER_NVM_A_OFFSET                      *(uint32_t*)(MEMMAP_XSPI_XIP_BASE_ADDRESS  + INFER_NVM_A_OFFSET_IN_FLASH)
/* NVM B address in flash: {0x3C00_0000 + 0x98} */ 
#define INFER_NVM_B_OFFSET                      *(uint32_t*)(MEMMAP_XSPI_XIP_BASE_ADDRESS  + INFER_NVM_B_OFFSET_IN_FLASH)

/* Model A address in flash: 0x3C00_0000 + {0x3C00_0000 + 0x4A000  + 0x1C} + 0x280 */
#define INFER_FLASH_MODEL_A_LOCATION            (MEMMAP_XSPI_XIP_BASE_ADDRESS \
                                                        + *(uint32_t*)(MEMMAP_XSPI_XIP_BASE_ADDRESS + INFER_NVM_A_OFFSET + INFER_FLASH_MODEL_A_OFFSET) \
                                                        + INFER_FLASH_HEADER_SIZE)

/* Model B address in flash: 0x3C00_0000 + {0x3C00_0000 + 0x4B000  + 0x20} + 0x280 */
#define INFER_FLASH_MODEL_B_LOCATION            (MEMMAP_XSPI_XIP_BASE_ADDRESS \
                                                        + *(uint32_t*)(MEMMAP_XSPI_XIP_BASE_ADDRESS + INFER_NVM_B_OFFSET + INFER_FLASH_MODEL_B_OFFSET) \
                                                        + INFER_FLASH_HEADER_SIZE)

/***************************** Macro definitions ******************************* */
/**
 * \addtogroup TensorArenaConfig
 * \{
 * \brief Configuration macros for selecting appropriate tensor arena size based on model resolution.
 */

#if CONFIG_WQVGA_MODEL
#define TENSOR_ARENA_SIZE                       600000     /* Tensor arena size for WQVGA model */
#elif CONFIG_VGA_MODEL
#define TENSOR_ARENA_SIZE                       1500000    /* Tensor arena size for VGA model */
#endif

/** \} TensorArenaConfig */



/* *************************** Variable Definitions ***************************** */

#if CONFIG_WQVGA_MODEL
namespace model_pose_detection {
    extern const uint8_t * get_model_pointer();
    extern size_t get_model_len();
    extern tflite::MicroOpResolver& get_resolver(void);
} /* namespace model_pose_detection */
#elif CONFIG_VGA_MODEL
namespace model_pose_detection_flash {
    extern tflite::MicroOpResolver& get_resolver(void);
}
#endif

/* Tensor arena used for model inference activations */
static uint8_t tensor_arena[TENSOR_ARENA_SIZE] ACTIVATION_BUF_ATTRIBUTE;
static SemaphoreHandle_t model_sem;	/* Signals the application from the callback when inference is finished */
static int print_info_once = 1; /* Flag to print model info only once */
extern int8_t* g_infer_output; /* Pointer to inference output data */
extern tens_params_t* g_tens_params; /* Pointer to current tensor parameters */

int g_all_tens_max = CONFIG_MAX_TENSORS; /* Maximum number of tensors supported */
int g_all_tens_num = 0; /* Current number of tensors used */
tens_params_t* g_all_tens_params; /* Pointer to array of all tensor parameters */
const uint8_t* model_ptr = NULL; /* Pointer to the model data in memory */
infer_job *job = NULL; /* Pointer to inference job instance */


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

    g_all_tens_params = (tens_params_t *)malloc(sizeof(g_all_tens_params[0]) * CONFIG_MAX_TENSORS);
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
    if (!job || !params || tensor_index < 0 || tensor_index >= CONFIG_MAX_TENSORS) {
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
int8_t* infer_init(int *input_size)
{
    bool status = false;
    size_t arena_used;
    int8_t *input_data = NULL;
    if (!input_size) {
        LOG_ERROR(LOG_MOD_INFERENCE, "infer_init: input_size is NULL\n");
        return NULL;
    }

    /* Select model pointer depending on configuration */
    #if CONFIG_WQVGA_MODEL
        model_ptr = model_pose_detection::get_model_pointer();
    #elif CONFIG_VGA_MODEL
        model_ptr = (uint8_t*)INFER_FLASH_MODEL_A_LOCATION;
    #endif

    /* Delete previous job if it exists */
    if (job) {
        delete job;
        job = nullptr;
    }

    job = new infer_job();
    if (!job) {
        LOG_ERROR(LOG_MOD_INFERENCE, "infer_init: failed to allocate infer_job\n");
        return NULL;
    }

    #if CONFIG_WQVGA_MODEL
        status = job->init(model_ptr, tensor_arena, sizeof(tensor_arena), model_pose_detection::get_resolver());
    #elif CONFIG_VGA_MODEL
        status = job->init(model_ptr, tensor_arena, sizeof(tensor_arena), model_pose_detection_flash::get_resolver());
    #endif

    if (!status) {
        LOG_ERROR(LOG_MOD_INFERENCE, "Model init failed\n");
        vTaskDelay(100);
        delete job;
        job = nullptr;
        return NULL;
    }

    if (print_info_once) {
        arena_used = job->get_used_tensor_arena_size();
        LOG_INFO(LOG_MOD_INFERENCE, "Arena size provided : %d bytes\n", sizeof(tensor_arena));
        LOG_INFO(LOG_MOD_INFERENCE, "Memory used by the model : %d bytes\n", arena_used);
        print_info_once = 0;
    }

    *input_size = job->get_input_size(CONFIG_ONE_INPUT_INDEX);
    input_data = job->get_input_buffer(CONFIG_ONE_INPUT_INDEX);

    if (!input_data) {
        LOG_ERROR(LOG_MOD_INFERENCE, "infer_init: input buffer is NULL\n");
        delete job;
        job = nullptr;
        return NULL;
    }

    LOG_DEBUG(LOG_MOD_GENERIC, "Address for input_data: %p\n", (void *)input_data);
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
infer_status_t infer_run(int8_t *model_input, void *argument)
{
    g_all_tens_num = 0;
    if (!job || !model_input) {
        LOG_ERROR(LOG_MOD_INFERENCE, "infer_run: job or input is NULL\n");
        return INFER_FAILURE;
    }

    int model_rc = job->invoke();
    if (model_rc != kTfLiteOk) {
        LOG_INFO(LOG_MOD_GENERIC, "Failed to run inference\n");
        vTaskDelay(100);
        delete job;
        job = nullptr;
        return INFER_FAILURE;
    }

    while (g_all_tens_num < job->get_num_of_outputs()) {
        if (infer_setup_tens_params(job, g_all_tens_num, &g_all_tens_params[g_all_tens_num]) != INFER_SUCCESS) {
            LOG_ERROR(LOG_MOD_INFERENCE, "Failed to extract tensor parameters\n");
            delete job;
            job = nullptr;
            return INFER_FAILURE;
        }
        g_all_tens_num++;
    }

    delete job;
    job = nullptr;
    return INFER_SUCCESS;
}