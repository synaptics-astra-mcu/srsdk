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
 * @file 		dmem.c
 *
 * @brief 		This file implements the DMEM functions - wrapper functions of heap_5 of freeRTOS
 *
 * @details 	The functions provide a handle to allocate/deallocate, specify the memory region and the byte alignment
 */

//****************************** Include files *********************************

#include <stdio.h>
#include <stddef.h>
#include "region_defs.h"
#include "dev_common.h"
#include "logger.h"
#include "dmem.h"
#include "dmem_internal.h"

//**************************** Macro definitions *******************************

#define MULTI_HEAPS_MANAGEMENT			0
#define ADD_WILL_OVERFLOW(a, b)			((a) > (HEAP_SIZE - (b)))
#ifdef CONFIG_RTOS_FreeRTOS_HEAP_5
	#define ADD_WILL_OVERFLOW_HEAP_MEM(a, b)		((a) > (HEAP_MEM_SIZE - (b)))
#endif
#define BYTE_ALIGNMENT_16      			16
#define BYTE_ALIGNMENT_MASK				0x000F
#define BLOCK_USED_FLAG 				((size_t)1 << ((sizeof(size_t) * 8) - 1))

typedef ptrdiff_t tlsfptr_t;

/*
 * Casting and minimum/maximum macros.
 */
#define tlsf_cast(t, exp)				((t) (exp))
#define tlsf_min(a, b)					((a) < (b) ? (a) : (b))
#define tlsf_max(a, b)					((a) > (b) ? (a) : (b))

#ifndef align_up
	#define align_up(num, align)		(((num) + ((align) - 1)) & ~((align) - 1))
#endif

// Number of bytes we're using for storing the aligned pointer offset
typedef uint16_t offset_t;
#define PTR_OFFSET_SZ					sizeof(offset_t)


//***************************** Variable definitions *******************************

#if defined (__ARMCC_VERSION)
	volatile uint32_t code_heap_base_internal = (uint32_t)&(Image$$ARM_LIB_HEAP$$Base);
#else
	volatile uint32_t code_heap_base_internal = (uint32_t)&(__HeapBase);
#endif

#ifdef CONFIG_RTOS_FreeRTOS_HEAP_5
#if defined(__ARMCC_VERSION)
	volatile uint32_t code_heap_mem_base = (uint32_t)&(Image$$ER_DATA_SRAM_HEAP$$Base);
#else
	volatile uint32_t code_heap_mem_base = (uint32_t)&(_SramHeapBase_);
#endif
#endif

#ifdef RTE_RTOS_FreeRTOS_HEAP_4
	__attribute__((section("uc_heap"))) uint8_t ucHeap[ configTOTAL_HEAP_SIZE ];
#endif //RTE_RTOS_FreeRTOS_HEAP_4

uint32_t total_heap_size = HEAP_SIZE;


//****************************  Type definitions ******************************

/**
 * @brief Structure to represent allocated memory blocks using dmem service
 * Structure will be used to span heap blocks for memory tracking and debugging purposes
 */
typedef struct memory_block
{
    void *address; 					///< Pointer to the allocated memory
    size_t size;   					///< Size of the allocated memory
    struct memory_block *next; 		///< Pointer to the next memory block
} st_memory_block;

/**
 * @brief Pointer to the head of the allocated blocks linked list
 */
#if defined (__ARMCC_VERSION)
	st_memory_block end_node = {((void *)&(Image$$ARM_LIB_HEAP$$Base)) + HEAP_SIZE - sizeof(st_memory_block), sizeof(st_memory_block), NULL};
	st_memory_block start_node = {((void *)&(Image$$ARM_LIB_HEAP$$Base)), sizeof(st_memory_block), &end_node};
#else
	st_memory_block end_node = {((void *)&(__HeapBase)) + HEAP_SIZE - sizeof(st_memory_block), sizeof(st_memory_block), NULL};
	st_memory_block start_node = {((void *)&(__HeapBase)), sizeof(st_memory_block), &end_node};
#endif
st_memory_block *allocated_blocks_list = &start_node;

//****************************** Internal functions ****************************


//****************************** API functions *********************************

#ifdef CONFIG_RTOS_FreeRTOS_HEAP_5
/**
 * @brief	See full documentation of dmem_define_heap_regions() in dmem.h
 */
INIT_CODE static void dmem_define_heap_regions(const HeapRegion_t *const p_heap_regions)
{
    vPortDefineHeapRegions(p_heap_regions);
}
#endif // CONFIG_RTOS_FreeRTOS_HEAP_5

/**
 * @brief	See full documentation of dmem_init() in dmem.h
 */
INIT_CODE void dmem_init()
{
#ifdef CONFIG_RTOS_FreeRTOS_HEAP_5
	HeapRegion_t heap_regions[] =
	{
		{(uint8_t*)code_heap_base_internal, HEAP_SIZE},
		{(uint8_t*)code_heap_mem_base, HEAP_MEM_SIZE},
		{ NULL, 0 } // Terminate array
	};
    dmem_define_heap_regions(heap_regions);
    total_heap_size = HEAP_SIZE + HEAP_MEM_SIZE;
#endif // CONFIG_RTOS_FreeRTOS_HEAP_5
}

/**
 * @brief	Port every malloc function to pvPortMalloc()
 */
#if defined(__ARMCC_VERSION)
void *$Sub$$malloc(size_t block_size)
{
    return dmem_malloc(block_size);
}
#elif !defined(__clang__) && !defined(__ARMCC_VERSION)
void *malloc(size_t block_size)
{
    return dmem_malloc(block_size);
}
#endif

/**
 * @brief Allocate memory with custom alignment
 *
 * @param wanted_size The size of memory to allocate
 * @param alignment Desired alignment for the memory block
 * @return Pointer to the allocated memory, or NULL if allocation fails
 */
#if CONFIG_UC_AUDIO_ENABLED
extern int norm_l(int32_t L_var1);
#endif

void *dmem_aligned_malloc(size_t wanted_size, size_t alignment)
{
	void * ptr = NULL;
	void * p_block;

#if CONFIG_UC_AUDIO_ENABLED
	alignment				= (1 << (31 - norm_l(wanted_size)));
#endif

	// We want it to be a power of two since
	// align_up operates on powers of two
	if (((alignment - 1) & alignment) != 0 || wanted_size == 0)
	{
		// Alignment is not a power of two, return NULL
		return NULL;
	}

	if (alignment && wanted_size)
	{
		/*
		 * Allocate extra bytes to ensure the alignment (Add offset value)
		 */
		uint32_t hdr_size = PTR_OFFSET_SZ + (alignment);
#ifdef CONFIG_RTOS_FreeRTOS_HEAP_5
		if ((ADD_WILL_OVERFLOW(wanted_size, hdr_size)) && ADD_WILL_OVERFLOW_HEAP_MEM(wanted_size, hdr_size))
#else
		if (ADD_WILL_OVERFLOW(wanted_size, hdr_size))
#endif
		{
			return NULL;
		}

		p_block = dmem_malloc(wanted_size + hdr_size);

		if(p_block)
		{
			/*
			 * Add the offset size to malloc's pointer
			 * (Always store the offset)
			 * Then align the resulting value to the
			 * target alignment
			 */
			ptr = (void *) align_up(((uintptr_t)p_block + PTR_OFFSET_SZ), alignment);

			// Calculate the offset and store it
			// behind the aligned pointer
			*((offset_t *)ptr - 1) = (offset_t)((uintptr_t)ptr - (uintptr_t)p_block);

		} // else NULL, could not malloc
	}

	if (ptr)
	{
		memset(ptr, 0, wanted_size);
	}

	//assert( !((ptr == 0)  && (wanted_size!=0)) );
	return ptr;
}

/**
 * @brief Free memory allocated using dmem_aligned_malloc
 *
 * @param pv Pointer to the user block returned by dmem_aligned_malloc
 */
void dmem_free_aligned(void *ptr)
{
	/*
	 * Walk backwards from the passed-in pointer
	 * to get the pointer offset. Convert to an offset_t
	 * pointer and rely on pointer math to get the data
	 */
    offset_t offset = *((offset_t *)ptr - 1);

    /*
    * Using the offset, get the original pointer and call free
    */
    void * p = (void *)((uint8_t *)ptr - offset);
    dmem_free(p);
}

/**
 * @brief Allocate dynamic memory using the FreeRTOS function
 *
 * @param size Size of the memory to allocate.
 * @return Pointer to the allocated memory, or NULL if allocation fails or size is zero.
 */
void *dmem_malloc(size_t block_size)
{
	void *allocated_memory = pvPortMalloc(block_size);

	if (allocated_memory != NULL)
	{
		// Create the memory block entry to add to the blocks linked list

		// Allocate a new node for the linked list
		st_memory_block *new_node = (st_memory_block *)pvPortMalloc(sizeof(st_memory_block));

		if (new_node)
		{
			new_node->address = allocated_memory;
			new_node->size = block_size;
			new_node->next = NULL;
		}

		// Insert the new block in increasing order of addresses between start_node and end_node
		st_memory_block *prev = &start_node;
		st_memory_block *current = start_node.next;

		while (current && current->address < allocated_memory)
		{
			prev = current;
			current = current->next;
		}

		prev->next = new_node;
		new_node->next = current;

		// Update start_node's next if there are no nodes in between
		if (prev == &start_node && current == &end_node)
		{
			start_node.next = new_node;
		}

		memset(allocated_memory, 0, block_size);
	}
	else
	{
		//LOG_ERROR(LOG_MOD_DMEM, "Failed to Allocate memory!!!\n");
	}

	//assert( !((allocated_memory == 0)  && (block_size!=0)) );
	return allocated_memory;
}

/**
 * @brief	See full documentation of dmem_free() in dmem.h
 */
void dmem_free(void *p_block)
{
    if (p_block)
    {
        // Find the memory block in the list
        st_memory_block *prev = &start_node; // Initialize prev to start_node
        st_memory_block *current = start_node.next;

        while (current && current->address != p_block)
        {
            prev = current;
            current = current->next;
        }

        if (current)
        {
            // Remove the block from the list
            prev->next = current->next;

            // Free the block entry's memory
            vPortFree(current);

            // Check if this is the last node in the list
            if (prev == &start_node && current->next == NULL)
            {
                allocated_blocks_list = NULL; // Set the list to NULL
            }
        }
    }

    vPortFree(p_block);
}

/**
 * @brief	Port every free function to vPortFree()
 */
#if defined(__ARMCC_VERSION)
void $Sub$$free(void *p_block)
{
    dmem_free(p_block);
}
#elif !defined(__clang__) && !defined(__ARMCC_VERSION)
void free(void *p_block)
{
    dmem_free(p_block);
}
#endif

/**
 * @brief	See full documentation of dmem_get_free_heap_size() in dmem.h
 */
size_t dmem_get_free_heap_size(void)
{
    return xPortGetFreeHeapSize();
}

/**
 * @brief	See full documentation of dmem_get_minimum_free_heap_size() in dmem.h
 */
size_t dmem_get_minimum_free_heap_size(void)
{
    return xPortGetMinimumEverFreeHeapSize();
}

/**
 * @brief	Port every calloc function to pvPortCalloc()
 */
#if defined(__ARMCC_VERSION)
void *$Sub$$calloc(size_t num_of_blocks, size_t block_size)
{
    return dmem_calloc(num_of_blocks, block_size);
}
#elif !defined(__clang__) && !defined(__ARMCC_VERSION)
void *calloc(size_t num_of_blocks, size_t block_size)
{
    return dmem_calloc(num_of_blocks, block_size);
}
#endif

#if defined (__ARMCC_VERSION)
void *$Sub$$_calloc_r(size_t num_of_blocks, size_t block_size)
{
    return dmem_calloc(num_of_blocks, block_size);
}
#elif !defined(__clang__) && !defined(__ARMCC_VERSION)
void *_calloc_r(struct _reent *,size_t num_of_blocks, size_t block_size)
{
    return dmem_calloc(num_of_blocks, block_size);
}
#endif

/**
 * @brief	See full documentation of dmem_calloc() in dmem.h
 */
void *dmem_calloc(size_t num_of_blocks, size_t block_size)
{
    // Use pvPortCalloc to allocate memory
    void *allocated_memory = pvPortCalloc(num_of_blocks, block_size);

    if (allocated_memory)
    {
        // Create the memory block entry to add to the blocks linked list

        // Allocate a new node for the linked list
        st_memory_block* new_node = (st_memory_block*) pvPortMalloc(sizeof(st_memory_block));

        if (new_node)
        {
            new_node->address = allocated_memory;
            new_node->size = num_of_blocks * block_size;
            new_node->next = NULL;
        }

        // Insert the new block in increasing order of addresses
        st_memory_block *prev = &start_node;
        st_memory_block *current = start_node.next;
        while (current && (current->address < allocated_memory))
        {
            prev = current;
            current = current->next;
        }

        prev->next = new_node;
        new_node->next = current;
    }

    return allocated_memory;
}

/**
 * @brief	See full documentation of dmem_get_heap_stats() in dmem.h
 */
void dmem_get_heap_stats(HeapStats_t *p_heap_stats)
{
    vPortGetHeapStats(p_heap_stats);
}

/**
 * @brief	See full documentation of dmem_dump_heap_blocks() in dmem.h
 */
void dmem_dump_heap_blocks(void)
{
	st_memory_block *current = allocated_blocks_list;
	st_memory_block *previous_block = NULL;
	int cnt_block = 0;

	/* Check linked list isn't empty */
	if (current == 0x0)
	{
		LOG_INFO(LOG_MOD_DMEM, "0 dynamically allocated blocks. \n");
		return;
	}
	LOG_INFO(LOG_MOD_DMEM, "              prev          	next                size		overhead\n");
	LOG_INFO(LOG_MOD_DMEM, "              ----------------------------------------------------------\n");

	while (current != 0x0)
	{
		/* Increment the number of blocks */
		cnt_block++;
		if (current == &start_node)
		{
			LOG_INFO(LOG_MOD_DMEM, "0x%8p:	0x%8p     0x%8p    %10zu    %10zu \n", current->address, previous_block, current->next, current->size, current->size);
		}
		else if (current->next == &end_node)
		{
			LOG_INFO(LOG_MOD_DMEM, "0x%8p:	0x%8p     0x%8p    %10zu    %10zu \n", current->address, previous_block, current->next->address, current->size, current->next->size);
			break;
		}
		else
		{
			LOG_INFO(LOG_MOD_DMEM, "0x%8p:	0x%8p     0x%8p    %10zu    %10zu \n", current, previous_block, current->next, current->size, (size_t)current->next - (size_t)current - current->size);
		}

		/* Move to the next block in the chain until the last block is reached. */
		previous_block = current;
		current = current->next;
	}

	LOG_INFO(LOG_MOD_DMEM, "              ----------------------------------------------------------\n");
	LOG_INFO(LOG_MOD_DMEM, "Printed %d dynamically allocated blocks on the heap \n\n", cnt_block);
}

/**
 * @brief	See full documentation of dmem_print_first_block() in dmem.h
 */
void dmem_print_first_block(void)
{
    if (allocated_blocks_list)
    {
        st_memory_block *first_block = allocated_blocks_list;
        LOG_INFO(LOG_MOD_DMEM, "First Allocated Block:\n");
        LOG_INFO(LOG_MOD_DMEM, "Address: %p\n", first_block->address);
        LOG_INFO(LOG_MOD_DMEM, "Size: %zu\n", first_block->size);
    }
    else
    {
    	LOG_INFO(LOG_MOD_DMEM, "No allocated blocks found \n");
    }
}

/**
 * @brief	See full documentation of dmem_get_allocated_blocks_size() in dmem.h
 */
uint32_t dmem_get_allocated_blocks_size(void)
{
	st_memory_block *current = allocated_blocks_list;
	uint16_t sum_sizes = 0;

	while (current != 0x0)
	{
		/* Sum of allocated blocks */
		sum_sizes += current->size;

		/* Move to the next block in the chain until the last block is reached. */
		current = current->next;
	}

	return sum_sizes;
}

/**
 * @brief	See full documentation of dmem_get_total_allocated_size() in dmem.h
 */
uint32_t dmem_get_total_allocated_size(void)
{
	HeapStats_t heap_stats;

	dmem_get_heap_stats(&heap_stats);
	return total_heap_size - heap_stats.xAvailableHeapSpaceInBytes;
}

/**
 * @brief	See full documentation of dmem_get_free_size() in dmem.h
 */
uint32_t dmem_get_free_size(void)
{
	HeapStats_t heap_stats;

	dmem_get_heap_stats(&heap_stats);
	return heap_stats.xAvailableHeapSpaceInBytes;
}

/**
 * @brief	See full documentation of dmem_get_minimum_free_size() in dmem.h
 */
uint32_t dmem_get_minimum_free_size(void)
{
	HeapStats_t heap_stats;

	dmem_get_heap_stats(&heap_stats);
	return heap_stats.xMinimumEverFreeBytesRemaining;
}

/**
 * @brief	See full documentation of dmem_get_largest_free_block() in dmem.h
 */
uint32_t dmem_get_largest_free_block(void)
{
	HeapStats_t heap_stats;

	dmem_get_heap_stats(&heap_stats);
	return heap_stats.xSizeOfLargestFreeBlockInBytes;
}

#if !defined(__ARMCC_VERSION) && defined(__clang__)
void *__wrap_malloc(size_t size) { 
	return dmem_malloc(size); }

void __wrap_free(void *ptr) { 
	dmem_free(ptr); }

void *__wrap_calloc(size_t n, size_t sz) { 
	return dmem_calloc(n, sz); }

void *__wrap__calloc_r(struct _reent *r, size_t n, size_t sz) {
    (void)r; return dmem_calloc(n, sz);
}
#endif
