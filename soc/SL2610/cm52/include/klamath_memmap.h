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

#ifndef _KLAMATH_MEMMAP_H_
#define _KLAMATH_MEMMAP_H_

#ifdef __cplusplus
extern "C" {
#endif

#define REGISTERS_VERSION_NUM                                                       3P4

#define MEMMAP_DRAM_0GBTO2GB_BASE_ADDRESS                                           0x00000000
#define MEMMAP_DRAM_0GBTO2GB_END_ADDRESS                                            0x7FFFFFFF
#define MEMMAP_DRAM_2GBTO3GB_BASE_ADDRESS                                           0x80000000
#define MEMMAP_DRAM_2GBTO3GB_END_ADDRESS                                            0xBFFFFFFF
#define MEMMAP_DRAM_3GBTO3P5GB_BASE_ADDRESS                                         0xC0000000
#define MEMMAP_DRAM_3GBTO3P5GB_END_ADDRESS                                          0xDFFFFFFF
#define MEMMAP_SYSMGR_BASE_ADDRESS                                                  0xE0000000
#define MEMMAP_SYSMGR_END_ADDRESS                                                   0xEFFFFFFF
#define MEMMAP_SPI_FLASH_BASE_ADDRESS                                               0xF0000000
#define MEMMAP_SPI_FLASH_END_ADDRESS                                                0xF1FFFFFF
#define MEMMAP_AVIO_VPP128B_BASE_ADDRESS                                            0xF7400000
#define MEMMAP_AVIO_VPP128B_END_ADDRESS                                             0xF740FFFF
#define MEMMAP_AVIO_LCDC2_BASE_ADDRESS                                              0xF7410000
#define MEMMAP_AVIO_LCDC2_END_ADDRESS                                               0xF741FFFF
#define MEMMAP_AVIO_VPP_GBL_BASE_ADDRESS                                            0xF7420000
#define MEMMAP_AVIO_VPP_GBL_END_ADDRESS                                             0xF7423FFF
#define MEMMAP_AVIO_VPP_BCMQ_BASE_ADDRESS                                           0xF7424000
#define MEMMAP_AVIO_VPP_BCMQ_END_ADDRESS                                            0xF74243FF
#define MEMMAP_AVIO_VIP128B_DHUB_BASE_ADDRESS                                       0xF7440000
#define MEMMAP_AVIO_VIP128B_DHUB_END_ADDRESS                                        0xF744FFFF
#define MEMMAP_AVIO_CSIHOST_BASE_ADDRESS                                            0xF7450000
#define MEMMAP_AVIO_CSIHOST_END_ADDRESS                                             0xF7457FFF
#define MEMMAP_AVIO_CSIPIPE_BASE_ADDRESS                                            0xF7458000
#define MEMMAP_AVIO_CSIPIPE_END_ADDRESS                                             0xF745FFFF
#define MEMMAP_AVIO_VIP_GBL_BASE_ADDRESS                                            0xF7460000
#define MEMMAP_AVIO_VIP_GBL_END_ADDRESS                                             0xF7463FFF
#define MEMMAP_AVIO_VIP_BCMQ_BASE_ADDRESS                                           0xF7464000
#define MEMMAP_AVIO_VIP_BCMQ_END_ADDRESS                                            0xF74643FF
#define MEMMAP_AVIO_AIO64B_DHUB_BASE_ADDRESS                                        0xF7480000
#define MEMMAP_AVIO_AIO64B_DHUB_END_ADDRESS                                         0xF748FFFF
#define MEMMAP_AVIO_AIO_GBL_BASE_ADDRESS                                            0xF7490000
#define MEMMAP_AVIO_AIO_GBL_END_ADDRESS                                             0xF7493FFF
#define MEMMAP_AVIO_BCM_BASE_ADDRESS                                                0xF7494000
#define MEMMAP_AVIO_BCM_END_ADDRESS                                                 0xF74943FF
#define MEMMAP_AVIO_PTRACK1_BASE_ADDRESS                                            0xF7494400
#define MEMMAP_AVIO_PTRACK1_END_ADDRESS                                             0xF74947FF
#define MEMMAP_AVIO_PTRACK2_BASE_ADDRESS                                            0xF7494800
#define MEMMAP_AVIO_PTRACK2_END_ADDRESS                                             0xF7494BFF
#define MEMMAP_AVIO_I2S_BASE_ADDRESS                                                0xF7494C00
#define MEMMAP_AVIO_I2S_END_ADDRESS                                                 0xF7494FFF
#define MEMMAP_AVIO_REG_BASE_ADDRESS                                                0xF7400000
#define MEMMAP_AVIO_REG_END_ADDRESS                                                 0xF75FFFFF
#define MEMMAP_SYNPU_REG_BASE_ADDRESS                                               0xF7600000
#define MEMMAP_SYNPU_REG_END_ADDRESS                                                0xF77FFFFF
#define MEMMAP_SMMU_REG_BASE_ADDRESS                                                0xF7800000
#define MEMMAP_SMMU_REG_END_ADDRESS                                                 0xF787FFFF
#define MEMMAP_GFX3D_REG_BASE_ADDRESS                                               0xF7980000
#define MEMMAP_GFX3D_REG_END_ADDRESS                                                0xF7983FFF
#define MEMMAP_EMMC_REG_BASE_ADDRESS                                                0xF7A00000
#define MEMMAP_EMMC_REG_END_ADDRESS                                                 0xF7A00FFF
#define MEMMAP_SDIO0_REG_BASE_ADDRESS                                               0xF7A01000
#define MEMMAP_SDIO0_REG_END_ADDRESS                                                0xF7A01FFF
#define MEMMAP_SDIO1_REG_BASE_ADDRESS                                               0xF7A02000
#define MEMMAP_SDIO1_REG_END_ADDRESS                                                0xF7A02FFF
#define MEMMAP_GE0_REG_BASE_ADDRESS                                                 0xF7A04000
#define MEMMAP_GE0_REG_END_ADDRESS                                                  0xF7A05FFF
#define MEMMAP_GE1_REG_BASE_ADDRESS                                                 0xF7A06000
#define MEMMAP_GE1_REG_END_ADDRESS                                                  0xF7A07FFF
#define MEMMAP_USB0_REG_BASE_ADDRESS                                                0xF7B00000
#define MEMMAP_USB0_REG_END_ADDRESS                                                 0xF7B1FFFF
#define MEMMAP_USB1_REG_BASE_ADDRESS                                                0xF7B20000
#define MEMMAP_USB1_REG_END_ADDRESS                                                 0xF7B3FFFF
#define MEMMAP_MC_ALM_REG_BASE_ADDRESS                                              0xF7E00000
#define MEMMAP_MC_ALM_REG_END_ADDRESS                                               0xF7E00FFF
#define MEMMAP_MTEST_REG_BASE_ADDRESS                                               0xF7E01000
#define MEMMAP_MTEST_REG_END_ADDRESS                                                0xF7E01FFF
#define MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS                                           0xF7E10000
#define MEMMAP_CHIP_CTRL_REG_END_ADDRESS                                            0xF7E1FFFF
#define MEMMAP_SOC_REG_BASE_ADDRESS                                                 0xF7E20000
#define MEMMAP_SOC_REG_END_ADDRESS                                                  0xF7E21FFF
#define MEMMAP_IPC_REG_BASE_ADDRESS                                                 0xF7E22000
#define MEMMAP_IPC_REG_END_ADDRESS                                                  0xF7E22FFF
#define MEMMAP_ACPU_REG_BASE_ADDRESS                                                0xF7E30000
#define MEMMAP_ACPU_REG_END_ADDRESS                                                 0xF7E33FFF
#define MEMMAP_DDR_REG_BASE_ADDRESS                                                 0xF7E40000
#define MEMMAP_DDR_REG_END_ADDRESS                                                  0xF7E4FFFF
#define MEMMAP_MCTRLSS_REG_BASE_ADDRESS                                             0xF7E50000
#define MEMMAP_MCTRLSS_REG_END_ADDRESS                                              0xF7E50FFF
#define MEMMAP_MC_DFI0_REG_BASE_ADDRESS                                             0xF7E52000
#define MEMMAP_MC_DFI0_REG_END_ADDRESS                                              0xF7E53FFF
#define MEMMAP_GIC_REG_BASE_ADDRESS                                                 0xF7E58000
#define MEMMAP_GIC_REG_END_ADDRESS                                                  0xF7E5FFFF
#define MEMMAP_UART0_REG_BASE_ADDRESS                                               0xF7F00000
#define MEMMAP_UART0_REG_END_ADDRESS                                                0xF7F00FFF
#define MEMMAP_UART1_REG_BASE_ADDRESS                                               0xF7F01000
#define MEMMAP_UART1_REG_END_ADDRESS                                                0xF7F01FFF
#define MEMMAP_UART2_REG_BASE_ADDRESS                                               0xF7F02000
#define MEMMAP_UART2_REG_END_ADDRESS                                                0xF7F02FFF
#define MEMMAP_UART3_REG_BASE_ADDRESS                                               0xF7F03000
#define MEMMAP_UART3_REG_END_ADDRESS                                                0xF7F03FFF
#define MEMMAP_SPI_M0_REG_BASE_ADDRESS                                              0xF7F04000
#define MEMMAP_SPI_M0_REG_END_ADDRESS                                               0xF7F04FFF
#define MEMMAP_I2C0_REG_BASE_ADDRESS                                                0xF7F05000
#define MEMMAP_I2C0_REG_END_ADDRESS                                                 0xF7F05FFF
#define MEMMAP_I2C1_REG_BASE_ADDRESS                                                0xF7F06000
#define MEMMAP_I2C1_REG_END_ADDRESS                                                 0xF7F06FFF
#define MEMMAP_GPIO0_REG_BASE_ADDRESS                                               0xF7F07000
#define MEMMAP_GPIO0_REG_END_ADDRESS                                                0xF7F07FFF
#define MEMMAP_ICTL0_REG_BASE_ADDRESS                                               0xF7F08000
#define MEMMAP_ICTL0_REG_END_ADDRESS                                                0xF7F08FFF
#define MEMMAP_ICTL1_REG_BASE_ADDRESS                                               0xF7F09000
#define MEMMAP_ICTL1_REG_END_ADDRESS                                                0xF7F09FFF
#define MEMMAP_ICTL2_REG_BASE_ADDRESS                                               0xF7F0A000
#define MEMMAP_ICTL2_REG_END_ADDRESS                                                0xF7F0AFFF
#define MEMMAP_SPI_M1_REG_BASE_ADDRESS                                              0xF7F0B000
#define MEMMAP_SPI_M1_REG_END_ADDRESS                                               0xF7F0BFFF
#define MEMMAP_SPI_M2_REG_BASE_ADDRESS                                              0xF7F0C000
#define MEMMAP_SPI_M2_REG_END_ADDRESS                                               0xF7F0CFFF
#define MEMMAP_SPI_M3_REG_BASE_ADDRESS                                              0xF7F0D000
#define MEMMAP_SPI_M3_REG_END_ADDRESS                                               0xF7F0DFFF
#define MEMMAP_GPIO1_REG_BASE_ADDRESS                                               0xF7F0E000
#define MEMMAP_GPIO1_REG_END_ADDRESS                                                0xF7F0EFFF
#define MEMMAP_TIMER0_REG_BASE_ADDRESS                                              0xF7F20000
#define MEMMAP_TIMER0_REG_END_ADDRESS                                               0xF7F20FFF
#define MEMMAP_TIMER1_REG_BASE_ADDRESS                                              0xF7F21000
#define MEMMAP_TIMER1_REG_END_ADDRESS                                               0xF7F21FFF
#define MEMMAP_TIMER2_REG_BASE_ADDRESS                                              0xF7F22000
#define MEMMAP_TIMER2_REG_END_ADDRESS                                               0xF7F22FFF
#define MEMMAP_TIMER3_REG_BASE_ADDRESS                                              0xF7F23000
#define MEMMAP_TIMER3_REG_END_ADDRESS                                               0xF7F23FFF
#define MEMMAP_TIMER4_REG_BASE_ADDRESS                                              0xF7F24000
#define MEMMAP_TIMER4_REG_END_ADDRESS                                               0xF7F24FFF
#define MEMMAP_TIMER5_REG_BASE_ADDRESS                                              0xF7F25000
#define MEMMAP_TIMER5_REG_END_ADDRESS                                               0xF7F25FFF
#define MEMMAP_TIMER6_REG_BASE_ADDRESS                                              0xF7F26000
#define MEMMAP_TIMER6_REG_END_ADDRESS                                               0xF7F26FFF
#define MEMMAP_TIMER7_REG_BASE_ADDRESS                                              0xF7F27000
#define MEMMAP_TIMER7_REG_END_ADDRESS                                               0xF7F27FFF
#define MEMMAP_TIMER8_REG_BASE_ADDRESS                                              0xF7F28000
#define MEMMAP_TIMER8_REG_END_ADDRESS                                               0xF7F28FFF
#define MEMMAP_TIMER9_REG_BASE_ADDRESS                                              0xF7F29000
#define MEMMAP_TIMER9_REG_END_ADDRESS                                               0xF7F29FFF
#define MEMMAP_TIMER10_REG_BASE_ADDRESS                                             0xF7F2A000
#define MEMMAP_TIMER10_REG_END_ADDRESS                                              0xF7F2AFFF
#define MEMMAP_TIMER11_REG_BASE_ADDRESS                                             0xF7F2B000
#define MEMMAP_TIMER11_REG_END_ADDRESS                                              0xF7F2BFFF
#define MEMMAP_TIMER12_REG_BASE_ADDRESS                                             0xF7F2C000
#define MEMMAP_TIMER12_REG_END_ADDRESS                                              0xF7F2CFFF
#define MEMMAP_TIMER13_REG_BASE_ADDRESS                                             0xF7F2D000
#define MEMMAP_TIMER13_REG_END_ADDRESS                                              0xF7F2DFFF
#define MEMMAP_TIMER14_REG_BASE_ADDRESS                                             0xF7F2E000
#define MEMMAP_TIMER14_REG_END_ADDRESS                                              0xF7F2EFFF
#define MEMMAP_TIMER15_REG_BASE_ADDRESS                                             0xF7F2F000
#define MEMMAP_TIMER15_REG_END_ADDRESS                                              0xF7F2FFFF
#define MEMMAP_WD0_REG_BASE_ADDRESS                                                 0xF7F30000
#define MEMMAP_WD0_REG_END_ADDRESS                                                  0xF7F31FFF
#define MEMMAP_WD1_REG_BASE_ADDRESS                                                 0xF7F32000
#define MEMMAP_WD1_REG_END_ADDRESS                                                  0xF7F33FFF
#define MEMMAP_WD2_REG_BASE_ADDRESS                                                 0xF7F34000
#define MEMMAP_WD2_REG_END_ADDRESS                                                  0xF7F35FFF
#define MEMMAP_SYSCOUNT_CTRL_REG_BASE_ADDRESS                                       0xF7F3E000
#define MEMMAP_SYSCOUNT_CTRL_REG_END_ADDRESS                                        0xF7F3EFFF
#define MEMMAP_SYSCOUNT_FRM_REG_BASE_ADDRESS                                        0xF7F3F000
#define MEMMAP_SYSCOUNT_FRM_REG_END_ADDRESS                                         0xF7F3FFFF
#define MEMMAP_PDMA_REG_BASE_ADDRESS                                                0xF7F40000
#define MEMMAP_PDMA_REG_END_ADDRESS                                                 0xF7F43FFF
#define MEMMAP_MPTS_REG_BASE_ADDRESS                                                0xF9000000
#define MEMMAP_MPTS_REG_END_ADDRESS                                                 0xF903FFFF
#define MEMMAP_HIGH_ROM_VECTOR_BASE_ADDRESS                                         0xFFFF0000
#define MEMMAP_HIGH_ROM_VECTOR_END_ADDRESS                                          0xFFFFFFFF


#ifdef __cplusplus
}
#endif

#endif // _KLAMATH_MEMMAP_H_
