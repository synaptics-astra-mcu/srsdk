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


/**
 * @file		dmem.h
 *
 * @brief		This file defines the DMEM functions - wrapper functions of heap_5 of freeRTOS and extensions
 *
 * @details		The functions provide a handle to allocate/deallocate, specify the memory region and the byte alignment
 */

#ifndef _DMEM_H_
#define _DMEM_H_

#ifdef __cplusplus
extern "C" {
#endif

//****************************** Include files *********************************

#include "stdbool.h"

#include "FreeRTOS.h"
#include "task.h"

//**************************** Macro definitions *******************************

/// DMEM specific error codes
#define DMEM_SERVICE_OK                 	 0
#define DMEM_ERROR_NO_MEM              		-1   ///< Out of memory
#define DMEM_ERROR_INVALID_ARG         		-2   ///< Invalid argument
#define DMEM_ERROR_INVALID_STATE       		-3   ///< Invalid state
#define DMEM_ERROR_INVALID_SIZE        		-4   ///< Invalid size
#define DMEM_ERROR_ALLOCATION_FAILED        -5   ///< Allocation failed
#define DMEM_ERROR_INVALID_HEAP        		-6   ///< Invalid heap
#define DMEM_ERROR_INVALID_ALIGNMENT     	-7   ///< Invalid alignment

//***************************** Type definitions *******************************


//*************************** Function Declarations ****************************

/**
 * @brief  					Initialize DMEM
 * 							Define heap regions to dynamically allocate in (multiple non contiguous memory regions)
 * @return 					No return value
 */
void dmem_init();

/**
 * @brief  					Malloc function: Wrapper function of freeRTOS pvPortMalloc
 *
 * @param block_size		Block size to allocate
 * @return 					void pointer to the allocated space, or NULL if there's insufficient memory available
 */
void *dmem_malloc(size_t block_size);

/**
 * @brief Allocate memory with custom alignment
 *
 * @param wanted_size The size of memory to allocate
 * @param alignment Desired alignment for the memory block
 * @return Pointer to the allocated memory, or NULL if allocation fails
 */
void *dmem_aligned_malloc(size_t wanted_size, size_t alignment);

/**
 * @brief Free memory allocated using dmem_aligned_malloc
 *
 * @param pv Pointer to the user block returned by dmem_aligned_malloc
 */
void dmem_free_aligned(void *pv);

/**
 * @brief  					Free function: Wrapper function of freeRTOS vPortFree
 *
 * @param p_block			pointer to block to free
 * @return 					No return value
 */
void dmem_free(void *p_block);

/**
 * @brief  					Calloc: Wrapper function of freeRTOS pvPortCalloc
 *
 * @param num_of_blocks		Number of blocks of the same size to allocate
 * @param block_size		Block size
 * @return 					void pointer to the allocated space, or NULL if there's insufficient memory available
 */
void *dmem_calloc(size_t num_of_blocks, size_t block_size);

/**
 * @brief  					Get free heap size: Wrapper function of freeRTOS xPortGetFreeHeapSize
 *
 * @return 					Size of free memory in heap
 */
size_t dmem_get_free_heap_size(void);

/**
 * @brief  					Get minimum free heap size: Wrapper function of freeRTOS xPortGetMinimumEverFreeHeapSize
 *
 * @return 					Minimum size of free memory on heap during all of runtime
 */
size_t dmem_get_minimum_free_heap_size(void);

/**
 * @brief  					Heap stats: Wrapper function of freeRTOS vPortGetHeapStats
 *
 * @param p_heap_stats		pointer to struct to fill with information about the heap
 * @return 					No return value
 */
void dmem_get_heap_stats(HeapStats_t *p_heap_stats);

/**
 * @brief  					Function dumps all allocated blocks on heap
 *
 * @return 					No return value
 */
void dmem_dump_heap_blocks(void);

/**
 * @brief  					Function prints first allocated block on heap
 *
 * @return 					No return value
 */
void dmem_print_first_block(void);

/**
 * @brief  					Function gets sum of all dynamically allocated blocks through dmem service
 *
 * @return 					Size of current dynamically allocated blocks
 */
uint32_t dmem_get_allocated_blocks_size(void);

/**
 * @brief  					Function gets current dynamic allocations size
 *
 * @return 					Sum of all dynamic allocations
 */
uint32_t dmem_get_total_allocated_size(void);

/**
 * @brief  					Function gets free size in heap (Sum of free blocks)
 *
 * @return 					Free size in heap
 */
uint32_t dmem_get_free_size(void);

/**
 * @brief  					Function gets The minimum amount of total free memory (sum of all free blocks) there has been in the heap since the system booted
 *
 * @return 					Minimum free size in heap
 */
uint32_t dmem_get_minimum_free_size(void);

/**
 * @brief  					The size (in bytes) of the largest block
 *
 * @return 					Size of largest free block
 */
uint32_t dmem_get_largest_free_block(void);


#ifdef __cplusplus
}
#endif

#endif // _DMEM_H_
