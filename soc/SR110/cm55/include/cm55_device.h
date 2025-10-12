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


#ifndef _CM55_DEVICE_H_
#define _CM55_DEVICE_H_                             /* Symbol preventing repeated inclusion */

#ifdef __cplusplus
extern "C" {
#endif


/* ----------------------------------------------------------------------------
   -- Interrupt vector numbers
   ---------------------------------------------------------------------------- */

/*!
 * @addtogroup Interrupt_vector_numbers Interrupt vector numbers
 * @{
 */

/** Interrupt Number Definitions */
#define NUMBER_OF_INT_VECTORS 125                 /* Number of interrupts in the Vector table */

typedef enum _IRQn_Type
{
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
    NONSEC_WATCHDOG_RESET_REQ_IRQn     = 0,    /* Non-Secure Watchdog Reset
                                                * Request Interrupt
                                                */
    NONSEC_WATCHDOG_IRQn               = 1,    /* Non-Secure Watchdog Interrupt */
    SLOWCLK_TIMER_IRQn                 = 2,    /* SLOWCLK Timer Interrupt */
    TIMER0_IRQn                        = 3,    /* TIMER 0 Interrupt */
    TIMER1_IRQn                        = 4,    /* TIMER 1 Interrupt */
    TIMER2_IRQn                        = 5,    /* TIMER 2 Interrupt */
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
    TIMER3_AON_IRQn                    = 27,   /* TIMER 3 AON Interrupt */
    CPU0_CTI_0_IRQn                    = 28,   /* CPU0 CTI IRQ 0 */
    CPU0_CTI_1_IRQn                    = 29,   /* CPU0 CTI IRQ 1 */
    /* Reserved                        = 30,      Reserved */
    /* Reserved                        = 31,      Reserved */
    System_Counter_IRQn                = 32,   /* System  counter Interrupt */
    DMA0_CHANNEL0_IRQn                 = 33,   /* DMA0 channel 0 Interrupt */
    DMA0_CHANNEL1_IRQn                 = 34,   /* DMA0 channel 1 Interrupt */
    DMA0_CHANNEL2_IRQn                 = 35,   /* DMA0 channel 2 Interrupt */
    DMA0_CHANNEL3_IRQn                 = 36,   /* DMA0 channel 3 Interrupt */
    DMA0_CHANNEL4_IRQn                 = 37,   /* DMA0 channel 4 Interrupt */
    DMA0_CHANNEL5_IRQn                 = 38,   /* DMA0 channel 5 Interrupt */
    DMA0_CHANNEL6_IRQn                 = 39,   /* DMA0 channel 6 Interrupt */
    DMA0_CHANNEL7_IRQn                 = 40,   /* DMA0 channel 7 Interrupt */
    DMA0_COMB_NOSEC_IRQn               = 41,   /* DMA0 comb NoSec Interrupt */
    DMA0_COMB_SEC_IRQn                 = 42,   /* DMA0 comb Sec Interrupt */
    DMA0_SEC_VIOL_ERR_IRQn             = 43,   /* DMA0 Sec viol err Interrupt */
    ETHOS_U55_IRQn                     = 44,   /* Ethos-U55 Interrupt */
    IMAGE_PROC_DHUB0_IRQn              = 45,   /* IMG PROC DHUB 0 Interrupt */
    IMAGE_PROC_DHUB1_IRQn              = 46,   /* IMG PROC DHUB 1 Interrupt */
    IMAGE_PROC_DHUB2_IRQn              = 47,   /* IMG PROC DHUB 2 Interrupt */
    PERIF_USB_IRQn                     = 48,   /* USB Interrupt */
    PERIF_XSPI_IRQn                    = 49,   /* xSPI Interrupt */
    PERIF_GPIO0_IRQn                   = 50,   /* GPIO0 Interrupt */
    PERIF_GPIO1_IRQn                   = 51,   /* GPIO1 Interrupt */
    PERIF_I2CM0_IRQn                   = 52,   /* I2CM0 Interrupt */
    PERIF_I2CM1_IRQn                   = 53,   /* I2CM1 Interrupt */
    PERIF_I2CS_IRQn                    = 54,   /* I2CS Interrupt */
    PERIF_SSI_SPIM_IRQn                = 55,   /* SPIM Interrupt */
    PERIF_SSI_SPIS_IRQn                = 56,   /* SPIS Interrupt */
    PERIF_UART0_IRQn                   = 57,   /* UART 0 Interrupt */
    PERIF_UART1_IRQn                   = 58,   /* UART 1 Interrupt */
    PERIF_I3C0_IRQn                    = 59,   /* I3C 0 Interrupt */
    PERIF_I3C1_IRQn                    = 60,   /* I3C 1 Interrupt */
    PERIF_SDIO0_IRQn                   = 61,   /* SDIO 0 Interrupt */
    PERIF_SDIO1_IRQn                   = 62,   /* SDIO 1 Interrupt */
    OTP_IRQn                           = 63,   /* OTP Interrupt */
    /* Reserved                        = 64,      Reserved */
    PERIF_I2S_IRQn                     = 65,   /* I2S Interrupt */

	DMA1_CHANNEL0_IRQn                 = 66,   /* DMA0 channel 0 Interrupt */
	DMA1_CHANNEL1_IRQn                 = 67,   /* DMA0 channel 1 Interrupt */
	DMA1_CHANNEL2_IRQn                 = 68,   /* DMA0 channel 2 Interrupt */
	DMA1_CHANNEL3_IRQn                 = 69,   /* DMA0 channel 3 Interrupt */
	DMA1_CHANNEL4_IRQn                 = 70,   /* DMA0 channel 4 Interrupt */
	DMA1_CHANNEL5_IRQn                 = 71,   /* DMA0 channel 5 Interrupt */
	DMA1_CHANNEL6_IRQn                 = 72,   /* DMA0 channel 6 Interrupt */
	DMA1_CHANNEL7_IRQn                 = 73,   /* DMA0 channel 7 Interrupt */
	DMA1_COMB_NOSEC_IRQn               = 74,   /* DMA0 comb NoSec Interrupt */
	DMA1_COMB_SEC_IRQn                 = 75,   /* DMA0 comb Sec Interrupt */
	DMA1_SEC_VIOL_ERR_IRQn             = 76,   /* DMA0 Sec viol err Interrupt */

	/* Reserved                        = 77:80   Reserved */
	LPP_UART2_IRQn					   = 81,   /* UART LP Interrupt */
	/* Reserved						   = 82:85   Reserved */
	IPC_M4_TRIGGER_0n				   = 86,   /* IPC Trigger number 0 */
	IPC_M4_TRIGGER_1n				   = 87,   /* IPC Trigger number 1 */
	IPC_M4_TRIGGER_2n				   = 88,   /* IPC Trigger number 2 */
	IPC_M4_TRIGGER_3n				   = 89,   /* IPC Trigger number 3 */
	IPC_M4_TRIGGER_4n				   = 90,   /* IPC Trigger number 4 */
	IPC_M4_TRIGGER_5n			       = 91,   /* IPC Trigger number 5 */
	IPC_M4_TRIGGER_6n			       = 92,   /* IPC Trigger number 6 */
	IPC_M4_TRIGGER_7		     	   = 93,   /* IPC Trigger number 7 */
	IPC_LX7_TRIGGER_0n				   = 94,   /* IPC Trigger number 8 */
	IPC_LX7_TRIGGER_1n				   = 95,   /* IPC Trigger number 9 */
	IPC_LX7_TRIGGER_2n			       = 96,   /* IPC Trigger number 10 */
	IPC_LX7_TRIGGER_3n				   = 97,   /* IPC Trigger number 11 */
	IPC_LX7_TRIGGER_4n				   = 98,   /* IPC Trigger number 12 */
	IPC_LX7_TRIGGER_5n			  	   = 99,   /* IPC Trigger number 13 */
	IPC_LX7_TRIGGER_6n			   	   = 100,  /* IPC Trigger number 14 */
	IPC_LX7_TRIGGER_7n			  	   = 101,  /* IPC Trigger number 15 */

	LPSENSE_frm_prcssing_done_IRQn     = 102,  /* LP Sense concluded processing the current Frame */
	LPSENSE_fmin1_frm_stored_IRQn      = 103,  /* FMin1 frame stored in memory */
	LPSENSE_amin_threshold_ind_IRQn    = 104,  /* There are at least BUFF_THRESHOLD unread samples in audio buffer  */
	LPSENSE_amin_block_rdy_IRQn 	   = 105,  /* Audio  interval passed */
	LPSENSE_imag_chng_dtct_IRQn 	   = 106,  /* A change in incoming images was detected */
	LPSENSE_voice_activity_IRQn	       = 107,  /* Voice activity detected */
	LPSENSE_csi_IRQn  			       = 108,  /* CSI IP interrupt signal */
	LPSENSE_c0_IRQn  				   = 109,  /* Various LP Sense Events */
	/* Reserved                        = 110:127   Reserved */
} IRQn_Type;


/* ========  Configuration of Core Peripherals  ================================== */
#define __CM55_REV                0x0100U   /* Core revision r1p0 */
#define __SAUREGION_PRESENT       1U        /* SAU regions present */
#define __MPU_PRESENT             1U        /* MPU present */
#define __VTOR_PRESENT            1U        /* VTOR present */
#define __NVIC_PRIO_BITS          3U        /* Number of Bits used for Priority Levels */
#define __Vendor_SysTickConfig    0U        /* Set to 1 if different SysTick Config is used */
#define __FPU_PRESENT             1U        /* FPU present */
#define __FPU_DP                  1U        /* double precision FPU */
#define __DSP_PRESENT             1U        /* DSP extension present */
#define __PMU_PRESENT             1U        /* PMU present */
#define __PMU_NUM_EVENTCNT        8U        /* Number of PMU event counters */
#define __ICACHE_PRESENT          1U        /* Instruction Cache present */
#define __DCACHE_PRESENT          1U        /* Data Cache present */


/* ======================  Start of section using anonymous unions  ============== */
#if   defined (__CC_ARM)
  #pragma push
  #pragma anon_unions
#elif defined (__ICCARM__)
  #pragma language=extended
#elif defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)
  #pragma clang diagnostic push
  #pragma clang diagnostic ignored "-Wc11-extensions"
  #pragma clang diagnostic ignored "-Wreserved-id-macro"
#elif defined (__GNUC__)
  /* anonymous unions are enabled by default */
#elif defined (__TMS470__)
  /* anonymous unions are enabled by default */
#elif defined (__TASKING__)
  #pragma warning 586
#elif defined (__CSMC__)
  /* anonymous unions are enabled by default */
#else
  #warning Not supported compiler type
#endif

#include "core_cm55.h"                 /* Processor and core peripherals */
#include "system_sr110_cm55.h"

/* =====================  End of section using anonymous unions  ================ */
#if   defined (__CC_ARM)
  #pragma pop
#elif defined (__ICCARM__)
  /* leave anonymous unions enabled */
#elif (__ARMCC_VERSION >= 6010050)
  #pragma clang diagnostic pop
#elif defined (__GNUC__)
  /* anonymous unions are enabled by default */
#elif defined (__TMS470__)
  /* anonymous unions are enabled by default */
#elif defined (__TASKING__)
  #pragma warning restore
#elif defined (__CSMC__)
  /* anonymous unions are enabled by default */
#else
  #warning Not supported compiler type
#endif

#ifdef __cplusplus
}
#endif

#endif /* _CM55_DEVICE_H_ */