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
 * @file dmem_wrapper_test.c
 *
 * @brief	This file contains functions to unit test the DMEM
 * @details The tests are divided into 2 types:
 *			positive tests - check functionality, expected to pass
 *			negative tests - check error conditions, expected to fail
 */

//****************************** Include files *********************************

#include "dmem.h"
#include "dmem_test.h"
#include "logger.h"
#include "region_defs.h"

//**************************** Macro definitions *******************************

#define NUM_OF_ALLOCATIONS						1000
#define TEST_ALLOCATION_SIZE					100
#define TEST_ALIGNMENT							16
#define TEST_INVALID_ALIGNMENT					10
#define NUM_OF_REGIONS							1

//***************************       Variables       ****************************

extern uint32_t Image$$ARM_LIB_HEAP$$Base;
extern uint32_t total_heap_size;

#ifdef CONFIG_RTOS_FreeRTOS_HEAP_5
    volatile uint32_t code_heap_base = (uint32_t)&(Image$$ARM_LIB_HEAP$$Base);
#endif

//*************************** Function Declarations ****************************

/**
 * @brief	Check address alignment
 * @return	Success/Failure
 */
int is_aligned(void *address, int alignment)
{
  // Get the alignment mask.
  int mask = alignment - 1;

  // Check if the address is a multiple of the alignment.
  return ((uintptr_t)address & mask) == 0;
}

/**
 * @brief	Test allocating memory dynamically
 * @return	DMEM_TEST_RC_OK/FAIL
 */
uint32_t dmem_test_malloc(void)
{
    // Negative test: Allocation size is zero
    uint32_t *zero_size_block = (uint32_t *)dmem_malloc(0);

    if (zero_size_block != NULL)
    {
        dmem_free(zero_size_block);
        return DMEM_TEST_RC_FAIL;
    }

    // Negative test: size larger than any available heap region
    uint32_t *large_size_block = (uint32_t *)dmem_malloc(total_heap_size + 1);
    if (large_size_block != NULL)
    {
        dmem_free(large_size_block);
        return DMEM_TEST_RC_FAIL;
    }

    // Positive test: Successful memory allocation and deallocation
    uint32_t *p_allocated_block = (uint32_t *)dmem_malloc(sizeof(uint32_t));
    if (p_allocated_block == NULL)
    {
        return DMEM_TEST_RC_FAIL;
    }

    // Clean up positive test allocation
    dmem_free(p_allocated_block);

    return DMEM_TEST_RC_OK;
}

/**
 * @brief Test aligned dynamic allocation function
 *
 * @return DMEM_TEST_RC_OK/FAIL
 */
uint32_t dmem_test_aligned_alloc(void)
{
    // Negative test: Alignment is not a power of 2
    void* invalid_alignment_buf = dmem_aligned_malloc(TEST_ALLOCATION_SIZE, TEST_INVALID_ALIGNMENT);

    if (invalid_alignment_buf != NULL)
    {
        dmem_free_aligned(invalid_alignment_buf);
        return DMEM_TEST_RC_FAIL;
    }

    // Negative test: Allocation size is zero
    void* zero_size_buf = dmem_aligned_malloc(0, TEST_ALIGNMENT);
    if (zero_size_buf != NULL)
    {
        dmem_free_aligned(zero_size_buf);
        return DMEM_TEST_RC_FAIL;
    }

    // Negative test: Allocation size exceeds heap size
    void* large_size_buf = dmem_aligned_malloc(total_heap_size + 1, TEST_ALIGNMENT);
    if (large_size_buf != NULL)
    {
        dmem_free_aligned(large_size_buf);
        return DMEM_TEST_RC_FAIL;
    }

    dmem_test_get_heap_stats();

    // Positive test: Successful allocation
    void* aligned_buf = dmem_aligned_malloc(TEST_ALLOCATION_SIZE, TEST_ALIGNMENT);

    if (aligned_buf == NULL)
    {
        return DMEM_TEST_RC_FAIL;
    }

    if (is_aligned(aligned_buf, TEST_ALIGNMENT) != 1)
    {
        // Test failed: Memory allocation failed
        dmem_free_aligned(aligned_buf);
        return DMEM_TEST_RC_FAIL;
    }

    // Release allocated memory
    dmem_free_aligned(aligned_buf);

    return DMEM_TEST_RC_OK;
}

/**
 * @brief	Test releasing allocated memory
 * @return	DMEM_TEST_RC_OK/FAIL
 */
uint32_t dmem_test_free(void)
{
    // Positive test: Successful memory allocation and deallocation
    uint32_t *p_allocated_block = (uint32_t *)dmem_malloc(sizeof(uint32_t));
    if (p_allocated_block == NULL)
    {
        // Test failed: Memory allocation failed
        return DMEM_TEST_RC_FAIL;
    }

    // Store a value in the allocated memory block
    *p_allocated_block = 42;

    // Free the allocated memory
    dmem_free(p_allocated_block);

    // Test passed: Memory released successfully
    return DMEM_TEST_RC_OK;
}

/**
 * @brief	Test allocating multiple blocks of the same size
 * @return	DMEM_TEST_RC_OK/FAIL
 */
uint32_t dmem_test_calloc(void)
{
    int i;
    uint32_t *p_allocated_block;
    const size_t num_blocks = 5;
    const size_t block_size = sizeof(uint32_t);

    // Allocate memory for multiple blocks using calloc
    p_allocated_block = (uint32_t*) dmem_calloc(num_blocks, block_size);

    if (p_allocated_block == NULL)
    {
        // Test failed: Memory allocation failed
        return DMEM_TEST_RC_FAIL;
    }

    // Verify that each block is initialized to zero
    for (i = 0; i < num_blocks; i++)
    {
        if (p_allocated_block[i] != 0)
        {
            // Test failed: The allocated block is not initialized to zero
            dmem_free(p_allocated_block);
            return DMEM_TEST_RC_FAIL;
        }
    }

    // Free the allocated memory
    dmem_free(p_allocated_block);

    // Test passed: Memory allocation and initialization successful
    return DMEM_TEST_RC_OK;
}

/**
 * @brief	Test get free heap size
 * @return	DMEM_TEST_RC_OK/FAIL
 */
uint32_t dmem_test_get_free_heap_size(void)
{
    LOG_INFO(LOG_MOD_DMEM, "Current free heap size: %lu bytes \n", (unsigned long) dmem_get_free_heap_size());
    return DMEM_TEST_RC_OK;
}

/**
 * @brief	Test get minimum ever free heap size
 * @return	DMEM_TEST_RC_OK/FAIL
 */
uint32_t dmem_test_get_minimum_free_heap_size(void)
{
    LOG_INFO(LOG_MOD_DMEM, "Minimum heap size during this run: %lu bytes \n", (unsigned long)dmem_get_minimum_free_heap_size());
    return DMEM_TEST_RC_OK;
}

/**
 * @brief	Test get information about heap
 * @return	DMEM_TEST_RC_OK/FAIL
 */
uint32_t dmem_test_get_heap_stats(void)
{
    HeapStats_t heap_stats;

    dmem_get_heap_stats(&heap_stats);

    LOG_INFO(LOG_MOD_DMEM, "Current largest free block: %lu bytes \n", (unsigned long) heap_stats.xSizeOfLargestFreeBlockInBytes);
    LOG_INFO(LOG_MOD_DMEM, "Current smallest free block: %lu bytes \n", (unsigned long) heap_stats.xSizeOfSmallestFreeBlockInBytes);
    LOG_INFO(LOG_MOD_DMEM, "Current number of free blocks: %lu\n", (unsigned long) heap_stats.xNumberOfFreeBlocks);
    LOG_INFO(LOG_MOD_DMEM, "Number of successful allocations: %lu \n", (unsigned long) heap_stats.xNumberOfSuccessfulAllocations);
    LOG_INFO(LOG_MOD_DMEM, "Number of successful frees: %lu \n", (unsigned long) heap_stats.xNumberOfSuccessfulFrees);

    return DMEM_TEST_RC_OK;
}

/**
 * @brief	Test dump heap blocks
 * @return	DMEM_TEST_RC_OK/FAIL
 */
uint32_t dmem_test_dump_heap_blocks(void)
{
    /** Memory allocation, dump, and deallocation */
    uint32_t* p_allocated_block;
    uint32_t* p_second_allocated_block;

    p_allocated_block = (uint32_t *)dmem_malloc(15 * sizeof(uint32_t));

    if (p_allocated_block == NULL)
    {
        // Test failed: Memory allocation failed
        return DMEM_TEST_RC_FAIL;
    }

    // Store a value in the allocated memory block
    *p_allocated_block = 42;

    p_second_allocated_block = (uint32_t *)dmem_malloc(20 * sizeof(uint32_t));
    if (p_allocated_block == NULL)
    {
        // Test failed: Memory allocation failed
        return DMEM_TEST_RC_FAIL;
    }

    // Store a value in the allocated memory block
    *p_allocated_block = 47;

    LOG_INFO(LOG_MOD_DMEM, "Heap blocks dump: \n");
    dmem_dump_heap_blocks();

    // Free the allocated memory
    dmem_free(p_allocated_block);
    dmem_free(p_second_allocated_block);

    return DMEM_TEST_RC_OK;
}

/**
 * @brief	Test get dynamically allocated size (on heap)
 * @return	DMEM_TEST_RC_OK/FAIL
 */
uint32_t dmem_test_get_allocated_size(void)
{
    uint32_t block_allocated_size = dmem_get_total_allocated_size();
    uint32_t *p_allocated_block;

    if (block_allocated_size == 0)
    {
        return DMEM_TEST_RC_FAIL;
    }

    // Allocating memory to test size of allocated blocks increase
    p_allocated_block = (uint32_t *)dmem_malloc(100 * sizeof(uint32_t));
    if (p_allocated_block == NULL)
    {
        return DMEM_TEST_RC_FAIL;
    }

    if (dmem_get_total_allocated_size() <= block_allocated_size)
    {
        return DMEM_TEST_RC_FAIL;
    }

    dmem_dump_heap_blocks();

    // Clean up allocation
    dmem_free(p_allocated_block);

    return DMEM_TEST_RC_OK;
}

/**
 * @brief Test dmem_get_free_size, dmem_get_minimum_free_size,
 * and dmem_get_largest_free_block functions.
 *
 * @return DMEM_TEST_RC_OK/DMEM_TEST_RC_FAIL
 */
uint32_t dmem_test_get_functions(void)
{
    // Test dmem_get_free_size
    uint32_t free_size = dmem_get_free_size();

    if (free_size == 0 || free_size > total_heap_size)
    {
        return DMEM_TEST_RC_FAIL;
    }

    // Test dmem_get_minimum_free_size
    uint32_t min_free_size = dmem_get_minimum_free_size();
    if (min_free_size == 0 || min_free_size > total_heap_size)
    {
        return DMEM_TEST_RC_FAIL;
    }

    // Test dmem_get_largest_free_block
    uint32_t largest_free_block_size = dmem_get_largest_free_block();
    if (largest_free_block_size == 0 || largest_free_block_size > total_heap_size)
    {
        return DMEM_TEST_RC_FAIL;
    }

    return DMEM_TEST_RC_OK;
}

