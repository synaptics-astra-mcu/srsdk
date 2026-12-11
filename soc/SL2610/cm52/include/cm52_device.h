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

#ifndef _CM52_DEVICE_H_
#define _CM52_DEVICE_H_                             /* Symbol preventing repeated inclusion */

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
#define NUMBER_OF_INT_VECTORS 196                 /* Number of interrupts in the Vector table */

typedef enum _IRQn_Type
{
    /* Cortex-M52 Processor Exceptions Numbers */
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

    /* SL2610 Specific Interrupt Numbers */
    GPIO_WAKE_REQ_0_IRQn               = 0,
    GPIO_WAKE_REQ_1_IRQn               = 1,
    GPIO_WAKE_REQ_2_IRQn               = 2,
    GPIO_WAKE_REQ_3_IRQn               = 3,
    GPIO_WAKE_REQ_4_IRQn               = 4,
    WATCHDOG_SLWCLK_IRQn               = 5,
    WATCHDOG_SLWCLK_RST_IRQn           = 6,
    SLOWCLK_TIMER_IRQn                 = 7,
    CSYSPOWERUP_REQ_IRQn               = 8,
    DMA0_CHANNEL0_IRQn                 = 16,   /* DMA0 channel 0 Interrupt */
    DMA0_CHANNEL1_IRQn                 = 17,   /* DMA0 channel 1 Interrupt */
    DMA0_COMB_NOSEC_IRQn               = 18,   /* DMA0 Combined NoSec Interrupt */
    DMA0_COMB_SEC_IRQn                 = 19,   /* DMA0 Combined Sec Interrupt */
    DMA0_SEC_VIOL_ERR_IRQn             = 20,   /* DMA0 Sec viol err Interrupt */
    /* Reserved                        = 21,      Reserved */
    TIMER0_IRQn                        = 22,   /* TIMER 0 Interrupt */
    TIMER1_IRQn                        = 23,   /* TIMER 1 Interrupt */
    TIMER2_IRQn                        = 24,   /* TIMER 2 Interrupt */
    TIMER3_IRQn                        = 25,   /* TIMER 3 Interrupt */
    TIMER4_IRQn                        = 26,   /* TIMER 4 Interrupt */
    WATCHDOG0_IRQn                     = 27,   /* WatchDog 0 Interrupt */
    WATCHDOG0_RST_IRQn                 = 28,   /* WatchDog 0 reset Interrupt*/
    WATCHDOG1_IRQn                     = 29,   /* WatchDog 1 Interrupt */
    WATCHDOG1_RST_IRQn                 = 30,   /* WatchDog 1 reset Interrupt*/
    WATCHDOG2_IRQn                     = 31,   /* WatchDog 2 Interrupt */
    WATCHDOG2_RST_IRQn                 = 32,   /* WatchDog 2 reset Interrupt*/
    DMA1_CHANNEL0_IRQn                 = 33,   /* DMA1 channel 0 Interrupt */
    DMA1_CHANNEL1_IRQn                 = 34,   /* DMA1 channel 1 Interrupt */
    DMA1_CHANNEL2_IRQn                 = 35,   /* DMA1 channel 2 Interrupt */
    DMA1_CHANNEL3_IRQn                 = 36,   /* DMA1 channel 3 Interrupt */
    DMA1_CHANNEL4_IRQn                 = 37,   /* DMA1 channel 4 Interrupt */
    DMA1_CHANNEL5_IRQn                 = 38,   /* DMA1 channel 5 Interrupt */
    DMA1_CHANNEL6_IRQn                 = 39,   /* DMA1 channel 6 Interrupt */
    DMA1_CHANNEL7_IRQn                 = 40,   /* DMA1 channel 7 Interrupt */
    DMA1_CHANNEL8_IRQn                 = 41,   /* DMA1 channel 8 Interrupt */
    DMA1_CHANNEL9_IRQn                 = 42,   /* DMA1 channel 9 Interrupt */
    DMA1_CHANNEL10_IRQn                = 43,   /* DMA1 channel 10 Interrupt */
    DMA1_CHANNEL11_IRQn                = 44,   /* DMA1 channel 11 Interrupt */
    DMA1_CHANNEL12_IRQn                = 45,   /* DMA1 channel 12 Interrupt */
    DMA1_CHANNEL13_IRQn                = 46,   /* DMA1 channel 13 Interrupt */
    DMA1_CHANNEL14_IRQn                = 47,   /* DMA1 channel 14 Interrupt */
    DMA1_CHANNEL15_IRQn                = 48,   /* DMA1 channel 15 Interrupt */
    DMA1_CHANNEL16_IRQn                = 49,   /* DMA1 channel 16 Interrupt */
    DMA1_CHANNEL17_IRQn                = 50,   /* DMA1 channel 17 Interrupt */
    DMA1_CHANNEL18_IRQn                = 51,   /* DMA1 channel 18 Interrupt */
    DMA1_CHANNEL19_IRQn                = 52,   /* DMA1 channel 19 Interrupt */
    DMA1_CHANNEL20_IRQn                = 53,   /* DMA1 channel 20 Interrupt */
    DMA1_CHANNEL21_IRQn                = 54,   /* DMA1 channel 21 Interrupt */
    DMA1_CHANNEL22_IRQn                = 55,   /* DMA1 channel 22 Interrupt */
    DMA1_CHANNEL23_IRQn                = 56,   /* DMA1 channel 23 Interrupt */
    DMA1_CHANNEL24_IRQn                = 57,   /* DMA1 channel 24 Interrupt */
    DMA1_CHANNEL25_IRQn                = 58,   /* DMA1 channel 25 Interrupt */
    DMA1_CHANNEL26_IRQn                = 59,   /* DMA1 channel 26 Interrupt */
    DMA1_CHANNEL27_IRQn                = 60,   /* DMA1 channel 27 Interrupt */
    DMA1_CHANNEL28_IRQn                = 61,   /* DMA1 channel 28 Interrupt */
    DMA1_CHANNEL29_IRQn                = 62,   /* DMA1 channel 29 Interrupt */
    DMA1_CHANNEL30_IRQn                = 63,   /* DMA1 channel 30 Interrupt */
    DMA1_CHANNEL31_IRQn                = 64,   /* DMA1 channel 31 Interrupt */
    DMA1_COMB_NOSEC_IRQn               = 65,   /* DMA1 Combined NoSec Interrupt */
    DMA1_COMB_SEC_IRQn                 = 66,   /* DMA1 Combined Sec Interrupt */
    DMA1_SEC_VIOL_ERR_IRQn             = 67,   /* DMA1 Sec viol err Interrupt */
    FC_INTR0_IRQn                      = 68,   /* FC interrupt 0 */
    FC_INTR1_IRQn                      = 69,   /* FC interrupt 1 */
    FC_INTR2_IRQn                      = 70,   /* FC interrupt 2 */
    FC_INTR3_IRQn                      = 71,   /* FC interrupt 3 */
    FC_INTR4_IRQn                      = 72,   /* FC interrupt 4 */
    FC_INTR5_IRQn                      = 73,   /* FC interrupt 5 */
    FC_INTR6_IRQn                      = 74,   /* FC interrupt 6 */
    FC_INTR7_IRQn                      = 75,   /* FC interrupt 7 */
    FC_INTR8_IRQn                      = 76,   /* FC interrupt 8 */
    FC_INTR9_IRQn                      = 77,   /* FC interrupt 9 */
    FC_INTR10_IRQn                     = 78,   /* FC interrupt 10 */
    FC_INTR11_IRQn                     = 79,   /* FC interrupt 11 */
    FC_INTR12_IRQn                     = 80,   /* FC interrupt 12 */
    FC_INTR13_IRQn                     = 81,   /* FC interrupt 13 */
    FC_INTR14_IRQn                     = 82,   /* FC interrupt 14 */
    FC_INTR15_IRQn                     = 83,   /* FC interrupt 15 */
    PERIF_I3C_IRQn                     = 84,   /* I3C Interrupt */
    PERIF_UART0_IRQn                   = 85,   /* UART 0 Interrupt */
    PERIF_UART1_IRQn                   = 86,   /* UART 1 Interrupt */
    PERIF_UART2_IRQn                   = 87,   /* UART 2 Interrupt */
    PERIF_UART3_IRQn                   = 88,   /* UART 3 Interrupt */
    PERIF_SPI_M_IRQn                   = 89,   /* SPI_M Interrupt */
    PERIF_I2C0_IRQn                    = 90,   /* I2C0 Interrupt */
    PERIF_I2C1_IRQn                    = 91,   /* I2C1 Interrupt */
    PERIF_GPIO0_IRQn                   = 92,   /* GPIO0 Interrupt */
    PERIF_GPIO1_IRQn                   = 93,   /* GPIO1 Interrupt */
    PERIF_GPIO2_IRQn                   = 94,   /* GPIO2 Interrupt */
    PERIF_GPIO3_IRQn                   = 95,   /* GPIO3 Interrupt */
    PDM_DMIC0_IRQn                     = 96,   /* PDM DMIC 0 Interrupt */
    PERIF_SPI_S_IRQn                   = 97,   /* SPI_S Interrupt */
    PERIF_ADC_IRQn                     = 98,   /* SAR ADC Interrupt - verify IRQ number from SL2610 TRM */
    PERIF_XSPI_IRQn                    = 99,   /* xSPI Interrupt */
    PERIF_CAN0_IRQn                    = 100,  /* CAN0 Interrupt */
    PERIF_CAN1_IRQn                    = 101,  /* CAN1 Interrupt */
    PERIF_PWM0_IRQn                    = 102,  /* PWM0 Interrupt */
    PERIF_PWM1_IRQn                    = 103,  /* PWM1 Interrupt */
    PERIF_PWM2_IRQn                    = 104,  /* PWM2 Interrupt */
    PERIF_PWM3_IRQn                    = 105,  /* PWM3 Interrupt */
    PERIF_PWM4_IRQn                    = 106,  /* PWM4 Interrupt */
    PERIF_PWM5_IRQn                    = 107,  /* PWM5 Interrupt */
    PERIF_PWM6_IRQn                    = 108,  /* PWM6 Interrupt */
    PERIF_PWM7_IRQn                    = 109,  /* PWM7 Interrupt */
    PERIF_PWM8_IRQn                    = 110,  /* PWM8 Interrupt */
    PERIF_PWM9_IRQn                    = 111,  /* PWM9 Interrupt */
    PERIF_PWM10_IRQn                   = 112,  /* PWM10 Interrupt */
    PERIF_PWM11_IRQn                   = 113,  /* PWM11 Interrupt */
    PERIF_PWM12_IRQn                   = 114,  /* PWM12 Interrupt */
    PERIF_PWM13_IRQn                   = 115,  /* PWM13 Interrupt */
    PERIF_PWM14_IRQn                   = 116,  /* PWM14 Interrupt */
    /* Reserved                        = 117-120, Reserved */
    PERIF_PPC_IRQn                     = 121,  /* PPC Interrupt */
    /* Reserved                        = 122-163, Reserved */
    SOC2MCU_USB0_IRQn                  = 164,
    SOC2MCU_USB0_HIRD_VLD_IRQn         = 165,
    SOC2MCU_USB0_SUSPEND_IRQn          = 166,
    SOC2MCU_USB1_IRQn                  = 167,
    SOC2MCU_USB1_HIRD_VLD_IRQn         = 168,
    SOC2MCU_USB1_SUSPEND_IRQn          = 169,
    SOC2MCU_EMMC_IRQn                  = 170,
    SOC2MCU_EMMC_WAKEUP_IRQn           = 171,
    /* Reserved                        = 172-177,   Reserved */
    PERIF_IPC_IRQ_LOCK                 = 178,   /* IPC LOCK Interrupt */
    PERIF_IPC_IRQ_MB0                  = 179,   /* IPC MB Interrupt */
    PERIF_IPC_IRQ_MB1                  = 180,   /* IPC MB Interrupt */
    PERIF_IPC_IRQ_MB2                  = 181,   /* IPC MB Interrupt */
    PERIF_IPC_IRQ_MB3                  = 182,   /* IPC MB Interrupt */
    PERIF_DHUB_AVIO0_0                 = 188,
    PERIF_DHUB_AVIO1_0                 = 189,
    PERIF_DHUB_AVIO1_1                 = 190,
    PERIF_DHUB_AVIO2_0                 = 191,
    PERIF_DHUB_AVIO2_1                 = 192,
    /* Reserved                        = 193-195,   Reserved */
    MAX_IRQn                           = 196,

} IRQn_Type;

#define IRQ_NUMBER_OF_INTERRUPTS_ENTRIES (MAX_IRQn)

/* ========  Configuration of Core Peripherals  ================================== */
#define __CM52_REV                0x0100U   /* Core revision r1p0 */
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

#include "core_cm52.h"                 /* Processor and core peripherals */
#include "system_sl2610_cm52.h"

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

#endif /* _CM52_DEVICE_H_ */