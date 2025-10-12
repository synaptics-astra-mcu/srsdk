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


// This file has all the interfaces to represent a memory block

#ifndef _MEMBLK_H
#define _MEMBLK_H

#ifdef __cplusplus
extern "C" {
#endif

#define DATA_FORMAT_INTERLEAVED      0
#define DATA_FORMAT_SEGMENTED_CHN_L  1
#define DATA_FORMAT_SEGMENTED_CHN_R  2

    /** Generic memory block header    */
    typedef struct mem_block_header
    {

        int8_t  usage_count;       // The app should never modify this directlt
        uint8_t  producer_id;       // Id of the processing element that produced this buffer
        uint8_t  num_channels;      //number of data channels, < example for audio, mono = 1, stereo = 2
        // for accel xyz, num_channels = 3
        // for RGB   image num_channels = 3
        uint8_t  element_size;      // element size of one element in bytes
        uint16_t num_elements;      // number of data elements
        uint8_t  data_format;       // interleaved or segmented
        uint8_t  pool_id;           // Id of the pool this memory block belongs to
        uint32_t start_time;        //time stamp when the buffer was allocated 
        union
		{
        	struct Audio_aux_data
			{
        		uint8_t	sampling_rate_khz;
        		uint8_t frame_count;

			}audio_aux_data;
        	uint32_t aux_data;
		};

    }mem_block_header_t;

// Generic memory block

    typedef struct mem_block
    {
        mem_block_header_t  header;
        uint8_t             data[];  // Assuming C99 compliant compiler supporting flexible array

    }mem_block_t;

    // Pool of memory blocks
    typedef struct mem_block_pool{
        QueueHandle_t    mem_block_free_Q; // Handle to the FreeQ 
        int              num_mem_blocks; // number of memory blocks handled by this queue
        size_t           size_one_mem_block; // Size in bytes of each memory  block
        int              num_elements; // max elements
        int              element_size; // element size in bytes
        int              index; // index id in the global memoy pool
        void* buf_start; // Start address of the  memory pool
        void* buf_end; // Start address of the last block in the pool
    } mem_block_pool_t;


// Public  Fucntions

 /** @brief memory block Pool initialization function
 *
 *
 * @param[in,out] pool_handle  pointer mem_block_pool_t. Newly created
 *                          queues will be populated here
 * @param[in] pmem pointer to memory for use as memory block
 * @param[in] mem_size size of the total memory managed by this memory pool
 * @param[in] item_count number of maximum elements per memory block
 * @param[in] item_size_bytes size of each element in bytes (2 for 16-bit samples)
 *
 * @return returns 0 on success, an error code otherwise
 */
    int memblk_pool_init(mem_block_pool_t* pool_handle,
        void* pmem,
        int mem_size,
        int item_count,
        int item_size_bytes);

    /** @brief Get memory block pool handle associated with given memory block
       *
       * @param[in] memory block pointer to memory  block
       *
       * @return memory block pool handle associated with the memory block
       */
    mem_block_pool_t* memblk_pool_get_handle(mem_block_t* mem_block);

    /** @brief Acquire a free memory  block from mem_block_free_Q (with usage_count =0)
     *
     * @param[in] pool_handle pointer to mem_block_pool_t initialized
     *                                using memblk_pool_init
     * @param[in,out] mem_block pointer to an available memory block will be
     *                                returned here
     * @param[in] xTicksToWait The maximum amount of time to wait blocking the task
     *                                to acquire an data block. This value has no significance when called from ISR context.
     * @return return 0 on success, an error code otherwise
     *
     */
    int memblk_pool_acquire(mem_block_pool_t* pool_handle, mem_block_t** mem_block, TickType_t xTicksToWait);

    
    /** @brief Releases a memory block.This involves decrementing usage_count,
     *   pushes the mmeory block to memory  block free queue when usage_count reaches 0
     *
     * @param[in] mem_block pointer to memory block to be release
     * @param[in] context     1= ISR, 0= Task context 
     *
     */
    void memblk_pool_release(mem_block_t* mem_block);

   

    /** @brief Get number of memory blocks that are acquired so far coresponding to a pool
     *
     * @param[in] pool_handle  identifies a pool of memory block
     *                               
     *
     * @return number of memory blocks that have been acquired
     */
    int memblk_pool_num_acquired(mem_block_pool_t* pool_handle);

    /** @brief Get number of memory blocks that are available for acquiring
     *
     * @param[in] pool_handle identifies a pool of memory block
     *
     * @return number of memory blocks available for acquiring
     */
    int memblk_pool_num_available(mem_block_pool_t* pool_handle);


    /** @brief Update memory block's use count
     *
     *  @param[in] mem_block  pointer to the memory blocks
     *  @param[in] count      increment the use count by "count"
     *  @return updated use count for the datablock
     */
    int8_t memblk_pool_usecount_increment (mem_block_t* mem_block, int8_t count);

    
    /** @brief Reset a memory block pool, release all memory blocks that are in use.The memory block comes to init state
     *
     * @param[in] pool_handle pointer to memory bock pool
     * @return number of data blocks previously allocated before the reset call
     */
    int memblk_pool_reset(mem_block_pool_t* pool_handle);


    void memblk_reset_pool_array(void);
  
#ifdef __cplusplus
}
#endif

#endif




