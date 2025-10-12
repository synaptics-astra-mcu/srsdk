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
 * @file	memblk.c
 *
 * @brief	This file contains exported definitions, variable and function declarations
 * 		 	of the...TBD
 *
 * @details
 */

//****************************** Include files *********************************
#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "semphr.h"
#include "queue.h"
#include "memblk.h"

#include "logger.h"
#include "dmem.h"

#ifndef TRUE
#define TRUE							(1)
#endif
#ifndef FALSE
#define FALSE							(0)
#endif

//To be moved to a header file

#define PRODUCER_ID_NONE 0x10
#define NUM_CHANNELS_UNKNOWN 0xFF
#define DATA_FORMAT_INTERLEAVED      1
#define DATA_FORMAT_SEGMENTED        2
#define DATA_FORMAT_UNKNOWN          0xFF

#define MAX_MPOOL_ARRAY_SIZE 15
mem_block_pool_t * mem_pool_list[MAX_MPOOL_ARRAY_SIZE]; ///< Global DBM Array holding pointers to Datablock manager handles
static int gmemPoolArrayCount = 0;   // holds the count of datablock manager handles index for gdbmArray

//**************************** Function definitions ****************************


static int do_validate(mem_block_pool_t* pool_handle, mem_block_t* memblk)
{
    if ((!pool_handle) || (!memblk))
        return FALSE; 
    if (((void*)memblk >= pool_handle->buf_start) &&
        ((void*)memblk <= pool_handle->buf_end)
        )
    {
        return TRUE;      
    }
    else
    {
        return FALSE;        
    }
}
static uint8_t memblk_pool_usecount_decrement(mem_block_t* mem_block)
{
    if (mem_block->header.usage_count != 0)
        return  memblk_pool_usecount_increment(mem_block, -1);
    else
        return mem_block->header.usage_count;
}

typedef struct alloc_info_dbg
{
	mem_block_t * fblk;
	int free_count;
	int alooc_count;

}alloc_info_dbg_t;
alloc_info_dbg_t * mem_info = NULL;

// Public functions
int memblk_pool_init(mem_block_pool_t* pool_handle, void* pmem, int mem_size, int item_count, int item_size_bytes)
{
    int retcode = 0;
    int mem_blk_size = 0;
    int num_mem_blocks = 0; 
    mem_block_t* pnext_item =NULL;
    //LOG_DEBUG(LOG_MOD_SYSTEM,"%s:%d entered %s()\n", __FILE__, __LINE__, __FUNCTION__);
    if (gmemPoolArrayCount < MAX_MPOOL_ARRAY_SIZE)
    {
       //Make all memory blocks to align at 4 byte boundary
        mem_blk_size = (item_count * item_size_bytes) + sizeof(mem_block_header_t);
        mem_blk_size = (mem_blk_size + 3) & ~0x03;
        num_mem_blocks = (mem_size) / mem_blk_size;
        pool_handle->num_mem_blocks = num_mem_blocks;
        pool_handle->element_size = item_size_bytes;
        pool_handle->num_elements = item_count;
        pool_handle->size_one_mem_block = mem_blk_size;
        pool_handle->index = gmemPoolArrayCount;
        mem_pool_list[gmemPoolArrayCount] = pool_handle;
        pool_handle->mem_block_free_Q = xQueueCreate(num_mem_blocks, sizeof(mem_block_t *));

        if (NULL == pool_handle->mem_block_free_Q)
        {
        	LOG_ERROR(LOG_MOD_SYSTEM," Error : in creating Queue of memoery blocks\n");
            retcode = -2; //TBD: replace with proper error code
        }
        else
        {
            // adjust the start address to 4-byte boundary and fill the queue entry
            pnext_item = (mem_block_t*)(((uint32_t)pmem + 3) & ~0x03);
            mem_info = dmem_malloc( 20 * sizeof (alloc_info_dbg_t));
            for (int index = 0; index < num_mem_blocks; index++) {
                xQueueSend(pool_handle->mem_block_free_Q, (void*)&pnext_item, (TickType_t)0);
                mem_info[index].alooc_count = 0;
                 mem_info[index].free_count =1;
                 mem_info[index].fblk = pnext_item;
                pnext_item = (mem_block_t*)((uint32_t)pnext_item + mem_blk_size);
            }
           // Deal with start and end addess
            pool_handle->buf_start = pmem;
            pnext_item = (mem_block_t*)((uint32_t)pnext_item - mem_blk_size);
            pool_handle->buf_end = pnext_item;
            gmemPoolArrayCount++;
        }
    }
    else
    {
        LOG_ERROR(LOG_MOD_SYSTEM,"Error: No more Free Pools available\n");
        retcode = -1; //TBD: replace with proper error code

    }
    //LOG_DEBUG(LOG_MOD_SYSTEM,"%s() returned with return code =%d\n",__FUNCTION__, retcode);
    return retcode;
}



int memblk_pool_acquire(mem_block_pool_t* pool_handle, mem_block_t** mem_block, TickType_t xTicksToWait)
{
    BaseType_t ret_rtos = 0;
    int retval = 0;
    mem_block_t* tmp_blk = NULL;
    TickType_t tickCount = 0;
    BaseType_t xHigherPriorityTaskWoken = 0;

    if (!pool_handle)
    {
        LOG_ERROR(LOG_MOD_SYSTEM," Error: Invalid pool handle \n");
        retval = -1; // TBD 
    }
    else
    {
        *mem_block = NULL;
        if (xPortIsInsideInterrupt())
        {
            ret_rtos = xQueueReceiveFromISR(pool_handle->mem_block_free_Q, &tmp_blk, &xHigherPriorityTaskWoken);
            tickCount = xTaskGetTickCountFromISR();
        }
        else
        {
            ret_rtos = xQueueReceive(pool_handle->mem_block_free_Q, &tmp_blk, xTicksToWait);
            tickCount = xTaskGetTickCount();
        }
       
        if (pdTRUE == ret_rtos)

        {
        	for ( int index = 0; index < 20; index ++ )
        	        	{
        	        	  if(mem_info[index].fblk == tmp_blk)
        	        	  {
        	        		  mem_info[index].free_count = mem_info[index].free_count-1;
        	        		  mem_info[index].alooc_count = mem_info[index].alooc_count +1;
        	        		  if (mem_info[index].alooc_count >1 ){
        	        			  LOG_ERROR(LOG_MOD_SYSTEM," double alloc of same \n");
        	        		  }
        	        	  }
        	        	}
            *mem_block = tmp_blk;
            (*mem_block)->header.usage_count = 0;
            (*mem_block)->header.pool_id = pool_handle->index;
            (*mem_block)->header.start_time = tickCount;
            (*mem_block)->header.element_size = pool_handle->element_size;
            (*mem_block)->header.num_elements = pool_handle->num_elements;
            (*mem_block)->header.producer_id = PRODUCER_ID_NONE;
            (*mem_block)->header.num_channels = NUM_CHANNELS_UNKNOWN;
            (*mem_block)->header.data_format = DATA_FORMAT_UNKNOWN;
        }
        else
        {
            // TODO: Handle this more gracefully instead of causing a violent crash
            LOG_ERROR(LOG_MOD_SYSTEM," Error: in receiveing from RTOS queue acq=%d,free=%d \n",  memblk_pool_num_acquired(pool_handle),memblk_pool_num_available(pool_handle) );
            retval = -2;// TBD
        }


    }
#if !defined(_MSC_VER) // Not avaialble in windows SIM
    if (xHigherPriorityTaskWoken)
    {
        portYIELD_FROM_ISR( xHigherPriorityTaskWoken );
    }
#endif
    return retval;


}


void memblk_pool_release(mem_block_t* mem_block )
{
    mem_block_pool_t* pool_handle = NULL;
    int8_t  usage_count = 0;
    BaseType_t xHigherPriorityTaskWoken = 0;
    pool_handle = memblk_pool_get_handle(mem_block);
  
    if (mem_block->header.usage_count > 0)
    {
        usage_count= memblk_pool_usecount_decrement(mem_block);


    }

    if(0 == usage_count)
    {
        // add this block to free Q
        if (xPortIsInsideInterrupt())
        {
          xQueueSendFromISR(pool_handle->mem_block_free_Q, &mem_block, &xHigherPriorityTaskWoken);
        }           
        else
        {
           xQueueSend(pool_handle->mem_block_free_Q, &mem_block, 0);
        }
        for (int index = 0; index < 20; index ++ )
                        	{
                        	  if(mem_info[index].fblk == mem_block)
                        	  {
                        		  mem_info[index].free_count = mem_info[index].free_count+ 1;
                        		  mem_info[index].alooc_count = mem_info[index].alooc_count -1;
                        	  }
                        	  if (mem_info[index].free_count >1 ){
                        	          	        			  LOG_ERROR(LOG_MOD_SYSTEM," double free of same \n");
                        	          	        		  }
                        	}
#if !defined(_MSC_VER)
        if (xHigherPriorityTaskWoken)
        {
        	portYIELD_FROM_ISR( xHigherPriorityTaskWoken );
        }
#endif
            
    }
    return;
    
}


int memblk_pool_num_acquired(mem_block_pool_t* pool_handle)
{
    return((int) (uxQueueSpacesAvailable(pool_handle->mem_block_free_Q))); // Use RTOS queue APIs. 
}

int memblk_pool_num_available(mem_block_pool_t* pool_handle)
{
    return ((int)(uxQueueMessagesWaiting(pool_handle->mem_block_free_Q)));
}

mem_block_pool_t* memblk_pool_get_handle(mem_block_t* mem_block)
{
    mem_block_pool_t * handle  = NULL;
    if (mem_block) {
        // Get the index into mem_pool_list
        handle = mem_pool_list[mem_block->header.pool_id];

        // Validate  the address range
        if (!do_validate(handle, mem_block))
            handle = NULL;
    }
    return handle;
}


int8_t memblk_pool_usecount_increment(mem_block_t* mem_block, int8_t count)
{
    UBaseType_t saved_interrupt_status;
    int8_t usage_count = 0;

    if (xPortIsInsideInterrupt())
        saved_interrupt_status = taskENTER_CRITICAL_FROM_ISR();
    else
        taskENTER_CRITICAL();
    mem_block->header.usage_count += count;
    usage_count = mem_block->header.usage_count;
    if (xPortIsInsideInterrupt())
        taskEXIT_CRITICAL_FROM_ISR(saved_interrupt_status);
    else
        taskEXIT_CRITICAL();

    return usage_count;
}

int memblk_pool_reset(mem_block_pool_t* pool_handle)
{
    mem_block_t* temp_mem_block = NULL;
    int num_acquired = 0;
    int mem_blk_size = 0;
    int total_num_blks = 0;

    //LOG_DEBUG(LOG_MOD_SYSTEM,"%s:%d entered %s()\n", __FILE__, __LINE__, __FUNCTION__);

    // Retrieve the needed info
    num_acquired = memblk_pool_num_acquired(pool_handle);    
    mem_blk_size = pool_handle->size_one_mem_block;
    total_num_blks = pool_handle->num_mem_blocks;
    temp_mem_block = (mem_block_t *)(((uint32_t)(pool_handle->buf_start) + 3) & ~0x03);
    /* Enter critical section */
    taskENTER_CRITICAL();
    xQueueReset(pool_handle->mem_block_free_Q);
    for (int k = 0; k < total_num_blks; k++) {
        memset(&(temp_mem_block->header), 0, sizeof(temp_mem_block->header));
        xQueueSend(pool_handle->mem_block_free_Q, (void*)&temp_mem_block, (TickType_t)0);
        temp_mem_block = (mem_block_t*)((uint32_t)temp_mem_block + mem_blk_size);
    }
    taskEXIT_CRITICAL();
    /* Exit critical section */
   // LOG_DEBUG(LOG_MOD_SYSTEM,"%s() returned with return value =%d\n", __FUNCTION__, num_acquired);
    return num_acquired;

}

void memblk_reset_pool_array(void)
{
	gmemPoolArrayCount = 0;
}
