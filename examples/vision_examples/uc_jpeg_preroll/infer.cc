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


#if CONFIG_MODULE_ARM_NPU_ENABLED

//****************************** Include files *********************************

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
#include "usb_cdc.h"
// #include "uc_jpeg_preroll.h"

//**************************** Flash related definitions ************************

	// 32byte BootCommand + 96byte Header + 512byte Signature
#define INFER_FLASH_HEADER_SIZE                 (0x280)

    // Model offsets relative to XSPI base address
#define INFER_FLASH_MODEL_A_OFFSET              (0x1C)
#define INFER_NVM_A_OFFSET_IN_FLASH             (0x94)

#define INFER_FLASH_MODEL_B_OFFSET              (0x20)
#define INFER_NVM_B_OFFSET_IN_FLASH             (0x98)

    //NVM A address in flash: {0x3C00_0000 + 0x94}
#define INFER_NVM_A_OFFSET                      *(uint32_t*)(MEMMAP_XSPI_XIP_BASE_ADDRESS  + INFER_NVM_A_OFFSET_IN_FLASH)
    //NVM B address in flash: {0x3C00_0000 + 0x98}
#define INFER_NVM_B_OFFSET                      *(uint32_t*)(MEMMAP_XSPI_XIP_BASE_ADDRESS  + INFER_NVM_B_OFFSET_IN_FLASH)

    // Model A address in flash: 0x3C00_0000 + {0x3C00_0000 + 0x4A000  + 0x1C} + 0x280
#define INFER_FLASH_MODEL_A_LOCATION            (MEMMAP_XSPI_XIP_BASE_ADDRESS \
                                                        + *(uint32_t*)(MEMMAP_XSPI_XIP_BASE_ADDRESS + INFER_NVM_A_OFFSET + INFER_FLASH_MODEL_A_OFFSET) \
                                                        + INFER_FLASH_HEADER_SIZE)

    // Model B address in flash: 0x3C00_0000 + {0x3C00_0000 + 0x4B000  + 0x20} + 0x280
#define INFER_FLASH_MODEL_B_LOCATION            (MEMMAP_XSPI_XIP_BASE_ADDRESS \
                                                        + *(uint32_t*)(MEMMAP_XSPI_XIP_BASE_ADDRESS + INFER_NVM_B_OFFSET + INFER_FLASH_MODEL_B_OFFSET) \
                                                        + INFER_FLASH_HEADER_SIZE)

//**************************** Macro definitions *******************************

#define ONE_INPUT_INDEX		0


//*************************** Variable Definitions *****************************

namespace model_ucv {
	extern tflite::MicroOpResolver& get_resolver(void);
} /* namespace model_ucv */


/*
 * To allocate memory for the tensor arena, it's recommended to start with a large
 * number and then use the get_used_tensor_arena_size API to check the used bytes.
 * The optimal size of the tensor arena depends on the model's requirements and the
 * hardware platform. It's important to test and tune the size for your specific use
 * case to ensure the model runs efficiently and reliably.
 *
 * In this case, keep the tensor arena size to IMAGE_FRAME_SIZE_HD. To save the FHD
 * and to share the demosaic data for inference.
 */

// Tensor arena buffer is shared to save FHD capture and to store demosaic data for inference
uint8_t tensor_arena[IMAGE_FRAME_SIZE_HD] ACTIVATION_BUF_ATTRIBUTE;

static SemaphoreHandle_t model_sem;	// Signals the application from the callback when inference is finished
static int print_info_once = 1;
extern int8_t* g_infer_output;
extern st_tens_params* g_tens_params;


//**************************** Function definitions ****************************

/**
 * @brief	The inference callback that is triggered when inference results are ready
 *
 * @return	None
 */
void model_callback(infer_job* obj, uint32_t arg, TfLiteStatus status)
{
	xSemaphoreGive(model_sem);
}


/**
 * @brief	Create all necessary tasks & structures for running inference
 *
 * @return	None
 */
void infer_setup(void)
{
	// Setup need to called before using any infer api's.
	// It will create all the necessary queues and tasks needed for the API to run
	infer_job::setup();

	// Create semaphore for signaling the application from inference callback
	model_sem = xSemaphoreCreateBinary();
	if(model_sem == nullptr) {
		LOG_ERROR(LOG_MOD_INFERENCE, "Semaphore creation failed\n");
	}
}


/**
 * @brief	Run inference once
 *
 * @param	model_input	pointer to model's input data
 * @param	argument	pointer to model's callback function argument
 * @return	None
 */
void infer_run(int8_t *model_input, void *argument)
{
	const uint8_t* model_ptr = (uint8_t*)INFER_FLASH_MODEL_A_LOCATION;

	// Declare a inference job object
	infer_job job;
	// The rgb image is placed at the start of the tensor arena, so moved the pointer after rgb.
	uint8_t *addr = tensor_arena + (MODEL_INPUT_WIDTH * MODEL_INPUT_HEIGHT * 3);
	uint32_t addrSize = IMAGE_FRAME_SIZE_HD - (MODEL_INPUT_WIDTH * MODEL_INPUT_HEIGHT * 3);

	memset(addr, 0, addrSize);
	// Initialize the model with the tflite location, tensor arena area and resolver
	if (print_info_once)
		LOG_INFO(LOG_MOD_INFERENCE, "Loading model from memory\n");

	if (!job.init(model_ptr, addr, addrSize, model_ucv::get_resolver())) {
		LOG_ERROR(LOG_MOD_INFERENCE, "Model init failed\n");
		return;
	}

	if (print_info_once) {
		// Get the actual number of bytes being used in the provided tensor arena
		// With this info the size of the tensor arena can be reduced
		size_t arena_used = job.get_used_tensor_arena_size();
		LOG_INFO(LOG_MOD_INFERENCE, "Arena size provided : %d bytes\n", sizeof(tensor_arena));
		LOG_INFO(LOG_MOD_INFERENCE, "Memory used by the model : %d bytes\n", arena_used);
		print_info_once = 0;
	}

#if UC_PROFILING_INFO
	LOG_DEBUG(LOG_MOD_INFERENCE, "Inference started\n");
#else
	LOG_INFO(LOG_MOD_INFERENCE, "Inference started\n");
#endif
#if !defined(__ARMCC_VERSION)
	vTaskDelay(50);
#endif

	job.set_input_data(ONE_INPUT_INDEX, model_input);

	// Invoke asynchronously with callback and argument as params
	// Once the inference is done the callback will get called from the infer task context
	// User could do minimal things to notify the app task for eg using RTOS IPC mechanism
	// The argument will be passed as a param while the callback is called,
	// which the callback can use as needed, for eg to differentiate between models which use same callback
	job.invoke();

	g_infer_output = job.get_output_buffer(0);
	g_tens_params->dim_len = job.get_output_dim_size(0);
	g_tens_params->scale = job.get_output_scale(0);
	g_tens_params->offset = job.get_output_zero_point(0);
	job.get_output_dims(0, g_tens_params->dim);
}

#endif // CONFIG_MODULE_ARM_NPU_ENABLED