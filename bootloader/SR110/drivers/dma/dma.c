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
* @file  dma.c
*
* @brief DMA Driver for the arm 350 controller
*
* @details Flow:  There are 2 dma controllers in the system
* 				  initialize instance with dma_init
* 				  request a channel dma_request_channel
* 				  release when not needed dma_release_channel
*/

#include "syna_device.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include "dma.h"
#include "dma1_registers.h"
#include "FreeRTOS.h"
#include "semphr.h"
#include "hw_reg_macro.h"
#include "hardware_reg.h"
#include "dev_common.h"
#include "clk.h"
#include "soc_registers.h"

// DMA STATE
enum dma_state
{
	DMA_STATE_IDLE = 0,
	DMA_STATE_INITIALIZED
};

typedef struct dma_configuration
{
	enum dma_state 		state;
	SemaphoreHandle_t 	mutex;
	StaticSemaphore_t   mutex_buf;  // static allocation for the mutex
	uint32_t			address;
}dma_configuration_t;

dma_configuration_t dma_configuration[DMA_NUM_INSTANCE] = {
		{.state = DMA_STATE_IDLE,
		 .mutex = 0,
		 .address = DMA0_BASE_ADDRESS,
		},
		{.state = DMA_STATE_IDLE,
		 .mutex = 0,
		 .address = DMA1_BASE_ADDRESS,
		},
};


uint32_t	dma_channel_construct_all(dma_instance_t instance);
uint32_t	dma_channel_deinit_all(dma_instance_t instance);
uint32_t	dma_get_total_num_of_channels(dma_instance_t instance);
uint32_t	dma_channel_get_free_channel(dma_instance_t instance, dma_channel_access_t access, uint32_t *ch);
uint32_t	dma_channel_return_free_channel(dma_instance_t instance, uint32_t ch);

#define     SEM_TAKE_TICK_WAIT 	1000

/**
 * @brief Initialize the DMA and its resources
 *
 *		  Set DMA state to initialized
 *		  construct all channels
 *		  allocate a mutex for channel allocation
 *
 * @param dma_instance_t:  	instance of the DMA
 * @return on success 		DMA_RC_OK
 * 		   			    	DMA_RC_ALREADY_INITIALIZED
 * 		   			    	DMA_RC_INVALID_INSTANCE
 */
INIT_CODE uint32_t dma_init(dma_instance_t instance)
{
	uint32_t rc = DMA_RC_ALREADY_INITIALIZED;

	if(instance != DMA_INSTANCE_0 && instance !=  DMA_INSTANCE_1)
	{
		rc = DMA_RC_INVALID_INSTANCE;
	}
	else if(dma_configuration[instance].state == DMA_STATE_IDLE)
	{
        if(instance == DMA_INSTANCE_0)
        {
			clk_enable(DMA0_CLK); 
        	HW_REG_FIELD_WRITE(GLOBAL_S_BASE_ADDRESS, GLOBAL_TOP_STICKY_RST, DMA0_CORE_RSTN, 0x1);

        	// Reset all registers in DMA 0
        	HW_REG_FIELD_WRITE(GLOBAL_S_BASE_ADDRESS, GLOBAL_DMA0_RST, SYNC_RST, 0x1);
        	HW_REG_FIELD_WRITE(GLOBAL_S_BASE_ADDRESS, GLOBAL_DMA0_RST, SYNC_RST, 0x0);

        }
        else
        {		
			clk_enable(DMA1_CLK); 
        	HW_REG_FIELD_WRITE(GLOBAL_S_BASE_ADDRESS, GLOBAL_TOP_STICKY_RST, DMA1_CORE_RSTN, 0x1);

        	// Reset all registers in DMA 1
			HW_REG_FIELD_WRITE(GLOBAL_S_BASE_ADDRESS, GLOBAL_DMA1_RST, SYNC_RST, 0x1);
			HW_REG_FIELD_WRITE(GLOBAL_S_BASE_ADDRESS, GLOBAL_DMA1_RST, SYNC_RST, 0x0);
        }

		if(dma_channel_construct_all(instance) == DMA_RC_OK)
		{
			dma_configuration[instance].mutex = xSemaphoreCreateBinaryStatic(&dma_configuration[instance].mutex_buf);

			if(dma_configuration[instance].mutex != NULL)
			{
				//The semaphore is created in the 'empty' state, meaning the semaphore must first be given
				if(xSemaphoreGive(dma_configuration[instance].mutex) != pdTRUE)
					return DMA_RC_SEM_GIVE_ERROR;

				dma_configuration[instance].state = DMA_STATE_INITIALIZED;
				rc = DMA_RC_OK;
				if(instance == DMA_INSTANCE_0)
				{
					NVIC_EnableIRQ(DMA0_COMB_NOSEC_IRQn);
					NVIC_EnableIRQ(DMA0_COMB_SEC_IRQn);
					NVIC_EnableIRQ(DMA0_SEC_VIOL_ERR_IRQn);
				}
				else
				{
					NVIC_EnableIRQ(DMA1_COMB_NOSEC_IRQn);
					NVIC_EnableIRQ(DMA1_COMB_SEC_IRQn);
					NVIC_EnableIRQ(DMA1_SEC_VIOL_ERR_IRQn);
				}
			}
			//<Secure Configuration Trigger Input Security Mapping - default all secured
			hw_reg_write(dma_configuration[instance].address + DMA0_SCFG_TRIGINSEC0_OFFSET, 0x0UL);
		}
		else
			rc = DMA_RC_FAIL;

	/**
	 * DMA-350 Trigger Masks
	 * 1 bit per trigger input to the DMA. When set to 1 will enable
	 * 	the trigger source into the DMA
	 *
	 * 	TODO: ethan verify any reason not to set
	 */
	hw_reg_write(SOC_S_BASE_ADDRESS + SOC_SOC_REG_DMA0_TRIG_EN_OFFSET, 0xFFFFFFFF);
	hw_reg_write(SOC_S_BASE_ADDRESS +SOC_SOC_REG_DMA1_TRIG_EN_OFFSET, 0xFFFFFFFF);

	}

	return rc;
}

/**
 * @brief Return allocated resource of DMA
 *
 *		  if channels are busy, stop activity
 *		  and return an error
 * @param
 * @return DMA_RC_OK on success
 *         DMA_RC_INVALID_INSTANCE invalid instance
 */
uint32_t dma_deinit(dma_instance_t instance)
{
	if(instance != DMA_INSTANCE_0 && instance !=  DMA_INSTANCE_1)
		return DMA_RC_INVALID_INSTANCE;

	dma_configuration[instance].state = DMA_STATE_IDLE;
	if( dma_channel_deinit_all(instance) != DMA_RC_OK)
	{

	}

    if(instance == DMA_INSTANCE_0)
    {
		NVIC_DisableIRQ(DMA0_COMB_NOSEC_IRQn);
		NVIC_DisableIRQ(DMA0_COMB_SEC_IRQn);
		NVIC_DisableIRQ(DMA0_SEC_VIOL_ERR_IRQn);
    }
    else
    {
		NVIC_DisableIRQ(DMA1_COMB_NOSEC_IRQn);
		NVIC_DisableIRQ(DMA1_COMB_SEC_IRQn);
		NVIC_DisableIRQ(DMA1_SEC_VIOL_ERR_IRQn);
      }


	if(dma_configuration[instance].mutex)
	{	// delete the semaphore
		vSemaphoreDelete(dma_configuration[instance].mutex);
	}

	clk_disable(DMA0_CLK); // TODO: verify same clock source for DMA0 and DMA1

	return DMA_RC_OK;
}

/**
 * @brief Allocate a channel
 *
 *		  Channel allocation by attribute: secured/privileged
 *		  Allocation is THREAD SAFE
 *		  Do not allocate from interrupt context
 *		  Secure determines also trigger in/out to be secured
 *
 * @param  ch  			OUT channel
 * @param  access		IN  attributes of requested channel secure/privileged
 *
 * @return DMA_RC_OK on success
 * 		   DMA_RC_INVALID_INSTANCE
 * 		   DMA_RC_NOT_INITIALIZED
 * 		   DMA_RC_SEM_ALLOC_TIMEOUT
 * 		   DMA_RC_SEM_GIVE_ERROR
 *         DMA_RC_NO_MORE_CHANNELS  no channels
 */
uint32_t dma_request_channel(dma_instance_t instance, uint32_t *channel, dma_channel_access_t access)
{
	uint32_t rc = DMA_RC_OK;

	if(instance != DMA_INSTANCE_0 && instance !=  DMA_INSTANCE_1)
		return DMA_RC_INVALID_INSTANCE;

	if(dma_configuration[instance].state != DMA_STATE_INITIALIZED)
		return DMA_RC_NOT_INITIALIZED;

	if(xSemaphoreTake(dma_configuration[instance].mutex, (TickType_t)SEM_TAKE_TICK_WAIT) != pdTRUE)
		return DMA_RC_SEM_ALLOC_TIMEOUT;

	// allocate according to access
	rc = dma_channel_get_free_channel(instance, access, channel);

	if(xSemaphoreGive(dma_configuration[instance].mutex) != pdTRUE)
		return DMA_RC_SEM_GIVE_ERROR;

	if(rc != DMA_RC_OK)
		return rc;

	return rc;
}

/**
 * @brief Release a channel
 *
 * 		  Case channel is not allocated / busy return error
 * 		  Release is THREAD SAFE
 *		  Do not release from interrupt context
 *
 * @param  ch  			IN channel
 * @return DMA_RC_OK on success
 *         DMA_RC_INVALID_CHANNEL_NUMBER channel does not exists
 *         DMA_RC_CHANNEL_BUSY channel busy
 *         DMA_RC_CHANNEL_NOT_ALLOCATED channel already released
 */
uint32_t dma_release_channel(dma_instance_t instance, uint32_t ch)
{
	uint32_t rc = DMA_RC_OK;

	if(instance != DMA_INSTANCE_0 && instance !=  DMA_INSTANCE_1)
		return DMA_RC_INVALID_INSTANCE;

	if(dma_configuration[instance].state != DMA_STATE_INITIALIZED)
			return DMA_RC_NOT_INITIALIZED;

	if(xPortIsInsideInterrupt())
	{
		if(xSemaphoreTakeFromISR(dma_configuration[instance].mutex, NULL) != pdTRUE)
					return DMA_RC_SEM_GIVE_ERROR;
	}
	else
	{
		if(xSemaphoreTake(dma_configuration[instance].mutex, (TickType_t)SEM_TAKE_TICK_WAIT) != pdTRUE)
				return DMA_RC_SEM_ALLOC_TIMEOUT;
	}


	if(dma_channel_return_free_channel(instance, ch) != DMA_RC_OK)
		rc = DMA_RC_NO_MORE_CHANNELS;

	if(xPortIsInsideInterrupt())
	{
		if(xSemaphoreGiveFromISR(dma_configuration[instance].mutex, NULL) != pdTRUE)
			return DMA_RC_SEM_GIVE_ERROR;
	}
	else
	{
		if(xSemaphoreGive(dma_configuration[instance].mutex) != pdTRUE)
					return DMA_RC_SEM_GIVE_ERROR;
	}

	return rc;
}

/**
 * @brief get number of supported channels by the ip
 *
 * @return number of supported channels
 */
uint32_t dma_get_num_channels(dma_instance_t instance)
{
	if(instance != DMA_INSTANCE_0 && instance !=  DMA_INSTANCE_1)
		return 0;

	return	dma_get_total_num_of_channels(instance);
}

/**
 * @brief  global Non-secure interrupt
 *
 * 			NSEC_STATUS
 */
ISR_CODE void DMA0_Combined_NoSec_Handler(void)
{
	//volatile uint32_t status = hw_reg_read(dma_configuration[instance].address +  DMA0_NSEC_STATUS_OFFSET);
	// add callback with the status
}

/**
 * @brief  global Secure interrupt
 *
 * 		   SEC_STATUS 	 Secure Status Register
 * 		   overall status of the Secure channels
 */
ISR_CODE void DMA0_Combined_Sec_Handler(void)
{
	//volatile uint32_t status = hw_reg_read(dma_configuration[instance].address +  DMA0_SEC_STATUS_OFFSET);
	// add callback with the status
}

/**
 * @brief  	Secure violation interrupt
 *
 *			should configure these
 *  		SCFG_CTRL Secure Configuration Control
 *  		This register defines the behavior of the DMAC when security violation occurs
 *
 *  		NTREN_SECACCVIO 1: interrupt raised for security violation
 *  		RSPTYPE_SECACCVIO 1: bus error.
 *
 *			than we can get status
 *  		SCFG_INTRSTATUS  interrupt status for security access violations
 *
 *  		INTR_SECACCVIO Set to �1� when SCFG.STAT_SECACCVIO
 *			is asserted and SCFG.INTREN_SECACCVIO = 1. RO
 *
 *			TAT_SECACCVIO Set to �1� when a security violation occurred W1C
 *
 *
 */
ISR_CODE void DMA0_Sec_Viol_Err_Handler(void)
{

}


ISR_CODE void DMA1_Combined_NoSec_Handler(void)
{

}

/**
 * @brief  global Secure interrupt
 *
 * 		   SEC_STATUS 	 Secure Status Register
 * 		   overall status of the Secure channels
 */
ISR_CODE void DMA1_Combined_Sec_Handler(void)
{

}

ISR_CODE void DMA1_Sec_Viol_Err_Handler(void)
{

}


// enable and register callback interrupt
//uint32_t dma_enable_global_int()
//{
	//HW_REG_FIELD_WRITE(dma_configuration[instance].address, DMA0_SEC_CTRL, INTREN_ANYCHINTR, 0x1);
//}
