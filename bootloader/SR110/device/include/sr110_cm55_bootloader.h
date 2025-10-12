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

#ifndef SR110_BOOTLOADER_H_
#define SR110_BOOTLOADER_H_                             /**< Symbol preventing repeated inclusion */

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


	DMA1_CHANNEL0_IRQn                 = 66,   /* DMA1 channel 0 Interrupt */
	DMA1_CHANNEL1_IRQn                 = 67,   /* DMA1 channel 1 Interrupt */
	DMA1_CHANNEL2_IRQn                 = 68,   /* DMA1 channel 2 Interrupt */
	DMA1_CHANNEL3_IRQn                 = 69,   /* DMA1 channel 3 Interrupt */
	DMA1_CHANNEL4_IRQn                 = 70,   /* DMA1 channel 4 Interrupt */
	DMA1_CHANNEL5_IRQn                 = 71,   /* DMA1 channel 5 Interrupt */
	DMA1_CHANNEL6_IRQn                 = 72,   /* DMA1 channel 6 Interrupt */
	DMA1_CHANNEL7_IRQn                 = 73,   /* DMA1 channel 7 Interrupt */
	DMA1_COMB_NOSEC_IRQn               = 74,   /* DMA1 comb NoSec Interrupt */
	DMA1_COMB_SEC_IRQn                 = 75,   /* DMA1 comb Sec Interrupt */
	DMA1_SEC_VIOL_ERR_IRQn             = 76,   /* DMA1 Sec viol err Interrupt */

    /* Reserved                        = 66:130   Reserved */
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
#include "system_sr110_cm55_bootloader.h"

/* Peripheral memory map */
#define REGISTERS_VERSION_NUM                                                       6P4

#define MEMMAP_ITCM_NS_BASE_ADDRESS                                                 0x00000000
#define MEMMAP_ITCM_NS_END_ADDRESS                                                  0x0001FFFF
#define MEMMAP_ROM_NS_BASE_ADDRESS                                                  0x01000000
#define MEMMAP_ROM_NS_END_ADDRESS                                                   0x0100FFFF
#define MEMMAP_ITCM_BASE_ADDRESS                                                    0x10000000
#define MEMMAP_ITCM_END_ADDRESS                                                     0x1001FFFF
#define MEMMAP_ROM_BASE_ADDRESS                                                     0x11000000
#define MEMMAP_ROM_END_ADDRESS                                                      0x1100FFFF
#define MEMMAP_DTCM_NS_BASE_ADDRESS                                                 0x20000000
#define MEMMAP_DTCM_NS_END_ADDRESS                                                  0x2001FFFF
#define MEMMAP_VM0_NS_BASE_ADDRESS                                                  0x23E80000
#define MEMMAP_VM0_NS_END_ADDRESS                                                   0x23EFFFFF
#define MEMMAP_VM1_NS_BASE_ADDRESS                                                  0x23F00000
#define MEMMAP_VM1_NS_END_ADDRESS                                                   0x23FFFFFF
#define MEMMAP_LP_MEMA_NS_BASE_ADDRESS                                              0x24000000
#define MEMMAP_LP_MEMA_NS_END_ADDRESS                                               0x240FFFFF
#define MEMMAP_LP_MEMB_NS_BASE_ADDRESS                                              0x24100000
#define MEMMAP_LP_MEMB_NS_END_ADDRESS                                               0x2416FFFF
#define MEMMAP_XSPI_XIP_NS_BASE_ADDRESS                                             0x2C000000
#define MEMMAP_XSPI_XIP_NS_END_ADDRESS                                              0x2FFFFFFF
#define MEMMAP_DTCM_BASE_ADDRESS                                                    0x30000000
#define MEMMAP_DTCM_END_ADDRESS                                                     0x3001FFFF
#define MEMMAP_VM0_BASE_ADDRESS                                                     0x33E80000
#define MEMMAP_VM0_END_ADDRESS                                                      0x33EFFFFF
#define MEMMAP_VM1_BASE_ADDRESS                                                     0x33F00000
#define MEMMAP_VM1_END_ADDRESS                                                      0x33FFFFFF
#define MEMMAP_LP_MEMA_BASE_ADDRESS                                                 0x34000000
#define MEMMAP_LP_MEMA_END_ADDRESS                                                  0x340FFFFF
#define MEMMAP_LP_MEMB_BASE_ADDRESS                                                 0x34100000
#define MEMMAP_LP_MEMB_END_ADDRESS                                                  0x3416FFFF
#define MEMMAP_XSPI_XIP_BASE_ADDRESS                                                0x3C000000
#define MEMMAP_XSPI_XIP_END_ADDRESS                                                 0x3FFFFFFF
#define MEMMAP_CPU0_PWRCTRL_NS_BASE_ADDRESS                                         0x40012000
#define MEMMAP_CPU0_PWRCTRL_NS_END_ADDRESS                                          0x40012FFF
#define MEMMAP_CPU0_IDENTITY_NS_BASE_ADDRESS                                        0x4001F000
#define MEMMAP_CPU0_IDENTITY_NS_END_ADDRESS                                         0x4001FFFF
#define MEMMAP_NSACFG_BASE_ADDRESS                                                  0x40080000
#define MEMMAP_NSACFG_END_ADDRESS                                                   0x40080FFF
#define MEMMAP_USB_CTRL_NS_BASE_ADDRESS                                             0x40100000
#define MEMMAP_USB_CTRL_NS_END_ADDRESS                                              0x4010AFFF
#define MEMMAP_USB_PHY_NS_BASE_ADDRESS                                              0x4010B000
#define MEMMAP_USB_PHY_NS_END_ADDRESS                                               0x4010BFFF
#define MEMMAP_SDIO0_NS_BASE_ADDRESS                                                0x40110000
#define MEMMAP_SDIO0_NS_END_ADDRESS                                                 0x40110FFF
#define MEMMAP_SDIO1_NS_BASE_ADDRESS                                                0x40111000
#define MEMMAP_SDIO1_NS_END_ADDRESS                                                 0x40111FFF
#define MEMMAP_BCM_NS_BASE_ADDRESS                                                  0x40112000
#define MEMMAP_BCM_NS_END_ADDRESS                                                   0x40112FFF
#define MEMMAP_IMG_DHUB_NS_BASE_ADDRESS                                             0x40200000
#define MEMMAP_IMG_DHUB_NS_END_ADDRESS                                              0x40203FFF
#define MEMMAP_IMG_BCM_NS_BASE_ADDRESS                                              0x40210000
#define MEMMAP_IMG_BCM_NS_END_ADDRESS                                               0x402101FF
#define MEMMAP_IMG_PIPE_NS_BASE_ADDRESS                                             0x40210400
#define MEMMAP_IMG_PIPE_NS_END_ADDRESS                                              0x402105FF
#define MEMMAP_IMG_GBL_NS_BASE_ADDRESS                                              0x40210800
#define MEMMAP_IMG_GBL_NS_END_ADDRESS                                               0x4021087F
#define MEMMAP_CSI2_DEV_WRAP_NS_BASE_ADDRESS                                        0x40220000
#define MEMMAP_CSI2_DEV_WRAP_NS_END_ADDRESS                                         0x40227FFF
#define MEMMAP_CSI2_DEV_NS_BASE_ADDRESS                                             0x40220000
#define MEMMAP_CSI2_DEV_NS_END_ADDRESS                                              0x40227FFF
#define MEMMAP_CSI2_HOST0_WRAP_NS_BASE_ADDRESS                                      0x40228000
#define MEMMAP_CSI2_HOST0_WRAP_NS_END_ADDRESS                                       0x4022FFFF
#define MEMMAP_CSI2_HOST0_NS_BASE_ADDRESS                                           0x40228000
#define MEMMAP_CSI2_HOST0_NS_END_ADDRESS                                            0x4022FFFF
#define MEMMAP_CSI2_HOST1_WRAP_NS_BASE_ADDRESS                                      0x40230000
#define MEMMAP_CSI2_HOST1_WRAP_NS_END_ADDRESS                                       0x40237FFF
#define MEMMAP_CSI2_HOST1_NS_BASE_ADDRESS                                           0x40230000
#define MEMMAP_CSI2_HOST1_NS_END_ADDRESS                                            0x40237FFF
#define MEMMAP_SOC_NS_BASE_ADDRESS                                                  0x40302000
#define MEMMAP_SOC_NS_END_ADDRESS                                                   0x40302FFF
#define MEMMAP_ROM_MPC_NS_BASE_ADDRESS                                              0x40304000
#define MEMMAP_ROM_MPC_NS_END_ADDRESS                                               0x40304FFF
#define MEMMAP_XSPI_MPC_NS_BASE_ADDRESS                                             0x40305000
#define MEMMAP_XSPI_MPC_NS_END_ADDRESS                                              0x40305FFF
#define MEMMAP_GPIO0_NS_BASE_ADDRESS                                                0x40306000
#define MEMMAP_GPIO0_NS_END_ADDRESS                                                 0x40306FFF
#define MEMMAP_GPIO1_NS_BASE_ADDRESS                                                0x40307000
#define MEMMAP_GPIO1_NS_END_ADDRESS                                                 0x40307FFF
#define MEMMAP_I2CM0_NS_BASE_ADDRESS                                                0x40312000
#define MEMMAP_I2CM0_NS_END_ADDRESS                                                 0x40312FFF
#define MEMMAP_I2CM1_NS_BASE_ADDRESS                                                0x40313000
#define MEMMAP_I2CM1_NS_END_ADDRESS                                                 0x40313FFF
#define MEMMAP_I2CS_NS_BASE_ADDRESS                                                 0x40314000
#define MEMMAP_I2CS_NS_END_ADDRESS                                                  0x40314FFF
#define MEMMAP_SPIM_NS_BASE_ADDRESS                                                 0x40315000
#define MEMMAP_SPIM_NS_END_ADDRESS                                                  0x40315FFF
#define MEMMAP_SPIS_NS_BASE_ADDRESS                                                 0x40316000
#define MEMMAP_SPIS_NS_END_ADDRESS                                                  0x40316FFF
#define MEMMAP_UART0_NS_BASE_ADDRESS                                                0x40317000
#define MEMMAP_UART0_NS_END_ADDRESS                                                 0x40317FFF
#define MEMMAP_UART1_NS_BASE_ADDRESS                                                0x40318000
#define MEMMAP_UART1_NS_END_ADDRESS                                                 0x40318FFF
#define MEMMAP_I3C0_NS_BASE_ADDRESS                                                 0x40319000
#define MEMMAP_I3C0_NS_END_ADDRESS                                                  0x40319FFF
#define MEMMAP_I3C1_NS_BASE_ADDRESS                                                 0x4031A000
#define MEMMAP_I3C1_NS_END_ADDRESS                                                  0x4031AFFF
#define MEMMAP_XSPI_PHY_NS_BASE_ADDRESS                                             0x4031B000
#define MEMMAP_XSPI_PHY_NS_END_ADDRESS                                              0x4031DFFF
#define MEMMAP_XSPI_CTRL_NS_BASE_ADDRESS                                            0x4031B000
#define MEMMAP_XSPI_CTRL_NS_END_ADDRESS                                             0x4031CFFF
#define MEMMAP_I2S_NS_BASE_ADDRESS                                                  0x4031E000
#define MEMMAP_I2S_NS_END_ADDRESS                                                   0x4031EFFF
#define MEMMAP_SWIRE_USER_NS_BASE_ADDRESS                                           0x4031F000
#define MEMMAP_SWIRE_USER_NS_END_ADDRESS                                            0x4031FFFF
#define MEMMAP_SWIRE_IP_NS_BASE_ADDRESS                                             0x4031F000
#define MEMMAP_SWIRE_IP_NS_END_ADDRESS                                              0x4031FFFF
#define MEMMAP_NPU_NS_BASE_ADDRESS                                                  0x40320000
#define MEMMAP_NPU_NS_END_ADDRESS                                                   0x40320FFF
#define MEMMAP_DMA0_NS_BASE_ADDRESS                                                 0x40322000
#define MEMMAP_DMA0_NS_END_ADDRESS                                                  0x40323FFF
#define MEMMAP_DMA1_NS_BASE_ADDRESS                                                 0x40324000
#define MEMMAP_DMA1_NS_END_ADDRESS                                                  0x40325FFF
#define MEMMAP_GLOBAL_NS_BASE_ADDRESS                                               0x40330000
#define MEMMAP_GLOBAL_NS_END_ADDRESS                                                0x4033FFFF
#define MEMMAP_PVT_NS_BASE_ADDRESS                                                  0x40340000
#define MEMMAP_PVT_NS_END_ADDRESS                                                   0x40340FFF
#define MEMMAP_AON_MAIN_NS_BASE_ADDRESS                                             0x40350000
#define MEMMAP_AON_MAIN_NS_END_ADDRESS                                              0x403507FF
#define MEMMAP_AON_I2C_NS_BASE_ADDRESS                                              0x40350800
#define MEMMAP_AON_I2C_NS_END_ADDRESS                                               0x40350BFF
#define MEMMAP_AON_POR_NS_BASE_ADDRESS                                              0x40350C00
#define MEMMAP_AON_POR_NS_END_ADDRESS                                               0x40350FFF
#define MEMMAP_AON_MEM_NS_BASE_ADDRESS                                              0x40352000
#define MEMMAP_AON_MEM_NS_END_ADDRESS                                               0x40355FFF
#define MEMMAP_TIMER0_NS_BASE_ADDRESS                                               0x48000000
#define MEMMAP_TIMER0_NS_END_ADDRESS                                                0x48000FFF
#define MEMMAP_TIMER1_NS_BASE_ADDRESS                                               0x48001000
#define MEMMAP_TIMER1_NS_END_ADDRESS                                                0x48001FFF
#define MEMMAP_TIMER2_NS_BASE_ADDRESS                                               0x48002000
#define MEMMAP_TIMER2_NS_END_ADDRESS                                                0x48002FFF
#define MEMMAP_TIMER3_NS_BASE_ADDRESS                                               0x48003000
#define MEMMAP_TIMER3_NS_END_ADDRESS                                                0x48003FFF
#define MEMMAP_SYSINFO_NS_BASE_ADDRESS                                              0x48020000
#define MEMMAP_SYSINFO_NS_END_ADDRESS                                               0x48020FFF
#define MEMMAP_TIMER_SLOWCLK_NS_BASE_ADDRESS                                        0x4802F000
#define MEMMAP_TIMER_SLOWCLK_NS_END_ADDRESS                                         0x4802FFFF
#define MEMMAP_NSWDCTRL_BASE_ADDRESS                                                0x48040000
#define MEMMAP_NSWDCTRL_END_ADDRESS                                                 0x48040FFF
#define MEMMAP_NSWDREF_BASE_ADDRESS                                                 0x48041000
#define MEMMAP_NSWDREF_END_ADDRESS                                                  0x48041FFF
#define MEMMAP_SYSCOUNT_STAT_NS_BASE_ADDRESS                                        0x48101000
#define MEMMAP_SYSCOUNT_STAT_NS_END_ADDRESS                                         0x48101FFF
#define MEMMAP_CPU0_SECCTRL_BASE_ADDRESS                                            0x50011000
#define MEMMAP_CPU0_SECCTRL_END_ADDRESS                                             0x50011FFF
#define MEMMAP_CPU0_PWRCTRL_BASE_ADDRESS                                            0x50012000
#define MEMMAP_CPU0_PWRCTRL_END_ADDRESS                                             0x50012FFF
#define MEMMAP_CPU0_IDENTITY_BASE_ADDRESS                                           0x5001F000
#define MEMMAP_CPU0_IDENTITY_END_ADDRESS                                            0x5001FFFF
#define MEMMAP_SACFG_BASE_ADDRESS                                                   0x50080000
#define MEMMAP_SACFG_END_ADDRESS                                                    0x50080FFF
#define MEMMAP_VM0_MPC_BASE_ADDRESS                                                 0x50083000
#define MEMMAP_VM0_MPC_END_ADDRESS                                                  0x50083FFF
#define MEMMAP_VM1_MPC_BASE_ADDRESS                                                 0x50084000
#define MEMMAP_VM1_MPC_END_ADDRESS                                                  0x50084FFF
#define MEMMAP_USB_CTRL_BASE_ADDRESS                                                0x50100000
#define MEMMAP_USB_CTRL_END_ADDRESS                                                 0x5010AFFF
#define MEMMAP_USB_PHY_BASE_ADDRESS                                                 0x5010B000
#define MEMMAP_USB_PHY_END_ADDRESS                                                  0x5010BFFF
#define MEMMAP_SDIO0_BASE_ADDRESS                                                   0x50110000
#define MEMMAP_SDIO0_END_ADDRESS                                                    0x50110FFF
#define MEMMAP_SDIO1_BASE_ADDRESS                                                   0x50111000
#define MEMMAP_SDIO1_END_ADDRESS                                                    0x50111FFF
#define MEMMAP_BCM_BASE_ADDRESS                                                     0x50112000
#define MEMMAP_BCM_END_ADDRESS                                                      0x50112FFF
#define MEMMAP_IMG_DHUB_BASE_ADDRESS                                                0x50200000
#define MEMMAP_IMG_DHUB_END_ADDRESS                                                 0x50203FFF
#define MEMMAP_IMG_BCM_BASE_ADDRESS                                                 0x50210000
#define MEMMAP_IMG_BCM_END_ADDRESS                                                  0x502101FF
#define MEMMAP_IMG_PIPE_BASE_ADDRESS                                                0x50210400
#define MEMMAP_IMG_PIPE_END_ADDRESS                                                 0x502105FF
#define MEMMAP_IMG_GBL_BASE_ADDRESS                                                 0x50210800
#define MEMMAP_IMG_GBL_END_ADDRESS                                                  0x5021087F
#define MEMMAP_CSI2_DEV_WRAP_BASE_ADDRESS                                           0x50220000
#define MEMMAP_CSI2_DEV_WRAP_END_ADDRESS                                            0x50227FFF
#define MEMMAP_CSI2_DEV_BASE_ADDRESS                                                0x50220000
#define MEMMAP_CSI2_DEV_END_ADDRESS                                                 0x50227FFF
#define MEMMAP_CSI2_HOST0_BASE_ADDRESS                                              0x50228000
#define MEMMAP_CSI2_HOST0_END_ADDRESS                                               0x5022FFFF
#define MEMMAP_CSI2_HOST0_WRAP_BASE_ADDRESS                                         0x50228000
#define MEMMAP_CSI2_HOST0_WRAP_END_ADDRESS                                          0x5022FFFF
#define MEMMAP_CSI2_HOST1_WRAP_BASE_ADDRESS                                         0x50230000
#define MEMMAP_CSI2_HOST1_WRAP_END_ADDRESS                                          0x50237FFF
#define MEMMAP_CSI2_HOST1_BASE_ADDRESS                                              0x50230000
#define MEMMAP_CSI2_HOST1_END_ADDRESS                                               0x50237FFF
#define MEMMAP_SOC_BASE_ADDRESS                                                     0x50302000
#define MEMMAP_SOC_END_ADDRESS                                                      0x50302FFF
#define MEMMAP_ROM_MPC_BASE_ADDRESS                                                 0x50304000
#define MEMMAP_ROM_MPC_END_ADDRESS                                                  0x50304FFF
#define MEMMAP_XSPI_MPC_BASE_ADDRESS                                                0x50305000
#define MEMMAP_XSPI_MPC_END_ADDRESS                                                 0x50305FFF
#define MEMMAP_GPIO0_BASE_ADDRESS                                                   0x50306000
#define MEMMAP_GPIO0_END_ADDRESS                                                    0x50306FFF
#define MEMMAP_GPIO1_BASE_ADDRESS                                                   0x50307000
#define MEMMAP_GPIO1_END_ADDRESS                                                    0x50307FFF
#define MEMMAP_I2CM0_BASE_ADDRESS                                                   0x50312000
#define MEMMAP_I2CM0_END_ADDRESS                                                    0x50312FFF
#define MEMMAP_I2CM1_BASE_ADDRESS                                                   0x50313000
#define MEMMAP_I2CM1_END_ADDRESS                                                    0x50313FFF
#define MEMMAP_I2CS_BASE_ADDRESS                                                    0x50314000
#define MEMMAP_I2CS_END_ADDRESS                                                     0x50314FFF
#define MEMMAP_SPIM_BASE_ADDRESS                                                    0x50315000
#define MEMMAP_SPIM_END_ADDRESS                                                     0x50315FFF
#define MEMMAP_SPIS_BASE_ADDRESS                                                    0x50316000
#define MEMMAP_SPIS_END_ADDRESS                                                     0x50316FFF
#define MEMMAP_UART0_BASE_ADDRESS                                                   0x50317000
#define MEMMAP_UART0_END_ADDRESS                                                    0x50317FFF
#define MEMMAP_UART1_BASE_ADDRESS                                                   0x50318000
#define MEMMAP_UART1_END_ADDRESS                                                    0x50318FFF
#define MEMMAP_I3C0_BASE_ADDRESS                                                    0x50319000
#define MEMMAP_I3C0_END_ADDRESS                                                     0x50319FFF
#define MEMMAP_I3C1_BASE_ADDRESS                                                    0x5031A000
#define MEMMAP_I3C1_END_ADDRESS                                                     0x5031AFFF
#define MEMMAP_XSPI_CTRL_BASE_ADDRESS                                               0x5031B000
#define MEMMAP_XSPI_CTRL_END_ADDRESS                                                0x5031BFFF
#define MEMMAP_XSPI_PHY_BASE_ADDRESS                                                0x5031B000
#define MEMMAP_XSPI_PHY_END_ADDRESS                                                 0x5031DFFF
#define MEMMAP_I2S_BASE_ADDRESS                                                     0x5031E000
#define MEMMAP_I2S_END_ADDRESS                                                      0x5031EFFF
#define MEMMAP_SWIRE_IP_BASE_ADDRESS                                                0x5031F000
#define MEMMAP_SWIRE_IP_END_ADDRESS                                                 0x5031FFFF
#define MEMMAP_SWIRE_USER_BASE_ADDRESS                                              0x5031F000
#define MEMMAP_SWIRE_USER_END_ADDRESS                                               0x5031FFFF
#define MEMMAP_NPU_BASE_ADDRESS                                                     0x50320000
#define MEMMAP_NPU_END_ADDRESS                                                      0x50320FFF
#define MEMMAP_DMA0_BASE_ADDRESS                                                    0x50322000
#define MEMMAP_DMA0_END_ADDRESS                                                     0x50323FFF
#define MEMMAP_DMA1_BASE_ADDRESS                                                    0x50324000
#define MEMMAP_DMA1_END_ADDRESS                                                     0x50325FFF
#define MEMMAP_GLOBAL_BASE_ADDRESS                                                  0x50330000
#define MEMMAP_GLOBAL_END_ADDRESS                                                   0x5033FFFF
#define MEMMAP_PVT_BASE_ADDRESS                                                     0x50340000
#define MEMMAP_PVT_END_ADDRESS                                                      0x50340FFF
#define MEMMAP_AON_MAIN_BASE_ADDRESS                                                0x50350000
#define MEMMAP_AON_MAIN_END_ADDRESS                                                 0x503507FF
#define MEMMAP_AON_I2C_BASE_ADDRESS                                                 0x50350800
#define MEMMAP_AON_I2C_END_ADDRESS                                                  0x50350BFF
#define MEMMAP_AON_POR_BASE_ADDRESS                                                 0x50350C00
#define MEMMAP_AON_POR_END_ADDRESS                                                  0x50350FFF
#define MEMMAP_AON_MEM_BASE_ADDRESS                                                 0x50352000
#define MEMMAP_AON_MEM_END_ADDRESS                                                  0x50355FFF
#define MEMMAP_BCMW_BASE_ADDRESS                                                    0x51000000
#define MEMMAP_BCMW_END_ADDRESS                                                     0x51000FFF
#define MEMMAP_AXI_CRYPTO_BASE_ADDRESS                                              0x51001000
#define MEMMAP_AXI_CRYPTO_END_ADDRESS                                               0x51001FFF
#define MEMMAP_OTP_BASE_ADDRESS                                                     0x51002000
#define MEMMAP_OTP_END_ADDRESS                                                      0x51003FFF
#define MEMMAP_TIMER0_BASE_ADDRESS                                                  0x58000000
#define MEMMAP_TIMER0_END_ADDRESS                                                   0x58000FFF
#define MEMMAP_TIMER1_BASE_ADDRESS                                                  0x58001000
#define MEMMAP_TIMER1_END_ADDRESS                                                   0x58001FFF
#define MEMMAP_TIMER2_BASE_ADDRESS                                                  0x58002000
#define MEMMAP_TIMER2_END_ADDRESS                                                   0x58002FFF
#define MEMMAP_TIMER3_BASE_ADDRESS                                                  0x58003000
#define MEMMAP_TIMER3_END_ADDRESS                                                   0x58003FFF
#define MEMMAP_SYSINFO_BASE_ADDRESS                                                 0x58020000
#define MEMMAP_SYSINFO_END_ADDRESS                                                  0x58020FFF
#define MEMMAP_SYSCONTROL_BASE_ADDRESS                                              0x58021000
#define MEMMAP_SYSCONTROL_END_ADDRESS                                               0x58021FFF
#define MEMMAP_SYS_PPU_BASE_ADDRESS                                                 0x58022000
#define MEMMAP_SYS_PPU_END_ADDRESS                                                  0x58022FFF
#define MEMMAP_CPU0_PPU_BASE_ADDRESS                                                0x58023000
#define MEMMAP_CPU0_PPU_END_ADDRESS                                                 0x58023FFF
#define MEMMAP_MGMT_PPU_BASE_ADDRESS                                                0x58028000
#define MEMMAP_MGMT_PPU_END_ADDRESS                                                 0x58028FFF
#define MEMMAP_DEBUG_PPU_BASE_ADDRESS                                               0x58029000
#define MEMMAP_DEBUG_PPU_END_ADDRESS                                                0x58029FFF
#define MEMMAP_WATCHDOG_SLOWCLK_BASE_ADDRESS                                        0x5802E000
#define MEMMAP_WATCHDOG_SLOWCLK_END_ADDRESS                                         0x5802EFFF
#define MEMMAP_TIMER_SLOWCLK_BASE_ADDRESS                                           0x5802F000
#define MEMMAP_TIMER_SLOWCLK_END_ADDRESS                                            0x5802FFFF
#define MEMMAP_SWDCTRL_BASE_ADDRESS                                                 0x58040000
#define MEMMAP_SWDCTRL_END_ADDRESS                                                  0x58040FFF
#define MEMMAP_SWDREF_BASE_ADDRESS                                                  0x58041000
#define MEMMAP_SWDREF_END_ADDRESS                                                   0x58041FFF
#define MEMMAP_SYSCOUNT_CTRL_S_BASE_ADDRESS                                         0x58100000
#define MEMMAP_SYSCOUNT_CTRL_S_END_ADDRESS                                          0x58100FFF
#define MEMMAP_SYSCOUNT_STAT_S_BASE_ADDRESS                                         0x58101000
#define MEMMAP_SYSCOUNT_STAT_S_END_ADDRESS                                          0x58101FFF
#define MEMMAP_LPS_LPSENSE_NS_BASE_ADDRESS                                          0xA4800000
#define MEMMAP_LPS_LPSENSE_NS_END_ADDRESS                                           0xA480FFFF
#define MEMMAP_LPS_CSI2_HOST_NS_BASE_ADDRESS                                        0xA4810000
#define MEMMAP_LPS_CSI2_HOST_NS_END_ADDRESS                                         0xA481FFFF
#define MEMMAP_LPS_CSI2_HOST_WRAP_NS_BASE_ADDRESS                                   0xA4810000
#define MEMMAP_LPS_CSI2_HOST_WRAP_NS_END_ADDRESS                                    0xA481FFFF
#define MEMMAP_LPS_JPEG_NS_BASE_ADDRESS                                             0xA4820000
#define MEMMAP_LPS_JPEG_NS_END_ADDRESS                                              0xA483FFFF
#define MEMMAP_LPS_DFF0_NS_BASE_ADDRESS                                             0xA4840000
#define MEMMAP_LPS_DFF0_NS_END_ADDRESS                                              0xA484FFFF
#define MEMMAP_LPS_DFF1_NS_BASE_ADDRESS                                             0xA4850000
#define MEMMAP_LPS_DFF1_NS_END_ADDRESS                                              0xA485FFFF
#define MEMMAP_LPS_DFF2_NS_BASE_ADDRESS                                             0xA4860000
#define MEMMAP_LPS_DFF2_NS_END_ADDRESS                                              0xA486FFFF
#define MEMMAP_LPS_DFF3_NS_BASE_ADDRESS                                             0xA4870000
#define MEMMAP_LPS_DFF3_NS_END_ADDRESS                                              0xA487FFFF
#define MEMMAP_LPS_HWVAD_NS_BASE_ADDRESS                                            0xA4880000
#define MEMMAP_LPS_HWVAD_NS_END_ADDRESS                                             0xA488FFFF
#define MEMMAP_LPS_STATISTICS_NS_BASE_ADDRESS                                       0xA4890000
#define MEMMAP_LPS_STATISTICS_NS_END_ADDRESS                                        0xA489FFFF
#define MEMMAP_LPS_G1_REGS_NS_BASE_ADDRESS                                          0xA48A0000
#define MEMMAP_LPS_G1_REGS_NS_END_ADDRESS                                           0xA48AFFFF
#define MEMMAP_LPS_MEM_NS_BASE_ADDRESS                                              0xA4900000
#define MEMMAP_LPS_MEM_NS_END_ADDRESS                                               0xA49FFFFF
#define MEMMAP_LP_UART_NS_BASE_ADDRESS                                              0xA5000000
#define MEMMAP_LP_UART_NS_END_ADDRESS                                               0xA5000FFF
#define MEMMAP_LP_GPIO_NS_BASE_ADDRESS                                              0xA5001000
#define MEMMAP_LP_GPIO_NS_END_ADDRESS                                               0xA5001FFF
#define MEMMAP_LP_CACHE_NS_BASE_ADDRESS                                             0xA5002000
#define MEMMAP_LP_CACHE_NS_END_ADDRESS                                              0xA5002FFF
#define MEMMAP_LP_WDT_NS_BASE_ADDRESS                                               0xA5003000
#define MEMMAP_LP_WDT_NS_END_ADDRESS                                                0xA5003FFF
#define MEMMAP_LP_TIMER0_NS_BASE_ADDRESS                                            0xA5004000
#define MEMMAP_LP_TIMER0_NS_END_ADDRESS                                             0xA5004FFF
#define MEMMAP_LP_TIMER1_NS_BASE_ADDRESS                                            0xA5005000
#define MEMMAP_LP_TIMER1_NS_END_ADDRESS                                             0xA5005FFF
#define MEMMAP_LP_TOP_NS_BASE_ADDRESS                                               0xA5006000
#define MEMMAP_LP_TOP_NS_END_ADDRESS                                                0xA5006FFF
#define MEMMAP_LP_CLKRST_NS_BASE_ADDRESS                                            0xA5007000
#define MEMMAP_LP_CLKRST_NS_END_ADDRESS                                             0xA5007FFF
#define MEMMAP_LP_NN_ENGINE0_NS_BASE_ADDRESS                                        0xA5800000
#define MEMMAP_LP_NN_ENGINE0_NS_END_ADDRESS                                         0xA580FFFF
#define MEMMAP_LP_NN_MSS_NS_BASE_ADDRESS                                            0xA5810000
#define MEMMAP_LP_NN_MSS_NS_END_ADDRESS                                             0xA581FFFF
#define MEMMAP_LPS_LPSENSE_BASE_ADDRESS                                             0xB4800000
#define MEMMAP_LPS_LPSENSE_END_ADDRESS                                              0xB480FFFF
#define MEMMAP_LPS_CSI2_HOST_WRAP_BASE_ADDRESS                                      0xB4810000
#define MEMMAP_LPS_CSI2_HOST_WRAP_END_ADDRESS                                       0xB481FFFF
#define MEMMAP_LPS_CSI2_HOST_BASE_ADDRESS                                           0xB4810000
#define MEMMAP_LPS_CSI2_HOST_END_ADDRESS                                            0xB481FFFF
#define MEMMAP_LPS_JPEG_BASE_ADDRESS                                                0xB4820000
#define MEMMAP_LPS_JPEG_END_ADDRESS                                                 0xB483FFFF
#define MEMMAP_LPS_DFF0_BASE_ADDRESS                                                0xB4840000
#define MEMMAP_LPS_DFF0_END_ADDRESS                                                 0xB484FFFF
#define MEMMAP_LPS_DFF1_BASE_ADDRESS                                                0xB4850000
#define MEMMAP_LPS_DFF1_END_ADDRESS                                                 0xB485FFFF
#define MEMMAP_LPS_DFF2_BASE_ADDRESS                                                0xB4860000
#define MEMMAP_LPS_DFF2_END_ADDRESS                                                 0xB486FFFF
#define MEMMAP_LPS_DFF3_BASE_ADDRESS                                                0xB4870000
#define MEMMAP_LPS_DFF3_END_ADDRESS                                                 0xB487FFFF
#define MEMMAP_LPS_HWVAD_BASE_ADDRESS                                               0xB4880000
#define MEMMAP_LPS_HWVAD_END_ADDRESS                                                0xB488FFFF
#define MEMMAP_LPS_STATISTICS_BASE_ADDRESS                                          0xB4890000
#define MEMMAP_LPS_STATISTICS_END_ADDRESS                                           0xB489FFFF
#define MEMMAP_LPS_G1_REGS_BASE_ADDRESS                                             0xB48A0000
#define MEMMAP_LPS_G1_REGS_END_ADDRESS                                              0xB48AFFFF
#define MEMMAP_LPS_MEM_BASE_ADDRESS                                                 0xB4900000
#define MEMMAP_LPS_MEM_END_ADDRESS                                                  0xB49FFFFF
#define MEMMAP_LP_UART_BASE_ADDRESS                                                 0xB5000000
#define MEMMAP_LP_UART_END_ADDRESS                                                  0xB5000FFF
#define MEMMAP_LP_GPIO_BASE_ADDRESS                                                 0xB5001000
#define MEMMAP_LP_GPIO_END_ADDRESS                                                  0xB5001FFF
#define MEMMAP_LP_CACHE_BASE_ADDRESS                                                0xB5002000
#define MEMMAP_LP_CACHE_END_ADDRESS                                                 0xB5002FFF
#define MEMMAP_LP_WDT_BASE_ADDRESS                                                  0xB5003000
#define MEMMAP_LP_WDT_END_ADDRESS                                                   0xB5003FFF
#define MEMMAP_LP_TIMER0_BASE_ADDRESS                                               0xB5004000
#define MEMMAP_LP_TIMER0_END_ADDRESS                                                0xB5004FFF
#define MEMMAP_LP_TIMER1_BASE_ADDRESS                                               0xB5005000
#define MEMMAP_LP_TIMER1_END_ADDRESS                                                0xB5005FFF
#define MEMMAP_LP_TOP_BASE_ADDRESS                                                  0xB5006000
#define MEMMAP_LP_TOP_END_ADDRESS                                                   0xB5006FFF
#define MEMMAP_LP_CLKRST_BASE_ADDRESS                                               0xB5007000
#define MEMMAP_LP_CLKRST_END_ADDRESS                                                0xB5007FFF
#define MEMMAP_LP_NN_ENGINE0_BASE_ADDRESS                                           0xB5800000
#define MEMMAP_LP_NN_ENGINE0_END_ADDRESS                                            0xB580FFFF
#define MEMMAP_LP_NN_MSS_BASE_ADDRESS                                               0xB5810000
#define MEMMAP_LP_NN_MSS_END_ADDRESS                                                0xB581FFFF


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

#endif //SR110_BOOTLOADER_H_