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
 * \file 	 sr110_device.c
 *
 * \brief	 This file contains Register and fields table (According to: aon_main_registers.h)
 *
 * \details  Structure defines for each register the values of its fields
 */


/*******************************************************************************
*                               Include files
*******************************************************************************/

#include "clk.h"
#if CONFIG_MODULE_DMA_ENABLED
#include "dma_registers.h"
#endif /* CONFIG_MODULE_DMA_ENABLED */


/*************************************************************************************************/
#if CONFIG_MODULE_DMA_ENABLED

/****************************************************************************************
 *                                    DMA Section
****************************************************************************************/

/*******************************************************************************
 *                             Function definitions
 *******************************************************************************/
extern void dma_channel_interrupt_handler(dma_instance_en id, uint32_t channel);

/**
 * \brief   Initialize SoC-specific configurations for the given DMA instance.
 * \details Enables clock and performs a soft reset on the
 *          specified DMA instance.
 *          Also releases the core reset for the DMA controller
 *          to bring it out of reset.
 * \param   id DMA instance identifier (e.g., DMA_0 or DMA_1).
 * \return  None.
 */
void dma_soc_init(dma_instance_en id)
{
    switch (id) {
        case DMA_0:
            clk_enable(DMA0_CLK);
            HW_REG_FIELD_WRITE(GLOBAL_S_BASE_ADDRESS,  GLOBAL_TOP_STICKY_RST, DMA0_CORE_RSTN, 0x1);
            /* Reset all registers in DMA 0 */
            HW_REG_FIELD_WRITE(GLOBAL_S_BASE_ADDRESS, GLOBAL_DMA0_RST, SYNC_RST, 0x1);
            HW_REG_FIELD_WRITE(GLOBAL_S_BASE_ADDRESS, GLOBAL_DMA0_RST, SYNC_RST, 0x0);
            break;
        case DMA_1:
            clk_enable(DMA1_CLK);
            HW_REG_FIELD_WRITE(GLOBAL_S_BASE_ADDRESS, GLOBAL_TOP_STICKY_RST, DMA1_CORE_RSTN, 0x1);
            /* Reset all registers in DMA 1 */
            HW_REG_FIELD_WRITE(GLOBAL_S_BASE_ADDRESS, GLOBAL_DMA1_RST, SYNC_RST, 0x1);
            HW_REG_FIELD_WRITE(GLOBAL_S_BASE_ADDRESS, GLOBAL_DMA1_RST, SYNC_RST, 0x0);
            break;
        default:
            break;
    }
}

/**
 * \brief   De-initialize SoC-specific configs for the given DMA instance.
 * \details Disables the clock for the specified DMA instance.
 * \param   id DMA instance identifier (e.g., DMA_0 or DMA_1).
 * \return  None.
 */
void dma_soc_deinit(dma_instance_en id)
{
    switch (id) {
        case DMA_0:
            clk_disable(DMA0_CLK);
            break;
        case DMA_1:
            clk_disable(DMA1_CLK);
            break;
        default:
            break;
    }
}

/**
 * \brief  DMA0 Channel 0 ISR
 * \details Handles interrupt for DMA0 Channel 0
 */
ISR_CODE void DMA0_Channel0_Handler(void)
{
    dma_channel_interrupt_handler(DMA_0, 0);
}

/**
 * \brief  DMA0 Channel 1 ISR
 * \details Handles interrupt for DMA0 Channel 1
 */
ISR_CODE void DMA0_Channel1_Handler(void)
{
    dma_channel_interrupt_handler(DMA_0, 1);
}

/**
 * \brief  DMA0 Channel 2 ISR
 * \details Handles interrupt for DMA0 Channel 2
 */
ISR_CODE void DMA0_Channel2_Handler(void)
{
    dma_channel_interrupt_handler(DMA_0, 2);
}

/**
 * \brief  DMA0 Channel 3 ISR
 * \details Handles interrupt for DMA0 Channel 3
 */
ISR_CODE void DMA0_Channel3_Handler(void)
{
    dma_channel_interrupt_handler(DMA_0, 3);
}

/**
 * \brief  DMA0 Channel 4 ISR
 * \details Handles interrupt for DMA0 Channel 4
 */
ISR_CODE void DMA0_Channel4_Handler(void)
{
    dma_channel_interrupt_handler(DMA_0, 4);
}

/**
 * \brief  DMA0 Channel 5 ISR
 * \details Handles interrupt for DMA0 Channel 5
 */
ISR_CODE void DMA0_Channel5_Handler(void)
{
    dma_channel_interrupt_handler(DMA_0, 5);
}

/**
 * \brief  DMA0 Channel 6 ISR
 * \details Handles interrupt for DMA0 Channel 6
 */
ISR_CODE void DMA0_Channel6_Handler(void)
{
    dma_channel_interrupt_handler(DMA_0, 6);
}

/**
 * \brief  DMA0 Channel 7 ISR
 * \details Handles interrupt for DMA0 Channel 7
 */
ISR_CODE void DMA0_Channel7_Handler(void)
{
    dma_channel_interrupt_handler(DMA_0, 7);
}

/**
 * \brief  DMA1 Channel 0 ISR
 * \details Handles interrupt for DMA1 Channel 0
 */
ISR_CODE void DMA1_Channel0_Handler(void)
{
    dma_channel_interrupt_handler(DMA_1, 0);
}

/**
 * \brief  DMA1 Channel 1 ISR
 * \details Handles interrupt for DMA1 Channel 1
 */
ISR_CODE void DMA1_Channel1_Handler(void)
{
    dma_channel_interrupt_handler(DMA_1, 1);
}

/**
 * \brief  DMA1 Channel 2 ISR
 * \details Handles interrupt for DMA1 Channel 2
 */
ISR_CODE void DMA1_Channel2_Handler(void)
{
    dma_channel_interrupt_handler(DMA_1, 2);
}

/**
 * \brief  DMA1 Channel 3 ISR
 * \details Handles interrupt for DMA1 Channel 3
 */
ISR_CODE void DMA1_Channel3_Handler(void)
{
    dma_channel_interrupt_handler(DMA_1, 3);
}

/**
 * \brief  DMA1 Channel 4 ISR
 * \details Handles interrupt for DMA1 Channel 4
 */
ISR_CODE void DMA1_Channel4_Handler(void)
{
    dma_channel_interrupt_handler(DMA_1, 4);
}

/**
 * \brief  DMA1 Channel 5 ISR
 * \details Handles interrupt for DMA1 Channel 5
 */
ISR_CODE void DMA1_Channel5_Handler(void)
{
    dma_channel_interrupt_handler(DMA_1, 5);
}

/**
 * \brief  DMA1 Channel 6 ISR
 * \details Handles interrupt for DMA1 Channel 6
 */
ISR_CODE void DMA1_Channel6_Handler(void)
{
    dma_channel_interrupt_handler(DMA_1, 6);
}

/**
 * \brief  DMA1 Channel 7 ISR
 * \details Handles interrupt for DMA1 Channel 7
 */
ISR_CODE void DMA1_Channel7_Handler(void)
{
    dma_channel_interrupt_handler(DMA_1, 7);
}

#endif /* CONFIG_MODULE_DMA_ENABLED */
