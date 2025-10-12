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

#ifndef __SR100_MEMMAP_H__
#define __SR100_MEMMAP_H__

#ifdef __cplusplus
extern "C" {
#endif

#define MEMMAP_ITCM_BASE_NS                     0x00000000 /* Instruction TCM Non Secure base address */
#define MEMMAP_ITCM_SIZE_NS                     0x00020000 /* 128 kB */
#define MEMMAP_ROM_BASE_NS                      0x01000000 /* ROM Non Secure base address */
#define MEMMAP_ROM_SIZE_NS                      0x00010000 /* 64 kB */

#define MEMMAP_ITCM_BASE                        0x10000000 /* Instruction TCM Secure base address */
#define MEMMAP_ITCM_SIZE                        0x00020000 /* 128 kB */
#define MEMMAP_ROM_BASE                         0x11000000 /* ROM Secure base address */
#define MEMMAP_ROM_SIZE                         0x00010000 /* 64 kB */

#define MEMMAP_LP_MEMA_BASE_M4                  0x00000000 /* LP MEMA Secure base address from M4*/
#define MEMMAP_LP_MEMA_SIZE_M4                  0x00100000 /* 1 MB */
#define MEMMAP_LP_MEMB_BASE_M4                  0x00100000 /* LP MEMB Secure base address from M4 */
#define MEMMAP_LP_MEMB_SIZE_M4                  0x00070000 /* 448 KB */

#define MEMMAP_DTCM_BASE_NS                     0x20000000 /* Data TCM Non Secure base address */
#define MEMMAP_DTCM_SIZE_NS                     0x00020000 /* 128 kB */
#define MEMMAP_VM0_BASE_NS                      0x23E80000 /* VM0 Non Secure base address */
#define MEMMAP_VM0_SIZE_NS                      0x00080000 /* 0.5 MB */
#define MEMMAP_VM1_BASE_NS                      0x23F00000 /* VM1 Non Secure base address */
#define MEMMAP_VM1_SIZE_NS                      0x00100000 /* 1 MB */
#define MEMMAP_XSPI_XIP_BASE_NS                 0x2C000000
#define MEMMAP_XSPI_XIP_SIZE_NS                 0x04000000

#define MEMMAP_DTCM_BASE                        0x30000000 /* Data TCM Secure base address */
#define MEMMAP_DTCM_SIZE                        0x00020000 /* 128 kB */
#define MEMMAP_VM0_BASE                         0x33E80000 /* VM0 Secure base address */
#define MEMMAP_VM0_SIZE                         0x00080000 /* 0.5 MB */
#define MEMMAP_VM1_BASE                         0x33F00000 /* VM1 Secure base address */
#define MEMMAP_VM1_SIZE                         0x00100000 /* 1 MB */
#define MEMMAP_LP_MEMA_BASE                     0x34000000 /* LP MEMA Secure base address */
#define MEMMAP_LP_MEMA_SIZE                     0x00100000 /* 1 MB */
#define MEMMAP_LP_MEMB_BASE                     0x34100000 /* LP MEMB Secure base address */
#define MEMMAP_LP_MEMB_SIZE                     0x00070000 /* 448 KB */
#define MEMMAP_XSPI_XIP_BASE                    0x3C000000
#define MEMMAP_XSPI_XIP_SIZE                    0x04000000

#define MEMMAP_CPU0_PWRCTRL_REG_BASE_NS         0x40012000 /* CPU 0 Power Control Block Non Secure base address */
#define MEMMAP_CPU0_IDENTITY_REG_BASE_NS        0x4001F000 /* CPU 0 Identity Block Non Secure base address */
#define MEMMAP_SSE300_SACFG_REG_BASE_NS         0x40080000 /* SSE-300 Non Secure Access Configuration Register Secure base address */
#define MEMMAP_SYSTIMER0_REG_BASE_NS            0x48000000 /* System Timer 0 Non Secure base address */
#define MEMMAP_SYSTIMER1_REG_BASE_NS            0x48001000 /* System Timer 1 Non Secure base address */
#define MEMMAP_SYSTIMER2_REG_BASE_NS            0x48002000 /* System Timer 0 Non Secure base address */
#define MEMMAP_SYSTIMER3_REG_BASE_NS            0x48003000 /* System Timer 1 Non Secure base address */
#define MEMMAP_SYSCNTR_READ_REG_BASE_NS         0x48101000 /* System Counter Read Non Secure base address */
#define MEMMAP_SYSWDOG_CNTRL_REG_BASE_NS        0x48040000 /* System Watchdog Timer control frame Non Secure base address */

/* Secure Low Latency Peripheral region */
#define MEMMAP_CPU0_SECCTRL_REG_BASE            0x50011000 /* CPU 0 Local Security Control Block Secure base address */
#define MEMMAP_CPU0_PWRCTRL_REG_BASE            0x50012000 /* CPU 0 Power Control Block Secure base address */
#define MEMMAP_CPU0_IDENTITY_REG_BASE           0x5001F000 /* CPU 0 Identity Block Secure base address */
#define MEMMAP_SSE300_SACFG_REG_BASE            0x50080000 /* SSE-300 Secure Access Configuration Register Secure base address */
#define MEMMAP_MPC_VM0_REG_BASE                 0x50083000 /* Internal SRAM0 Memory Protection Controller Secure base address */
#define MEMMAP_MPC_VM1_REG_BASE                 0x50084000 /* Internal SRAM1 Memory Protection Controller Secure base address */
#define MEMMAP_USB_CTRL_REG_BASE                0x50100000 /* USB CTRL Secure base address */
#define MEMMAP_USB_PHY_REG_BASE                 0x5010B000 /* USB PHY Secure base address */
#define MEMMAP_SDIO0_REG_BASE                   0x50110000 /* SDIO0 Secure base address */
#define MEMMAP_SDIO1_REG_BASE                   0x50111000 /* SDIO1 Secure base address */
#define MEMMAP_BCM_REG_BASE                     0x50112000 /* BCM Secure base address */
#define MEMMAP_IMG_DHUB_REG_BASE                0x50200000 /* IMG_DHUB Secure base address */
#define MEMMAP_IMG_BCM_REG_BASE                 0x50210000 /* IMG_BCM Secure base address */
#define MEMMAP_IMG_PIPE_REG_BASE                0x50210400 /* IMG_PIPE Secure base address */
#define MEMMAP_IMG_GBL_REG_BASE                 0x50210800 /* IMG_GBL Secure base address */
#define MEMMAP_CSI2_DEV_REG_BASE                0x50220000 /* CSI2_DEV Secure base address */
#define MEMMAP_CSI2_HOST0_REG_BASE              0x50228000 /* CSI2_HOST0 Secure base address */
#define MEMMAP_CSI2_HOST1_REG_BASE              0x50230000 /* CSI2_HOST1 Secure base address */

#define MEMMAP_SOC_REG_BASE                     0x50302000 /* SOC Control Secure base address */
#define MEMMAP_MPC_ROM_REG_BASE                 0x50304000 /* ROM Memory Protection Controller Secure base address */
#define MEMMAP_MPC_XSPI_REG_BASE                0x50305000 /* XSPI Memory Protection Controller Secure base address */

#define MEMMAP_GPIO0_REG_BASE                   0x50306000 /* GPIO 0 Secure base address */
#define MEMMAP_GPIO1_REG_BASE                   0x50307000 /* GPIO 1 Secure base address */
#define MEMMAP_I2CM0_REG_BASE                   0x50312000 /* I2CM0 Secure base address */
#define MEMMAP_I2CM1_REG_BASE                   0x50313000 /* I2CM1 Secure base address */
#define MEMMAP_I2CS_REG_BASE                    0x50314000 /* I2CS Secure base address */
#define MEMMAP_SPIM_REG_BASE                    0x50315000 /* SPIM Secure base address */
#define MEMMAP_SPIS_REG_BASE                    0x50316000 /* SPIS Secure base address */
#define MEMMAP_UART0_REG_BASE                   0x50317000 /* UART 0 Secure base address */
#define MEMMAP_UART1_REG_BASE                   0x50318000 /* UART 1 Secure base address */
#define MEMMAP_I3C0_REG_BASE                    0x50319000 /* I3C 0 Secure base address */
#define MEMMAP_I3C1_REG_BASE                    0x5031A000 /* I3C 1 Secure base address */
#define MEMMAP_XSPI_CTRL_REG_BASE               0x5031B000 /* XSPI CTRL Secure base address */
#define MEMMAP_XSPI_PHY_REG_BASE                0x5031B000 /* XSPI PHY Secure base address */
#define MEMMAP_I2S_REG_BASE                     0x5031E000 /* I2S Secure base address */
#define MEMMAP_SWIRE_USER_REG_BASE              0x5031F000 /* SWIRE_USER Secure base address */
#define MEMMAP_SWIRE_IP_REG_BASE                0x5031F000 /* SWIRE_IP Secure base address */
#define MEMMAP_NPU_REG_BASE                     0x50320000 /* NPU Secure base address */
#define MEMMAP_DMA0_REG_BASE                    0x50322000 /* DMA0 Secure base address */
#define MEMMAP_DMA1_REG_BASE                    0x50324000 /* DMA1 Secure base address */
#define MEMMAP_GLOBAL_REG_BASE                  0x50330000 /* GLOBAL Secure base address */
#define MEMMAP_PVT_REG_BASE                     0x50340000 /* PVT Secure base address */
#define MEMMAP_AON_MAIN_REG_BASE                0x50350000 /* AON main Secure base address */
#define MEMMAP_AON_I2C_REG_BASE                 0x50350800 /* AON i2c Secure base address */
#define MEMMAP_AON_POR_REG_BASE                 0x50350C00 /* AON por Secure base address */
#define MEMMAP_AON_MEM_REG_BASE                 0x50352000 /* AON mem Secure base address */
#define MEMMAP_BCMW_REG_BASE                    0x51000000 /* BCMW Secure base address, BCM only */
#define MEMMAP_AXI_CRYPTO_REG_BASE              0x51001000 /* AXI_CRYPTO Secure base address */
#define MEMMAP_OTP_REG_BASE                     0x51002000 /* OTP Secure base address, BCM only */


/* Secure High latency  Peripheral region */
#define MEMMAP_SYSTIMER0_REG_BASE               0x58000000 /* System Timer 0 Secure base address */
#define MEMMAP_SYSTIMER1_REG_BASE               0x58001000 /* System Timer 1 Secure base address */
#define MEMMAP_SYSTIMER2_REG_BASE               0x58002000 /* System Timer 0 Secure base address */
#define MEMMAP_SYSTIMER3_REG_BASE               0x58003000 /* System Timer 1 Secure base address */
#define MEMMAP_SSE300_SYSINFO_REG_BASE          0x58020000 /* SSE-300 System info Block Secure base address */
#define MEMMAP_SSE300_SYSCTRL_REG_BASE          0x58021000 /* SSE-300 System control Block Secure base address */
#define MEMMAP_SSE300_SYSPPU_REG_BASE           0x58022000 /* SSE-300 System Power Policy Unit Secure base address */
#define MEMMAP_SSE300_CPU0PPU_REG_BASE          0x58023000 /* SSE-300 CPU 0 Power Policy Unit Secure base address */
#define MEMMAP_SSE300_MGMTPPU_REG_BASE          0x58028000 /* SSE-300 Management Power Policy Unit Secure base address */
#define MEMMAP_SSE300_DBGPPU_REG_BASE           0x58029000 /* SSE-300 Debug Power Policy Unit Secure base address */
#define MEMMAP_SLOWCLK_WDOG_CMSDK_REG_BASE      0x5802E000 /* CMSDK based SLOWCLK Watchdog Secure base address */
#define MEMMAP_SLOWCLK_TIMER_CMSDK_REG_BASE     0x5802F000 /* CMSDK based SLOWCLK Timer Secure base address */
#define MEMMAP_SYSWDOG_CNTRL_REG_BASE           0x58040000 /* Secure Watchdog Timer control frame Secure base address */
#define MEMMAP_SYSWDOG_REFRESH_REG_BASE         0x58041000 /* Secure Watchdog Timer refresh frame Secure base address */
#define MEMMAP_SYSCNTR_CNTRL_REG_BASE           0x58100000 /* System Counter Control Secure base address */
#define MEMMAP_SYSCNTR_READ_REG_BASE            0x58101000 /* System Counter Read Secure base address */


#define MEMMAP_LPS_LPSENSE_REG_BASE_NS          0xA4800000
#define MEMMAP_LPS_CSI2_HOST_REG_BASE_NS        0xA4810000
#define MEMMAP_LPS_JPEG_REG_BASE_NS             0xA4820000
#define MEMMAP_LPS_DFF0_REG_BASE_NS             0xA4830000
#define MEMMAP_LPS_DFF1_REG_BASE_NS             0xA4840000
#define MEMMAP_LPS_DFF2_REG_BASE_NS             0xA4850000
#define MEMMAP_LPS_DFF3_REG_BASE_NS             0xA4860000
#define MEMMAP_LPS_HWVAD_REG_BASE_NS            0xA4870000
#define MEMMAP_LPS_STATISTICS_REG_BASE_NS       0xA4880000
#define MEMMAP_LPS_MEM_REG_BASE_NS              0xA4900000
#define MEMMAP_LPS_MEM_REG_SIZE_NS	            0x0009D800

#define MEMMAP_LP_UART_REG_BASE_NS              0xA5000000
#define MEMMAP_LP_GPIO_REG_BASE_NS              0xA5001000
#define MEMMAP_LP_CACHE_REG_BASE_NS             0xA5002000
#define MEMMAP_LP_WDT_REG_BASE_NS               0xA5003000
#define MEMMAP_LP_TIMER0_REG_BASE_NS            0xA5004000
#define MEMMAP_LP_TIMER1_REG_BASE_NS            0xA5005000
#define MEMMAP_LP_TOP_REG_BASE_NS               0xA5006000
#define MEMMAP_LP_CLKRST_REG_BASE_NS            0xA5007000

#define MEMMAP_LPS_LPSENSE_REG_BASE	            0xB4800000
#define MEMMAP_LPS_CSI2_HOST_REG_BASE           0xB4810000
#define MEMMAP_LPS_JPEG_REG_BASE                0xB4820000 	
#define MEMMAP_LPS_DFF0_REG_BASE                0xB4840000 	
#define MEMMAP_LPS_DFF1_REG_BASE                0xB4850000 	
#define MEMMAP_LPS_DFF2_REG_BASE                0xB4860000 	
#define MEMMAP_LPS_DFF3_REG_BASE                0xB4870000 	
#define MEMMAP_LPS_HWVAD_REG_BASE               0xB4880000 	
#define MEMMAP_LPS_STATISTICS_REG_BASE	        0xB4890000
#define MEMMAP_LPS_G1_REG_BASE	                0xB48A0000  /* gear1 */
#define MEMMAP_LPS_MEM_REG_BASE	                0xB4900000  
#define MEMMAP_LPS_MEM_REG_SIZE	                0x0009D800

#define MEMMAP_LP_UART_REG_BASE                 0xB5000000
#define MEMMAP_LP_GPIO_REG_BASE                 0xB5001000
#define MEMMAP_LP_CACHE_REG_BASE                0xB5002000
#define MEMMAP_LP_WDT_REG_BASE                  0xB5003000
#define MEMMAP_LP_TIMER0_REG_BASE               0xB5004000
#define MEMMAP_LP_TIMER1_REG_BASE               0xB5005000
#define MEMMAP_LP_TOP_REG_BASE                  0xB5006000
#define MEMMAP_LP_CLKRST_REG_BASE               0xB5007000

#define MEMMAP_LP_NN_ENGINE0_REG_BASE           0xB5800000
#define MEMMAP_LP_NN_MSS_REG_BASE               0xB5810000

#ifdef __cplusplus
}

#endif
#endif  /* __SR100_MEMMAP_H__ */
