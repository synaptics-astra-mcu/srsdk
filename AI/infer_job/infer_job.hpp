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

 /* @file infer_job.hpp
 *
 * @brief Header file for infer API wrapper for running inference
 * @details This module contains functions for loading a TFLite model and running inference
 * on input data using the TensorFlow Lite interpreter. It wraps the TFLite API
 * to simplify the process of loading a model and running inference.
 *
 * To use the api there are two stages
 *
 * PC Part
 * 	Run the vela_code_gen script to generate the required file
 * 		eg : python vela_code_gen.py -t model.tflite -o ..\..\source\applications\inference_basic_sample_app\
 * 	Follow README.md inside tools/Inference folder to get more details
 *
 * Once the required files are generated and added to the project then follow below
 *
 * FW Part
 * 1. Initialize the model, one time step
 * 		Declare a tensor arena area as below
 *
 * 			static uint8_t tensor_arena_1[15604] ACTIVATION_BUF_ATTRIBUTE;
 *
 * 		To allocate memory for the tensor arena, it's recommended to start with a large
 * 		number and then use the get_used_tensor_arena_size API to check the used bytes.
 * 		The optimal size of the tensor arena depends on the model's requirements and the
 * 		hardware platform. It's important to test and tune the size for your specific use
 * 		case to ensure the model runs efficiently and reliably.
 *
 * 		A good practice is to keep the tensor arena size ~1KB higher than
 * 		the actual used bytes. For example, if in this case the used arena size is ~14580, then keeping
 * 		the size at 15604 is optimal. It's also important to check that the arena used bytes
 * 		are not reduced after reducing the tensor arena, If it is reduced then
 * 		keep it a bit more higher value.
 *
 * 		Setup the infer
 * 			infer_job::setup()
 *
 *		Get the model pointer
 * 			const uint8_t* model_ptr = model::get_model_pointer();
 *
 * 			infer_job job;
 * 			job.init(model_ptr, tensor_arena_1, sizeof(tensor_arena_1), model::get_resolver());
 *
 * 			or
 *
 * 			infer_job job(model_ptr, tensor_arena_1, sizeof(tensor_arena_1), model::get_resolver())
 *
 * 		If the model has to share tensor arena with a different model then pass the first models allocator
 * 		to the init api instead of the tensor arena
 *
 * 			job2.init(model_ptr2, job.get_allocator_info(), model2::get_resolver());
 *
 * 		Refer inference_multi_model_sample_app.cc for more details
 *
 * 2. Feeding inputs for all inputs, the second parameter has to be the pointer of the input
 * 	  Here in below example the model is fed with a input from an array from generated input files
 * 		for(unsigned int i=0; i<job.get_num_of_inputs();i++)
 * 		{
 * 			job.set_input_data(i,model::get_user_input_buffer(i));
 * 		}
 *
 * 		or
 *
 * 		for(unsigned int i=0; i<job.get_num_of_inputs();i++)
 * 		{
 * 			int8_t* input = job.get_input_buffer(i);
 * 			// Fill the input buffer with data for eg feed the input buffer for camera capture
 * 		}
 *
 * 3. Invoke the inference
 * 	  A user can invoke inference in to ways
 * 	  	Sync
 * 	  		A blocking call in which the user app will get blocked until the inference is done
 *
 * 	  			job.invoke();
 *
 * 	  			or
 *
 * 	  			job.invoke_sync();
 *
 * 	  	Async
 * 	  		A non blocking method in which the user app can continue further after queuing the inference
 * 	  		The user should pass a callback function which will eventually get called
 * 	  		when inference is done with the input data. From the callback user can probably use any of the
 * 	  		FreeRTOS IPC call to notify the user app that the inference is done.
 * 	  		In below example a semaphore is used
 *
 * 	  			job.invoke_async(model_callback_with_sem,0);
 * 	  			//do_something();
 * 	  			xSemaphoreTake(user_model_sem,portMAX_DELAY);
 *
 * 	  		User should implement model_callback_with_sem, an example of the same is given below
 *
 * 	  			void model_callback_with_sem(infer_job* obj, uint32_t arg, TfLiteStatus status)
 * 	  			{
 * 	  				// Signal the application task indicating that the inference is finished
 * 	  				xSemaphoreGive(user_model_sem);
 * 	  			}
 *
 * 4. Handling output
 *		for(unsigned int i=0; i<job.get_num_of_outputs();i++)
 *		{
 *			int8_t* output = job.get_output_buffer(i);
 *			// Post process each output
 *		}
 */

#ifndef _INFER_JOB_HPP_
#define _INFER_JOB_HPP_

#include <stdbool.h>

#if defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-parameter"
#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/all_ops_resolver.h"
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/all_ops_resolver.h"
#pragma GCC diagnostic pop
#else
#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/all_ops_resolver.h"
#endif

#include "tensorflow/lite/c/common.h"
#include "tensorflow/lite/micro/kernels/micro_ops.h"
#if CONFIG_MODULE_ETHOS_U_ENABLED
	#include "tensorflow/lite/micro/tflite_bridge/op_resolver_bridge.h"
#endif
#include "tensorflow/lite/schema/schema_generated.h"
#include "tensorflow/lite/schema/schema_utils.h"

#include "FreeRTOS.h"
#include "semphr.h"

// The size of the infer m_infer_queue determines the max number of infer jobs
// that can be queued at a time. If the app has a requirement to add multiple
// infer jobs in the queue, then the size of the queue should be the maximum
// of all the worst case scenarios
#define INFER_MAX_QUEUE_SIZE	(5)

// FreeRTOS stack size for the infer task
#define INFER_TASK_STACK_SIZE	(512)


 /**
  * @brief Memory allocator for the inference job.
  *
  * This class stores the details regarding the allocator which the model uses.
  * It also holds the semaphore to lock the tensor arena
  * It helps in locking the tensor arena in case of a multi model inference which uses
  * a shared tensor arena between them.
  *
  * This is an internal class used by the infer_job class.
  * For all the infer jobs which shares the tensor arena between them, the infer_alloc will be same
  * between them and hence whenever a lock or unlock is done, it will protect from
  * tensor arena corruption, and makes sure that only one model access the tensor arena the same time
  *
  * Lock can only protect the tensor arena if the user calls to lock and unlock.
  * If the user accesses the tensor arena directly without acquiring the lock by using api's,
  * then the resource will not be protected
  *
  * Usage of lock is optional and is not at all mandatory in below cases
  * 	1. Application has only one model
  * 	2. Application has multiple models but all of them has individual tensor arena's
  * 	3. Application has multiple models and some of them might be sharing tensor arena, but
  * 	   application itself takes care of its own that no two model which shares same tensor arena
  * 	   access their tensor arena at the same time
  */
 class infer_alloc {
 public:
 	/**
 	 * @brief Pointer to the tensor arena memory.
 	 */
 	uint8_t *tensor_arena { nullptr };

 	/**
 	 * @brief Size of the tensor arena.
 	 */
 	uint32_t tensor_arena_size { 0 };

 	/**
 	 * @brief Allocator for the inference job.
 	 */
 	tflite::MicroAllocator *allocator { nullptr };

 	/**
 	 * @brief Semaphore for locking the tensor area memory during inference.
 	 */
 	SemaphoreHandle_t tensor_lock;

 	/**
 	 * @brief Constructor for infer_alloc.
 	 */
 	infer_alloc();

 	/**
 	 * @brief Destructor for infer_alloc.
 	 */
 	~infer_alloc();
 };

/**
 * @brief Class for running inference on a TensorFlow Lite model.
 */
class infer_job {
public:
	/**
	 * @brief Constructor for infer.
	 */
	infer_job();

	/**
	 * @brief Constructor for infer and initializes the inference job with the provided model and tensor arena.
	 *
	 * @param modelAddress Pointer to the memory location of the model.
	 * @param tensorArenaAddress Pointer to the memory location of the tensor arena.
	 * @param tensorArenaSize Size of the tensor arena.
	 * @param resolver MicroOpResolver for resolving operators.
	 *
	 * @return True if initialization succeeds, false otherwise.
	 */
	infer_job(const uint8_t *modelAddress, uint8_t *tensorArenaAddress,
			uint32_t tensorArenaSize, tflite::MicroOpResolver &resolver);

	/**
	 * @brief Constructor for infer and initializes the inference job with the provided model and inference allocator.
	 *
	 * @param modelAddress Pointer to the memory location of the model.
	 * @param allocator Pointer to the infer_alloc instance.
	 * @param resolver MicroOpResolver for resolving operators.
	 *
	 * @return True if initialization succeeds, false otherwise.
	 */
	infer_job(const uint8_t *modelAddress, infer_alloc *allocator,
			tflite::MicroOpResolver &resolver);

	/**
	 * @brief Destructor for infer.
	 */
	~infer_job();

	/**
	 * @brief Initialize the inference job.
	 *
	 * This function initializes the inference job and performs any necessary setup. It returns a boolean value indicating whether initialization was successful or not.
	 * It creates the queue's and the task needed for the inference job to run in parallel context
	 * This function must be called once before calling any of the inference api's
	 *
	 * @return `true` if initialization was successful, `false` otherwise.
	 */
	static bool setup(void);

	/**
	 * @brief Initializes the inference job with the provided model and tensor arena.
	 *
	 * @param modelAddress Pointer to the memory location of the model.
	 * @param tensorArenaAddress Pointer to the memory location of the tensor arena.
	 * @param tensorArenaSize Size of the tensor arena.
	 * @param resolver MicroOpResolver for resolving operators.
	 *
	 * @return True if initialization succeeds, false otherwise.
	 */
	bool init(const uint8_t *modelAddress, uint8_t *tensorArenaAddress,
			uint32_t tensorArenaSize, tflite::MicroOpResolver &resolver);

	/**
	 * @brief Initializes the inference job with the provided model and inference allocator.
	 *
	 * @param modelAddress Pointer to the memory location of the model.
	 * @param allocator Pointer to the infer_alloc instance.
	 * @param resolver MicroOpResolver for resolving operators.
	 *
	 * @return True if initialization succeeds, false otherwise.
	 */
	bool init(const uint8_t *modelAddress, infer_alloc *allocator,
			tflite::MicroOpResolver &resolver);

	/**
	 * @brief Locks the tensor arena, waits for a specified time to acquire the lock.
	 *
	 * This function attempts to lock the tensor arena by taking a semaphore.
	 * It waits for a specified time (delay) to acquire the lock.
	 * Usage of lock is optional and is not at all mandatory in below cases
	 * 1. Application has only one model
	 * 2. Application has multiple models but all of them has individual tensor arena's
	 * 3. Application has multiple models and some of them might be sharing tensor arena, but
	 *    application itself takes care of its own that no two model which shares same tensor arena
	 *    access their tensor arena at the same time
	 *
	 * A lock should be taken after the init is done, just before the input data is loaded
	 * and should not be unlocked until the inference is finished and output data is
	 * processed or taken out from the tensor arena
	 *
	 * @param delay Time (in ticks) to wait to acquire the lock on the tensor arena.
	 *
	 * @return The status of the xSemaphoreTake API call as a BaseType_t value.
	 */
	BaseType_t lock_tensor_arena(TickType_t delay);

	/**
	 * @brief Returns the number of inputs for the model.
	 *
	 * @return Number of inputs for the model.
	 */
	size_t get_num_of_inputs();

	/**
	 * @brief Returns the size of the input.
	 *
	 * @param idx Index of the input buffer.
	 *
	 * @return Size of the input in bytes.
	 */
	size_t get_input_size(size_t input_idx);

	/**
	 * @brief Returns a pointer to the input buffer with the specified index.
	 *
	 * @param input_idx Index of the input buffer.
	 *
	 * @return Pointer to the input buffer.
	 */
	int8_t* get_input_buffer(size_t input_idx);

	/**
	 * @brief Sets the input data for a TensorFlow Lite model.
	 *
	 * @param index The index of the input tensor in the TensorFlow Lite model.
	 * @param data A pointer to the input data to be copied to the input tensor location.
	 *
	 * @return None.
	 *
	 * @note This function copies the input data to the specified input tensor location in the TensorFlow Lite model.
	 * The size of the input data must match the size of the input tensor.
	 * If the provided index is out of bounds or the data pointer is null, no action is taken.
	 */
	void set_input_data(size_t input_idx, int8_t* data);

	/**
	 * @brief Queue a inference and wait for it to finish.
	 *
	 * This is a blocking call and the task from which it gets called will get blocked
	 * until the inference is finished
	 *
	 * @return TfLiteStatus Returns the status of the inference job execution.
	 */
	TfLiteStatus invoke_sync();

	/**
	 * @brief Queue a inference and wait for it to finish.
	 *
	 * @return TfLiteStatus Returns the status of the inference job execution.
	 * Internally calls the invoke_sync()
	 */
	TfLiteStatus invoke();

	/**
	 * @brief Type definition for callback function.
	 *
	 * The callback passed by the user will be saved in this variable.
	 * After the inference is over and output data is ready, this will get called from infer_job::task context
	 *
	 * @param infer Pointer to the job instance.
	 * @param arg Argument passed to the callback function from the user at the time of async call.
	 * @param status Status of the inference.
	 */
	using Callback = void (*)(infer_job*, uint32_t user_arg, TfLiteStatus status);

	/**
	 * @brief Queue a inference asynchronously.
	 *
	 * This is a non blocking call and the caller task can continue on its context.
	 * This function will return immediately after the job is queued
	 * Callback provided will get called with the specified argument when
	 * the inference is completed.
	 *
	 * @param callback A pointer to a callback function to be called when the
	 *                 inference is completed. If no callback is provided,
	 *                 no action will be taken when the inference is completed.
	 * @param arg An optional argument to be passed to the callback function.
	 *
	 * @return BaseType_t Returns the value returned by xQueueSend, indicating whether the job was
	 * successfully sent to the queue or not.
	 */
	BaseType_t invoke_async(Callback callback, int32_t arg);

	/**
	 * @brief Returns the number of outputs for the model.
	 *
	 * @return Number of outputs for the model.
	 */
	size_t get_num_of_outputs();

	/**
	 * @brief Returns the size of the output.
	 *
	 * @param idx Index of the output buffer.
	 *
	 * @return Size of the output in bytes.
	 */
	size_t get_output_size(size_t output_idx);

	/**
	 * @brief Returns a pointer to the output buffer with the specified index.
	 *
	 * @param idx Index of the output buffer.
	 *
	 * @return Pointer to the output buffer.
	 */
	int8_t* get_output_buffer(size_t output_idx);

	/**
	 * @brief Returns a pointer to the output tensor with the specified index.
	 *
	 * @param idx Index of the output tensor.
	 *
	 * @return Pointer to the output tensor.
	 */
	TfLiteTensor* get_output_tensor(size_t idx);

	// A pointer to a structure representing the dimensionality interpretation
	// that the buffer should have. NOTE: the product of elements of `dims`
	// and the element datatype size should be equal to `bytes` below.
	int32_t get_output_dim_size(size_t idx);
	float get_output_scale(size_t idx);
	int32_t get_output_zero_point(size_t idx);

	int32_t get_output_dims(size_t idx, int32_t* dims);

	/**
	 * @brief Retrieves the output data for a TensorFlow Lite model.
	 *
	 * @param index The index of the output tensor in the TensorFlow Lite model.
	 * @param[out] data A pointer to the buffer to store the output data.
	 *
	 * @return None.
	 *
	 * @note This function retrieves the output data from the specified output tensor location in the TensorFlow Lite model
	 * and stores it in the provided buffer. The size of the buffer must match the size of the output tensor.
	 * If the provided index is out of bounds or the data pointer is null, no action is taken.
	 */
	void get_output_data(size_t output_idx, int8_t* buffer);

	/**
	 * @brief Releases the tensor arena
	 * The tensor arena lock should be released only after the inference is finished and output processing
	 * or output data is taken out of the tensor arena
	 * If tensor arena lock is released before that, then there is a possibility of the output become
	 * corrupted due to some other model trying to write the input data to the tensor arena
	 *
	 * For details on when to use and when not mandatory to use the lock mechanism, refer to comment section
	 * in lock_tensor_arena function
	 *
	 * @return None
	 */
	void release_tensor_arena(void);

	/**
	 * @brief Get used tensor arena size
	 *
	 * This data can be used to optimize the size required for the tensor arena for a particular model
	 *
	 * To allocate memory for the tensor arena, it's recommended to start with a large
	 * number and then use this API to check the used bytes. The api should be called only after the init of the model
	 * The optimal size of the tensor arena depends on the model's requirements and the
	 * hardware platform. It's important to test and tune the size for your specific use
	 * case to ensure the model runs efficiently and reliably.
	 *
	 * A good practice is to keep the tensor arena size ~1KB higher than the actual used bytes
	 * It's also important to check that the arena used bytes are not reduced after reducing the tensor arena
	 * If it is reduced then keep it a bit more higher value.
	 *
	 * @return None
	 */
	size_t get_used_tensor_arena_size(void);

	/**
	 * @brief Returns a pointer to the MicroInterpreter instance.
	 *
	 * @return Pointer to the MicroInterpreter instance.
	 */
	tflite::MicroInterpreter* get_interpreter();

	/**
	 * @brief Returns a pointer to the allocator instance.
	 *
	 * This api is needed when two models need to share the tensor arena between them
	 * Instead of providing a new tensor arena, the user can pass the allocator info
	 * of a previous model at the time of init as below
	 *
	 *     vw.init(model_ptr_vww, mnst.get_allocator_info(), vww::get_resolver());
	 *
	 * @return Pointer to the allocator instance.
	 */
	infer_alloc* get_allocator_info();

	/**
	 * @brief Finds the maximum difference between the actual output and expected results.
	 * It takes in an index of the output and an array containing the expected results.
	 * It then calculates and returns the maximum difference between the actual output and expected results.
	 *
	 * @param idx Index of the output.
	 * @param expected Pointer to an array containing the expected results.
	 *
	 * @return The maximum difference between the actual output and expected results as a uint8_t value.
	 */
	uint8_t find_max_diff(size_t output_idx, int8_t* expected_data);

	/**
	 * @brief Print the error metrics between the actual output and expected results.
	 * It takes in an index of the output and an array containing the expected results.
	 * It then calculates and prints the metrics between the actual output and expected results.
	 * Below metrics will be computed and printed
	 * 1. MAXDIFF
	 * 2. MAE
	 * 3. MSE
	 * 4. RMSE
	 * 5. PSNR
	 *
	 * @param idx Index of the output.
	 * @param expected Pointer to an array containing the expected results.
	 *
	 * @return None.
	 */
	void print_error_metrics(size_t output_idx, int8_t* expected_data);

	/**
	 * @brief De Init the inference job.
	 *
	 * This function deletes the task and the queue used by the infer which were created in the setup call
	 *
	 * @return None.
	 */
	static void cleanup(void);
private:
	/**
	 * @brief The state of an inference operation.
	 *
	 * This enumeration defines the possible states of an inference operation.
	 * It can be used to track the progress of an inference or to report the
	 * result of an inference.
	 */
	enum class infer_state_en {
	  IDLE,         /**< The inference operation is idle. */
	  IN_PROGRESS,  /**< The inference operation is in progress. */
	  FINISHED      /**< The inference operation has finished successfully. */
	};

	/**
	 * @brief Queue handle for asynchronous inference.
	 */
	static QueueHandle_t m_infer_queue;

	/**
	 * @brief Status of the inference.
	 */
	static bool m_setup_done;

	/**
	 * @brief Handle for inference task. Used while clean up to delete the task
	 */
	static TaskHandle_t m_task_handle;

	/**
	 * @brief Callback function pointer which gets called after an infer is finished.
	 */
	Callback m_callback;

	/**
	 * @brief User argument to be passed while calling the callback function.
	 */
	uint32_t m_arg;

	/**
	 * @brief Status of the inference.
	 */
	TfLiteStatus m_status;

	/**
	 * @brief Semaphore which signals the inference finish status, user can also wait on this semaphore.
	 */
	SemaphoreHandle_t m_infer_in_progress { nullptr };

	/**
	 * @brief All allocation info including tensor arena its size and the micro allocator which could be shared.
	 * It also hold the semaphore to grand a single model access to the tensor arena
	 */
	infer_alloc *m_alloc_info { nullptr };

	/**
	 * @brief Flag to check whether the allocator is own allocator or sharing with other model.
	 */
	bool m_own_allocator;

	/**
	 * @brief Base address of the model.
	 */
	const uint8_t *m_model_address { nullptr };

	/**
	 * @brief Tensorflow model.
	 */
	const tflite::Model *m_model { nullptr };

	/**
	 * @brief Tensorflow Micro interpreter.
	 */
	tflite::MicroInterpreter *m_interpreter { nullptr };

	/**
	 * @brief Inference state variable.
	 */
	infer_state_en m_infer_state {infer_state_en::IDLE};

	/**
	 * @brief State variable which indicates if init was done successfull.
	 */
	bool m_init_done {false};

	/**
	 * @brief infer task, waits for the job to be queued and invokes tensorflow inference, once inference is done it calls  the assigned callback
	 *
	 * @return None.
	 */
	static void task(void *argument);

	/**
	 * @brief Default callback function for sync calls.
	 *
	 * This function will get registered as callback for the invoke_sync call
	 */
	static void infer_sync_callback(infer_job* obj, uint32_t arg, TfLiteStatus status);

	/**
	 * @brief Invokes a actual tensorflow lite inference
	 * To be called from the infer task
	 *
	 * @return None.
	 */
	void tf_invoke();

	/**
	 * @brief Clear the last infer status
	 *
	 * @return None.
	 */
	void clear_infer_status();

	/**
	 * @brief Check whether any call back is registered and if yes, call the same
	 *
	 * @return None.
	 */
	void trigger_callback(void);

	/**
	 * @brief Signals that the inference is done and triggers the callback function
	 *
	 * @return None.
	 */
	void infer_completed();

	/**
	 * @brief This function waits for a specified amount of time for a TensorFlow Lite
	 * inference to be completed before returning.
	 *
	 * @param delay The amount of time to wait before returning, in ticks.
	 *
	 * @return BaseType_t Returns the value returned by xQueueSend, indicating whether the job was
	 * successfully sent to the queue or not.
	 */
	BaseType_t wait_for_infer_done(TickType_t delay);
};

#endif	///_INFER_JOB_HPP_
