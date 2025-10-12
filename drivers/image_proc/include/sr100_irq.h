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

#ifndef __SR100_IRQ_H__
#define __SR100_IRQ_H__

typedef enum _IRQn_Type {
    NonMaskableInt_IRQn                = -14,  /* Non Maskable Interrupt */
    HardFault_IRQn                     = -13,  /* HardFault Interrupt */
    MemoryManagement_IRQn              = -12,  /* Memory Management Interrupt */
    BusFault_IRQn                      = -11,  /* Bus Fault Interrupt */
    UsageFault_IRQn                    = -10,  /* Usage Fault Interrupt */
    SecureFault_IRQn                   = -9,   /* Secure Fault Interrupt */
    SVCall_IRQn                        = -5,   /* SV Call Interrupt */
    DebugMonitor_IRQn                  = -4,   /* Debug Monitor Interrupt */
    PendSV_IRQn                        = -2,   /* Pend SV Interrupt */
    SysTick_IRQn                       = -1,   /* System Tick Interrupt */
    NONSEC_SYS_WATCHDOG_RESET_REQ_IRQn = 0,    /* Non-Secure Watchdog Reset
                                                * Request Interrupt
                                                */
    NONSEC_SYS_WATCHDOG_IRQn           = 1,    /* Non-Secure Watchdog Interrupt */
    SLOWCLK_TIMER_IRQn                 = 2,    /* SLOWCLK Timer Interrupt */
    SYS_TIMER0_IRQn                    = 3,    /* TIMER 0 Interrupt */
    SYS_TIMER1_IRQn                    = 4,    /* TIMER 1 Interrupt */
    SYS_TIMER2_IRQn                    = 5,    /* TIMER 2 Interrupt */
    /* Reserved                        = 6,       Reserved */
    /* Reserved                        = 7,       Reserved */
    /* Reserved                        = 8,       Reserved */
    MPC_IRQn                           = 9,    /* MPC Combined (Secure) Interrupt */
    PPC_IRQn                           = 10,   /* PPC Combined (Secure) Interrupt */
    MSC_IRQn                           = 11,   /* MSC Combined (Secure) Interrput */
    BRIDGE_ERROR_IRQn                  = 12,   /* Bridge Error Combined
                                                * (Secure) Interrupt
                                                */
    /* Reserved                        = 13,      Reserved */
    MGMT_PPU_IRQn                      = 14,   /* MGMT PPU */
    SYS_PPU_IRQn                       = 15,   /* SYS PPU */
    CPU0_PPU_IRQn                      = 16,   /* CPU0 PPU */
    /* Reserved                        = 17,      Reserved */
    /* Reserved                        = 18,      Reserved */
    /* Reserved                        = 19,      Reserved */
    /* Reserved                        = 20,      Reserved */
    /* Reserved                        = 21,      Reserved */
    /* Reserved                        = 22,      Reserved */
    /* Reserved                        = 23,      Reserved */
    /* Reserved                        = 24,      Reserved */
    /* Reserved                        = 25,      Reserved */
    DEBUG_PPU_IRQn                     = 26,   /* DEBUG PPU */
    SYS_TIMER3_IRQn                    = 27,   /* TIMER 3 AON Interrupt */
    CPU0_CTI_0_IRQn                    = 28,   /* CPU0 CTI IRQ 0 */
    CPU0_CTI_1_IRQn                    = 29,   /* CPU0 CTI IRQ 1 */
    /* Reserved                        = 30,      Reserved */
    /* Reserved                        = 31,      Reserved */
    System_Timestamp_Counter_IRQn      = 32,   /* System timestamp counter Interrupt */
    DMA0_CH0_IRQn                      = 33,   /* DMA350 channel 0 Interrupt */
    DMA0_CH1_IRQn                      = 34,   /* DMA350 channel 1 Interrupt */
    DMA0_CH2_IRQn                      = 35,   /* DMA350 channel 2 Interrupt */
    DMA0_CH3_IRQn                      = 36,   /* DMA350 channel 3 Interrupt */
    DMA0_CH4_IRQn                      = 37,   /* DMA350 channel 4 Interrupt */
    DMA0_CH5_IRQn                      = 38,   /* DMA350 channel 5 Interrupt */
    DMA0_CH6_IRQn                      = 39,   /* DMA350 channel 6 Interrupt */
    DMA0_CH7_IRQn                      = 40,   /* DMA350 channel 7 Interrupt */
    DMA0_COMB_NS_IRQn                  = 41,   /* DMA350 combined nonsecure Interrupt */
    DMA0_COMB_S_IRQn                   = 42,   /* DMA350 combined secure Interrupt */
    DMA0_SEC_VIOL_ERR_IRQn             = 43,   /* DMA350 secure viol error Interrupt */
	NPU_IRQn                           = 44,   
	IMAGE_PROC_DHUB0_IRQn              = 45,   
	IMAGE_PROC_DHUB1_IRQn              = 46,   
	IMAGE_PROC_DHUB2_IRQn              = 47,   
	PERIF_USB_IRQn                     = 48, 
	PERIF_XSPI_IRQn                    = 49, 
	PERIF_GPIO_0_IRQn                  = 50, 
	PERIF_GPIO_1_IRQn                  = 51, 
	PERIF_I2C_M0_IRQn                  = 52, 
	PERIF_I2C_M1_IRQn                  = 53, 
	PERIF_I2C_S_IRQn                   = 54, 
	PERIF_SPI_M_IRQn                   = 55, 
	PERIF_SPI_S_IRQn                   = 56, 
	PERIF_UART_0_IRQn                  = 57, 
	PERIF_UART_1_IRQn                  = 58, 
	PERIF_I3C_0_IRQn                   = 59, 
	PERIF_I3C_1_IRQn                   = 60, 
	PERIF_SDIO_0_IRQn                  = 61, 
	PERIF_SDIO_1_IRQn                  = 62, 
	OTP_IRQn                           = 63, 
	PVT_IRQn                           = 64, 
	PERIF_I2S_IRQn                     = 65, 
    IRQ_MAX_NUM                        = 96,
} IRQn_Type;

#endif  /* __SR100_IRQ_H__ */

