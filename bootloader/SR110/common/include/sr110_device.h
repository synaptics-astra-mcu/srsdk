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
 * \file		sr110_device.h
 *
 *
 * \brief		Enumeration of pin names and mux functionalities for each pin
 *
 * \details		This enum defines the ball numbers to be used when handling pins
 *
 * \details		This enum defines the ball numbers to be used when handling pins
 * functions and configurations
 */

#ifndef SR110_DEVICE_H
#define SR110_DEVICE_H


#if defined(CONFIG_SOC_SR110)
    #include "sr110_cm55_bootloader.h"
#else
    #error "For SR110, define exactly one of CONFIG_TARGET_M55 or CONFIG_TARGET_M4"
#endif

#include <stdint.h>
#include <stdbool.h>
#include "hardware_reg.h"
#include "hw_reg_macro.h"

/******************************************************************************/
#if CONFIG_MODULE_DMA_ENABLED

/********************************************************************************
 *                              DMA Section
********************************************************************************/
/*******************************************************************************
*                               Enumerations
*******************************************************************************/
typedef enum dma_instance
{
	DMA_0 = 0,						/* instance 0 of dma */
	DMA_1 = 1,						/* instance 1 of dma */
	DMA_INSTANCE_COUNT
} dma_instance_en;

typedef enum {
    DMA0_CH0_IRQn = 33,
    DMA0_CH1_IRQn,
    DMA0_CH2_IRQn,
    DMA0_CH3_IRQn,
    DMA0_CH4_IRQn,
    DMA0_CH5_IRQn,
    DMA0_CH6_IRQn,
    DMA0_CH7_IRQn,
} DMA0_IRQn_en;

typedef enum {
    DMA1_CH0_IRQn = 66,
    DMA1_CH1_IRQn,
    DMA1_CH2_IRQn,
    DMA1_CH3_IRQn,
    DMA1_CH4_IRQn,
    DMA1_CH5_IRQn,
    DMA1_CH6_IRQn,
    DMA1_CH7_IRQn,
} DMA1_IRQn_en;

/**
 * \brief DMA trigger-in selector enum
 * \details Type-safe and user-friendly identifiers for selecting DMA hardware
 *          trigger sources.
 */
typedef enum {
    DMA_TRIG_I2C0_RX            =  0,
    DMA_TRIG_I2C0_TX            =  1,
    DMA_TRIG_I2C1_RX            =  2,
    DMA_TRIG_I2C1_TX            =  3,
    DMA_TRIG_I2CS_RX            =  4,
    DMA_TRIG_I2CS_TX            =  5,
    DMA_TRIG_SPIM_RX            =  6,
    DMA_TRIG_SPIM_TX            =  7,
    DMA_TRIG_SPI_RX             =  8,
    DMA_TRIG_SPI_TX             =  9,
    DMA_TRIG_UART0_RX           = 10,
    DMA_TRIG_UART0_TX           = 11,
    DMA_TRIG_UART1_RX           = 12,
    DMA_TRIG_UART1_TX           = 13,
    DMA_TRIG_I3C0_RX            = 14,
    DMA_TRIG_I3C0_TX            = 15,
    DMA_TRIG_I3C1_RX            = 16,
    DMA_TRIG_I3C1_TX            = 17,
    DMA_TRIG_SDW_AHB32_BURST    = 18,
    DMA_TRIG_SDW_AHB32          = 19,
    DMA_TRIG_I2S0               = 20,
    DMA_TRIG_I2S1               = 21,
    DMA_TRIG_UART2_RX           = 22,
    DMA_TRIG_UART2_TX           = 23,
    DMA_TRIG_LPSENSE_RDY0       = 24,
    DMA_TRIG_LPSENSE_RDY1       = 25,
    DMA_TRIG_LPSENSE_RDY2       = 26,
    DMA_TRIG_LPSENSE_RDY3       = 27,
    DMA_TRIG_AUDIO_THRS         = 28
} dma_trigger_in_sel_en;
/*******************************************************************************
*                             Macro Definitions
*******************************************************************************/
#define INIT_CODE							__attribute__( ( section( "init_code" ) ) )
#define ISR_CODE							__attribute__( ( section( "isr_code" ) ) )

#define REGISTERS_VERSION_NUM                       6P4

#define DMA0_S_BASE_ADDRESS                         MEMMAP_DMA0_BASE_ADDRESS
#define DMA0_S_END_ADDRESS                          MEMMAP_DMA0_END_ADDRESS

#define DMA0_NS_BASE_ADDRESS                        MEMMAP_DMA0_NS_BASE_ADDRESS
#define DMA0_NS_END_ADDRESS                         MEMMAP_DMA0_NS_END_ADDRESS

#define DMA0_BASE_ADDRESS                           DMA0_S_BASE_ADDRESS
#define DMA0_END_ADDRESS                            DMA0_S_END_ADDRESS
#define DMA1_S_BASE_ADDRESS                         MEMMAP_DMA1_BASE_ADDRESS
#define DMA1_S_END_ADDRESS                          MEMMAP_DMA1_END_ADDRESS
#define DMA1_NS_BASE_ADDRESS                        MEMMAP_DMA1_NS_BASE_ADDRESS
#define DMA1_NS_END_ADDRESS                         MEMMAP_DMA1_NS_END_ADDRESS
#define DMA1_BASE_ADDRESS                           DMA1_S_BASE_ADDRESS
#define DMA1_END_ADDRESS                            DMA1_S_END_ADDRESS

#define DMA0_NUM_CHANNELS                           8
#define DMA1_NUM_CHANNELS                           8

#define DMA0_COMBINED_IRQn                          41
#define DMA0_SEC_COMBINED_IRQn                      42
#define DMA0_SEC_VIOLATION_IRQn                     43
#define DMA1_COMBINED_IRQn                          74
#define DMA1_SEC_COMBINED_IRQn                      75
#define DMA1_SEC_VIOLATION_IRQn                     76

static const uint32_t DMA0_IRQ_LIST[] = {
    DMA0_CH0_IRQn, DMA0_CH1_IRQn, DMA0_CH2_IRQn, DMA0_CH3_IRQn,
    DMA0_CH4_IRQn, DMA0_CH5_IRQn, DMA0_CH6_IRQn, DMA0_CH7_IRQn
};

static const uint32_t DMA1_IRQ_LIST[] = {
    DMA1_CH0_IRQn, DMA1_CH1_IRQn, DMA1_CH2_IRQn, DMA1_CH3_IRQn,
    DMA1_CH4_IRQn, DMA1_CH5_IRQn, DMA1_CH6_IRQn, DMA1_CH7_IRQn
};

#define SOC_DMA_LIST                                            \
    DMA_CTX(DMA_0, DMA0_S_BASE_ADDRESS, DMA0_NS_BASE_ADDRESS,   \
            DMA0_NUM_CHANNELS, DMA0_IRQ_LIST)                   \
    DMA_CTX(DMA_1, DMA1_S_BASE_ADDRESS, DMA1_NS_BASE_ADDRESS,   \
            DMA1_NUM_CHANNELS, DMA1_IRQ_LIST)

/*******************************************************************************
*                            Function Prototypes
*******************************************************************************/
/*******************************************************************************
* Function Name: dma_soc_init
****************************************************************************//**
*
* Initialises and resets the hardware peripherals associated with the
* specified DMA instance.
*
* \param id
* DMA instance ID.
*
* \return
* void
*******************************************************************************/
void dma_soc_init(dma_instance_en id);

/*******************************************************************************
* Function Name: dma_soc_deinit
****************************************************************************//**
*
* Deinitialises and resets the hardware peripherals associated with the
* specified DMA instance.
*
* \param id
* DMA instance ID.
*
* \return
* void
*******************************************************************************/
void dma_soc_deinit(dma_instance_en id);

#endif /* CONFIG_MODULE_DMA_ENABLED */
#endif /* SR110_DEVICE_H */
