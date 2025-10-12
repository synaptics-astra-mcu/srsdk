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

#pragma clang diagnostic ignored "-Wwritable-strings"

#include "infer_job.hpp"
#if CONFIG_MODULE_PROFILER_ENABLED
#include "Profiler.hpp"
#endif
#if CONFIG_MODULE_ETHOS_U_ENABLED
	#include "ethosu_drv_init.h"
#elif CONFIG_MODULE_SYNAI_UNPU_ENABLED
	#include "synai_npu_drv.h"
#endif
#if CONFIG_MODULE_LOGGER_ENABLED
#include "logger.h"
#endif //CONFIG_MODULE_LOGGER_ENABLED
#include <math.h>
#if !defined(__ARMCC_VERSION)
#if CONFIG_MODULE_PROFILER_ENABLED
#include <timer_mps3.h>
#endif
#endif

#ifndef INFER_TASK_PRIORITY
#define INFER_TASK_PRIORITY		2
#endif

QueueHandle_t infer_job::m_infer_queue = nullptr;
bool infer_job::m_setup_done = false;
TaskHandle_t infer_job::m_task_handle = nullptr;

infer_job::infer_job()
	:m_arg(0), m_status(kTfLiteOk), m_own_allocator(false)
{

}

infer_job::infer_job(const uint8_t *modelAddress, uint8_t *tensorArenaAddress,
		uint32_t tensorArenaSize, tflite::MicroOpResolver &resolver)
{
	this->init(modelAddress, tensorArenaAddress, tensorArenaSize, resolver);
}

infer_job::infer_job(const uint8_t *modelAddress, infer_alloc *allocator,
		tflite::MicroOpResolver &resolver)
{
	this->init(modelAddress, allocator, resolver);
}

infer_job::~infer_job()
{
	if (this->m_infer_in_progress)
	{
		vSemaphoreDelete(this->m_infer_in_progress);
	}

	if(this->m_own_allocator)
	{
		if(this->m_alloc_info)
		{
			delete this->m_alloc_info;
		}
	}

	if(this->m_interpreter)
	{
		delete this->m_interpreter;
	}
}

infer_alloc::infer_alloc()
{
	this->tensor_lock = xSemaphoreCreateBinary();
	if (!this->tensor_lock)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Semaphore tensor_lock creation failed\n");
		return;
	}
	xSemaphoreGive(this->tensor_lock);
}

infer_alloc::~infer_alloc()
{
	if (!this->tensor_lock)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Semaphore tensor_lock not created\n");
		return;
	}
	vSemaphoreDelete(this->tensor_lock);
}

bool infer_job::init(const uint8_t* modelAdd,
							uint8_t* tensorArenaAddress,
                            uint32_t arenaSize,
							tflite::MicroOpResolver& resolver
                            )
{
	TfLiteStatus status;

	// Make sure that the input pointers are not null
	if((modelAdd == NULL) || (tensorArenaAddress == NULL) || (arenaSize == 0))
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid parameters\n");
		return false;
	}

	this->m_infer_in_progress = xSemaphoreCreateBinary();
	if (!this->m_infer_in_progress)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Semaphore infer_in_progress creation failed\n");
		return false;
	}

	// Allocate memory for the allocation information
	tflite::MicroAllocator*     allocator{nullptr};

	this->m_alloc_info = new infer_alloc;
	this->m_own_allocator = true;

	// Make sure the memory was successfully allocated
	if(this->m_alloc_info == NULL)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Allocation Failure\n");
		return false;
	}

	// Set the model address, tensor arena address, and tensor arena size in the allocation information
    this->m_model_address = modelAdd;
    this->m_alloc_info->tensor_arena = tensorArenaAddress;
    this->m_alloc_info->tensor_arena_size = arenaSize;

    // Get the model from the model address and make sure it exists and is the correct version
    this->m_model = ::tflite::GetModel(this->m_model_address);
    if(this->m_model->version() != TFLITE_SCHEMA_VERSION)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Model's schema version %u is not equal to supported version %d.",
                this->m_model->version(),
                TFLITE_SCHEMA_VERSION);
		return false;
	}

    // Create an allocator instance if it doesn't exist, and make sure it was successfully created
	allocator = (tflite::MicroAllocator*)tflite::MicroAllocator::Create(tensorArenaAddress, arenaSize);
	if (!allocator)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Failed to create allocator\n");
		return false;
	}

	// Set the allocator in the allocation information
	this->m_alloc_info->allocator = allocator;

	// Create a micro interpreter instance with the model, resolver, allocator
    this->m_interpreter = new tflite::MicroInterpreter(this->m_model, resolver, allocator);
    // Make sure the interpreter was successfully created
    if (!this->m_interpreter)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Failed to allocate interpreter\n");
		return false;
	}

    // Allocate tensors for the interpreter and make sure it was successful
    status = this->m_interpreter->AllocateTensors();
    if (status != kTfLiteOk)
    {
		LOG_ERROR(LOG_MOD_INFERENCE, "Tensor allocation failed\n");
		delete this->m_interpreter;
		return false;
	}

	// Set the init_done flag to true to indicate initialization is complete
    this->m_init_done = true;

    // Return true to indicate success
    return true;
}

size_t infer_job::get_used_tensor_arena_size(void)
{
	if (!this->m_init_done)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Init not done\n");
		return -1;
	}

	return this->m_interpreter->arena_used_bytes();
}

bool infer_job::init(const uint8_t* modelAdd,
					   infer_alloc* allocator,
					   tflite::MicroOpResolver& resolver
					   )
{
	TfLiteStatus status;

	// Sanitize inputs
	if ((modelAdd == NULL) || (allocator == NULL))
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid parameters\n");
		return false;
	}

	this->m_infer_in_progress = xSemaphoreCreateBinary();
	if (!this->m_infer_in_progress)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Semaphore infer_in_progress creation failed\n");
		return false;
	}

	// Assign the model address and allocator to the class members
	this->m_model_address = modelAdd;
	this->m_alloc_info = allocator;
	this->m_own_allocator = false;

	// Get the model from the model address and check its validity
	this->m_model = ::tflite::GetModel(this->m_model_address);
		// Check Model schema version is matching with the expected one
    if(this->m_model->version() != TFLITE_SCHEMA_VERSION)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Model's schema version %u is not equal to supported version %d.",
                this->m_model->version(),
                TFLITE_SCHEMA_VERSION);
		return false;
	}

	// Create a micro interpreter instance using the model, resolver, allocator
	this->m_interpreter = new tflite::MicroInterpreter(this->m_model, resolver, this->m_alloc_info->allocator);
	// Check if interpreter creation was successful
	if (!this->m_interpreter)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Failed to allocate interpreter\n");
		return false;
	}

	// Allocate tensors for the interpreter and ignore the status as it is not checked in this function
	status = this->m_interpreter->AllocateTensors();
	if (status != kTfLiteOk)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Tensor allocation failed\n");
		delete this->m_interpreter;
		return false;
	}

	// Set the init_done flag to true to indicate initialization is complete
	this->m_init_done = true;

	// Return true to indicate success
	return true;
}

tflite::MicroInterpreter* infer_job::get_interpreter()
{
	if (!this->m_interpreter)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid interpreter\n");
		return NULL;
	}

	return this->m_interpreter;
}

size_t infer_job::get_num_of_inputs()
{
	if (!this->m_interpreter)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid interpreter\n");
		return 0;
	}

    return this->m_interpreter->inputs_size();
}

size_t infer_job::get_num_of_outputs()
{
	if (!this->m_interpreter)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid interpreter\n");
		return 0;
	}

    return this->m_interpreter->outputs_size();
}

int8_t* infer_job::get_input_buffer(size_t idx)
{
	// If idx is invalid, then return null
	if (idx >= this->get_num_of_inputs())
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid index\n");
		return nullptr;
	}

	if (!this->m_interpreter)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid interpreter\n");
		return nullptr;
	}

    TfLiteTensor* input = this->m_interpreter->input(idx);

    return tflite::GetTensorData<int8_t>(input);
}

int8_t* infer_job::get_output_buffer(size_t idx)
{
	// If idx is invalid, then return null
	if (idx >= this->get_num_of_outputs())
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid index\n");
		return nullptr;
	}

	if (!this->m_interpreter)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid interpreter\n");
		return nullptr;
	}

    TfLiteTensor* output = this->m_interpreter->output(idx);

    return tflite::GetTensorData<int8_t>(output);
}

TfLiteTensor* infer_job::get_output_tensor(size_t idx)
{
	// If idx is invalid, then return null
	if (idx >= this->get_num_of_outputs())
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid index\n");
		return nullptr;
	}

	if (!this->m_interpreter)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid interpreter\n");
		return nullptr;
	}

    TfLiteTensor* output = this->m_interpreter->output(idx);

    return output;
}


int32_t infer_job::get_output_dim_size(size_t idx)
{
	// If idx is invalid, then return null
	if (idx >= this->get_num_of_outputs())
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid index\n");
		return 0;
	}

	if (!this->m_interpreter)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid interpreter\n");
		return 0;
	}

    TfLiteTensor* output = this->m_interpreter->output(idx);

    return output->dims->size;
}

float infer_job::get_output_scale(size_t idx)
{
	// If idx is invalid, then return null
	if (idx >= this->get_num_of_outputs())
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid index\n");
		return 0;
	}

	if (!this->m_interpreter)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid interpreter\n");
		return 0;
	}

    TfLiteTensor* output = this->m_interpreter->output(idx);

    return output->params.scale;
}

int32_t infer_job::get_output_zero_point(size_t idx)
{
	// If idx is invalid, then return null
	if (idx >= this->get_num_of_outputs())
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid index\n");
		return 0;
	}

	if (!this->m_interpreter)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid interpreter\n");
		return 0;
	}

    TfLiteTensor* output = this->m_interpreter->output(idx);

    return output->params.zero_point;
}

#define TENSOR_MAX_DIMENSION 4
int32_t infer_job::get_output_dims(size_t idx, int32_t* dims)
{
	int i;
	// If idx is invalid, then return null
	if (idx >= this->get_num_of_outputs())
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid index\n");
		return 0;
	}

	if (!this->m_interpreter)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid interpreter\n");
		return 0;
	}

    TfLiteTensor* output = this->m_interpreter->output(idx);
	if(output->dims->size > TENSOR_MAX_DIMENSION)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Output Dimension exceed max dim\n\r");
		return 0;
	}
	for(i = 0; i< output->dims->size; i++)
	{
		dims[i] = output->dims->data[i];
	}
	return 1;
}

size_t infer_job::get_input_size(size_t idx)
{
	// If idx is invalid, then return 0
	if (idx >= this->get_num_of_inputs())
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid index\n");
		return 0;
	}

	if (!this->m_interpreter)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid interpreter\n");
		return 0;
	}

    TfLiteTensor* input = this->m_interpreter->input(idx);

    return input->bytes;
}

size_t infer_job::get_output_size(size_t idx)
{
	// If idx is invalid, then return 0
	if (idx >= this->get_num_of_outputs())
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid index\n");
		return 0;
	}

	if (!this->m_interpreter)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid interpreter\n");
		return 0;
	}

    TfLiteTensor* output = this->m_interpreter->output(idx);

    return output->bytes;
}

void infer_job::set_input_data(size_t idx, int8_t* data)
{
	// If idx is invalid, or data pointer is invalid return without taking any action
	if ((idx >= this->get_num_of_inputs()) || (data == NULL))
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid index\n");
		return;
	}

	if (!this->m_interpreter)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid interpreter\n");
	}

    TfLiteTensor* input = this->m_interpreter->input(idx);

    int8_t* dst = tflite::GetTensorData<int8_t>(input);
    uint32_t len = input->bytes;

    memcpy(dst, data, len);
}

void infer_job::get_output_data(size_t idx, int8_t *dst)
{
	// If idx is invalid, or data pointer is invalid return without taking any action
	if ((idx >= this->get_num_of_outputs()) || (dst == NULL))
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid params\n");
		return;
	}

	if (!this->m_interpreter)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid interpreter\n");
	}

    TfLiteTensor* output = this->m_interpreter->output(idx);

    memcpy(dst, tflite::GetTensorData<int8_t>(output), output->bytes);
}

BaseType_t infer_job::wait_for_infer_done(TickType_t delay)
{
	if (!this->m_infer_in_progress)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Semaphore infer_in_progress not created\n");
		return pdFALSE;
	}

	return xSemaphoreTake(this->m_infer_in_progress,delay);
}

TfLiteStatus infer_job::invoke()
{
	return this->invoke_sync();
}

void infer_job::infer_completed()
{
	// Make sure there is an inference in progress and the semaphore is initialized
	if (this->m_infer_state != infer_state_en::IN_PROGRESS)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Infer not in progress\n");
	}
	if (!this->m_infer_in_progress)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Semaphore infer_in_progress not created\n");
	}

	// Set inference state to finished and give the semaphore
	this->m_infer_state = infer_state_en::FINISHED;

	// Call user registered call back if any
	this->trigger_callback();
}

void infer_job::infer_sync_callback(infer_job* obj, uint32_t arg, TfLiteStatus status)
{
	// Signal indicating that the inference is finished
	xSemaphoreGive(obj->m_infer_in_progress);
}

TfLiteStatus infer_job::invoke_sync()
{
	BaseType_t status;

	// Clear the previous inference status
	this->clear_infer_status();

	status = this->invoke_async(infer_job::infer_sync_callback,0);

	if(status != pdTRUE)
	{
		return kTfLiteError;
	}

	// Wait for the inference to be done with no timeout
    this->wait_for_infer_done(portMAX_DELAY);

    // Return the tensorflow inference status
    return this->m_status;
}

BaseType_t infer_job::invoke_async(Callback callback, int32_t arg)
{
	BaseType_t status;

	// Check if the initialization is done and the inference queue is not null
	if (!this->m_init_done)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Init not done\n");
		return pdFALSE;
	}
	if (!infer_job::m_infer_queue)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Infer queue not created\n");
		return pdFALSE;
	}
	if (!callback)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid callback\n");
		return pdFALSE;
	}

	// Set the callback function and argument to the given parameters or default values
	this->m_callback = callback;
	this->m_arg = arg;

	// Create a pointer to this object and send it to the inference queue
	infer_job *obj = this;

	// Set the inference state to IN_PROGRESS
	this->m_infer_state = infer_state_en::IN_PROGRESS;

	// Try to post it to the queue and if not a success then return error
	status = xQueueSend(infer_job::m_infer_queue, &obj, 0);

	if(status != pdTRUE)
	{
		this->m_infer_state = infer_state_en::IDLE;
		this->m_callback = nullptr;
		this->m_arg = 0;
	}

	return status;
}

uint8_t infer_job::find_max_diff(size_t idx, int8_t* expected)
{
	// Check if the interpreter is not null and the index is within the range
	if (!this->m_interpreter)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid interpreter\n");
		return 0;
	}
	if ((idx >= this->get_num_of_outputs()) || (!expected))
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid params\n");
		return 0;
	}
	// Check if the expected values are not null and the inference state is FINISHED
	if (this->m_infer_state != infer_state_en::FINISHED)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Infer not finished\n");
		return 0;
	}

	// Get the output tensor for the given index and its data and size
    TfLiteTensor* out = this->m_interpreter->output(idx);
    int8_t* output = tflite::GetTensorData<int8_t>(out);
    uint32_t size = out->bytes;

    // Initialize a variable to store the maximum difference
    uint8_t max_diff = 0;

    // Loop through all the elements in the output and expected arrays
    for (uint32_t i = 0; i < size; i++)
    {
        // Calculate the absolute difference between each pair of values
        int diff = abs(output[i] - expected[i]);

        // Print the index, output value and expected value for debugging purposes
        // LOG_INFO(LOG_MOD_INFERENCE, "%d : %d, %d\n",i,output[i], expected[i]);

        // Update the maximum difference if needed
        if (diff > max_diff)
            max_diff = diff;
    }

    // Return the maximum difference as a uint8_t value
    return max_diff;
}

void infer_job::print_error_metrics(size_t idx, int8_t* expected)
{
	// Check if the interpreter is not null and the index is within the range
	if (!this->m_interpreter)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid interpreter\n");
		return;
	}
	if ((idx >= this->get_num_of_outputs()) || (!expected))
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid params\n");
		return;
	}
	// Check if the expected values are not null and the inference state is FINISHED
	if (this->m_infer_state != infer_state_en::FINISHED)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Infer not finished\n");
		return;
	}

	// Get the output tensor for the given index and its data and size
    TfLiteTensor* out = this->m_interpreter->output(idx);
    int8_t* output = tflite::GetTensorData<int8_t>(out);
    uint32_t size = out->bytes;

    // Initialize a variable to store the maximum difference
    uint8_t max_diff = 0;
    double mae = 0;
    double mse = 0;
    double rmse = 0;
    double psnr = 0;

    // Loop through all the elements in the output and expected arrays
    for (uint32_t i = 0; i < size; i++)
    {
        // Calculate the difference between each pair of values
        int abs_diff = abs(output[i] - expected[i]);

        mae += abs_diff;
        mse += pow(abs_diff,2);

        // Update the maximum difference if needed
        if (abs_diff > max_diff)
        {
            max_diff = abs_diff;
        }
    }

    mae /= size;
    mse /= size;
    rmse = sqrt(mse);

    if(mse == 0)
    {
    	psnr = INFINITY;
    }
    else
    {
    	double max_val = 127.0;
    	psnr = 20 * log10(max_val / rmse);
    }

    // Print the metrics
    LOG_INFO(LOG_MOD_INFERENCE, "Result for output #%d\n",idx);
    LOG_INFO(LOG_MOD_INFERENCE, "Max Diff : %d\n",max_diff);
    LOG_INFO(LOG_MOD_INFERENCE, "MAE      : %f\n",mae);
    LOG_INFO(LOG_MOD_INFERENCE, "MSE      : %f\n",mse);
    LOG_INFO(LOG_MOD_INFERENCE, "RMSE     : %f\n",rmse);
    LOG_INFO(LOG_MOD_INFERENCE, "PSNR     : %f\n",psnr);
}

infer_alloc* infer_job::get_allocator_info()
{
	if (!this->m_init_done)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Init not done\n");
	}

	return this->m_alloc_info;
}

BaseType_t infer_job::lock_tensor_arena(TickType_t delay)
{
	if (!this->m_init_done)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Init not done\n");
		return pdFALSE;
	}
	if (!this->m_alloc_info->tensor_lock)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Lock not created\n");
		return pdFALSE;
	}

	return xSemaphoreTake(this->m_alloc_info->tensor_lock, delay);
}

void infer_job::release_tensor_arena(void)
{
	if (!this->m_init_done)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Init not done\n");
		return;
	}
	if (!this->m_alloc_info->tensor_lock)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Lock not created\n");
		return;
	}

	xSemaphoreGive(this->m_alloc_info->tensor_lock);
}

void infer_job::tf_invoke()
{
	bool status = true;
	this->m_status = kTfLiteError;

	if (!this->m_init_done)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Init not done\n");
		status = false;
	}
	if (!this->m_interpreter)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Invalid interpreter\n");
		status = false;
	}

	if (status == true)
	{
		// Invoke the tensorflow inference
		this->m_status = this->m_interpreter->Invoke();
	}

	// Give semaphore and trigger the callback if registered
	this->infer_completed();
}

void infer_job::clear_infer_status()
{
	if (!this->m_infer_in_progress)
	{
		LOG_ERROR(LOG_MOD_INFERENCE, "Semaphore infer_in_progress not created\n");
		return;
	}

	// Clear the previous inference status
	xSemaphoreTake(this->m_infer_in_progress,0);
}

void infer_job::trigger_callback()
{
	// Check if callback is registered or not
	if(this->m_callback != nullptr)
	{
		// Call callback with the job, the user argument as well as the status of the inference
		this->m_callback(this, this->m_arg, this->m_status);
	}
}

void infer_job::task(void *argument)
{
	// Wait for the queue to get created
	while (!infer_job::m_infer_queue)
	{
		LOG_INFO(LOG_MOD_INFERENCE, "Infer queue not created\n");
		vTaskDelay(1000);
	}

	while(1)
	{
		infer_job *job;
		// Wait for a job
		if(xQueueReceive(infer_job::m_infer_queue, &job, portMAX_DELAY))
		{
			// Invoke the job
			job->tf_invoke();
		}
	}
}

bool infer_job::setup(void)
{
	int status = 0;

	if (infer_job::m_setup_done == false)
	{
#if CONFIG_MODULE_ETHOS_U_ENABLED
		// Initialize ethos driver with its IRQ and the base address details
		status = ethosu_drv_init();
#elif CONFIG_MODULE_SYNAI_UNPU_ENABLED
		// Initialize synai npu driver
		status = synai_npu_init();
#endif

		if (status != 0)
		{
			LOG_ERROR(LOG_MOD_INFERENCE, "Error initializing NPU!!!!!!!!!!!!!!!!!!!!!!!!\n");
			return false;
		}

#if CONFIG_MODULE_ETHOS_U_ENABLED && CONFIG_MODULE_PROFILER_ENABLED
		// Reset counters for profiling
		platform_reset_counters();
#endif

		// Create a inference queue through which jobs will be queued.
		// INFER_MAX_QUEUE_SIZE should be set more than the max number of jobs that could be queued at the same time
		infer_job::m_infer_queue = xQueueCreate(INFER_MAX_QUEUE_SIZE, sizeof(infer_job *));
		if(infer_job::m_infer_queue == NULL)
		{
			return false;
		}

		// Create the infer_task which will wait for the jobs through infer_queue and invoke tensorflow inference
		BaseType_t task_status = xTaskCreate (infer_job::task, "infer_task", INFER_TASK_STACK_SIZE, NULL, INFER_TASK_PRIORITY, &(infer_job::m_task_handle));
		if(task_status != pdPASS)
		{
			LOG_ERROR(LOG_MOD_INFERENCE, "Error creating infer_task!!!!!!!!!!!!!!!!!!!!!!!!\n");
			return false;
		}

		infer_job::m_setup_done = true;
	}

	return true;
}

void infer_job::cleanup(void)
{
	if(infer_job::m_setup_done == true)
	{
		vQueueDelete(m_infer_queue);
		vTaskSuspend(infer_job::m_task_handle);
		vTaskDelete(infer_job::m_task_handle);
		infer_job::m_setup_done = false;
	}
}
