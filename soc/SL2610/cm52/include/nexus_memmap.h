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

#ifndef _NEXUS_MEMMAP_H_
#define _NEXUS_MEMMAP_H_

#ifdef __cplusplus
extern "C" {
#endif

#define REGISTERS_VERSION_NUM                                                       3P4

#define MEMMAP_MCU_ITCM_NSC_BASE_ADDRESS                                            0x00000000
#define MEMMAP_MCU_ITCM_NSC_END_ADDRESS                                             0x0003FFFF
#define MEMMAP_MCU_ROM_NSC_BASE_ADDRESS                                             0x01000000
#define MEMMAP_MCU_ROM_NSC_END_ADDRESS                                              0x0100FFFF
#define MEMMAP_MCU_XSPIMEM_NSC_BASE_ADDRESS                                         0x08000000
#define MEMMAP_MCU_XSPIMEM_NSC_END_ADDRESS                                          0x0FFFFFFF
#define MEMMAP_MCU_ITCM_SC_BASE_ADDRESS                                             0x10000000
#define MEMMAP_MCU_ITCM_SC_END_ADDRESS                                              0x1003FFFF
#define MEMMAP_MCU_ROM_SC_BASE_ADDRESS                                              0x11000000
#define MEMMAP_MCU_ROM_SC_END_ADDRESS                                               0x1100FFFF
#define MEMMAP_MCU_XSPIMEM_SC_BASE_ADDRESS                                          0x18000000
#define MEMMAP_MCU_XSPIMEM_SC_END_ADDRESS                                           0x1FFFFFFF
#define MEMMAP_MCU_DTCM_NS_BASE_ADDRESS                                             0x20000000
#define MEMMAP_MCU_DTCM_NS_END_ADDRESS                                              0x2003FFFF
#define MEMMAP_MCU_XSPIMEM_NS_BASE_ADDRESS                                          0x28000000
#define MEMMAP_MCU_XSPIMEM_NS_END_ADDRESS                                           0x2FFFFFFF
#define MEMMAP_MCU_DTCM_S_BASE_ADDRESS                                              0x30000000
#define MEMMAP_MCU_DTCM_S_END_ADDRESS                                               0x3003FFFF
#define MEMMAP_MCU_XSPIMEM_S_BASE_ADDRESS                                           0x38000000
#define MEMMAP_MCU_XSPIMEM_S_END_ADDRESS                                            0x3FFFFFFF
#define MEMMAP_MCU_SDMA_NS_BASE_ADDRESS                                             0x40000000
#define MEMMAP_MCU_SDMA_NS_END_ADDRESS                                              0x40001FFF
#define MEMMAP_MCU_PDMA_NS_BASE_ADDRESS                                             0x40004000
#define MEMMAP_MCU_PDMA_NS_END_ADDRESS                                              0x40007FFF
#define MEMMAP_MCU_SPROT_OTP_NS_BASE_ADDRESS                                        0x40010000
#define MEMMAP_MCU_SPROT_OTP_NS_END_ADDRESS                                         0x40013FFF
#define MEMMAP_MCU_SPROT_MBOX_NS_BASE_ADDRESS                                       0x40014000
#define MEMMAP_MCU_SPROT_MBOX_NS_END_ADDRESS                                        0x40014FFF
#define MEMMAP_MCU_OTF_CRYPTO_NS_BASE_ADDRESS                                       0x40015000
#define MEMMAP_MCU_OTF_CRYPTO_NS_END_ADDRESS                                        0x40015FFF
#define MEMMAP_MCU_OTF_CACHE_NS_BASE_ADDRESS                                        0x40016000
#define MEMMAP_MCU_OTF_CACHE_NS_END_ADDRESS                                         0x40016FFF
#define MEMMAP_MCU_APP_CRYPTO_NS_BASE_ADDRESS                                       0x40018000
#define MEMMAP_MCU_APP_CRYPTO_NS_END_ADDRESS                                        0x4001BFFF
#define MEMMAP_MCU_APP_CRYPTO_RKEK_NS_BASE_ADDRESS                                  0x4001C000
#define MEMMAP_MCU_APP_CRYPTO_RKEK_NS_END_ADDRESS                                   0x4001CFFF
#define MEMMAP_MCU_TRNG_NS_BASE_ADDRESS                                             0x4001D000
#define MEMMAP_MCU_TRNG_NS_END_ADDRESS                                              0x4001DFFF
#define MEMMAP_MCU_MAIN_GPV_NS_BASE_ADDRESS                                         0x40020000
#define MEMMAP_MCU_MAIN_GPV_NS_END_ADDRESS                                          0x4002FFFF
#define MEMMAP_MCU_TIMER0_NS_BASE_ADDRESS                                           0x48000000
#define MEMMAP_MCU_TIMER0_NS_END_ADDRESS                                            0x48000FFF
#define MEMMAP_MCU_TIMER1_NS_BASE_ADDRESS                                           0x48001000
#define MEMMAP_MCU_TIMER1_NS_END_ADDRESS                                            0x48001FFF
#define MEMMAP_MCU_TIMER2_NS_BASE_ADDRESS                                           0x48002000
#define MEMMAP_MCU_TIMER2_NS_END_ADDRESS                                            0x48002FFF
#define MEMMAP_MCU_TIMER3_NS_BASE_ADDRESS                                           0x48003000
#define MEMMAP_MCU_TIMER3_NS_END_ADDRESS                                            0x48003FFF
#define MEMMAP_MCU_TIMER4_NS_BASE_ADDRESS                                           0x48004000
#define MEMMAP_MCU_TIMER4_NS_END_ADDRESS                                            0x48004FFF
#define MEMMAP_MCU_WD0_NS_BASE_ADDRESS                                              0x48006000
#define MEMMAP_MCU_WD0_NS_END_ADDRESS                                               0x48007FFF
#define MEMMAP_MCU_WD1_NS_BASE_ADDRESS                                              0x48008000
#define MEMMAP_MCU_WD1_NS_END_ADDRESS                                               0x48009FFF
#define MEMMAP_MCU_WD2_NS_BASE_ADDRESS                                              0x4800A000
#define MEMMAP_MCU_WD2_NS_END_ADDRESS                                               0x4800BFFF
#define MEMMAP_MCU_SYSCOUNT_CTRL_NS_BASE_ADDRESS                                    0x4800C000
#define MEMMAP_MCU_SYSCOUNT_CTRL_NS_END_ADDRESS                                     0x4800CFFF
#define MEMMAP_MCU_SYSCOUNT_FRM_NS_BASE_ADDRESS                                     0x4800D000
#define MEMMAP_MCU_SYSCOUNT_FRM_NS_END_ADDRESS                                      0x4800DFFF
#define MEMMAP_MCU_TIMER_SLOWCLK_NS_BASE_ADDRESS                                    0x4800E000
#define MEMMAP_MCU_TIMER_SLOWCLK_NS_END_ADDRESS                                     0x4800EFFF
#define MEMMAP_MCU_WD_SLOWCLK_NS_BASE_ADDRESS                                       0x4800F000
#define MEMMAP_MCU_WD_SLOWCLK_NS_END_ADDRESS                                        0x4800FFFF
#define MEMMAP_MCU_LCS_NS_BASE_ADDRESS                                              0x48010000
#define MEMMAP_MCU_LCS_NS_END_ADDRESS                                               0x48010FFF
#define MEMMAP_MCU_FC_NS_BASE_ADDRESS                                               0x48011000
#define MEMMAP_MCU_FC_NS_END_ADDRESS                                                0x48011FFF
#define MEMMAP_MCU_PPU_NS_BASE_ADDRESS                                              0x48012000
#define MEMMAP_MCU_PPU_NS_END_ADDRESS                                               0x48012FFF
#define MEMMAP_MCU_SECCTRL_NS_BASE_ADDRESS                                          0x48020000
#define MEMMAP_MCU_SECCTRL_NS_END_ADDRESS                                           0x48020FFF
#define MEMMAP_MCU_SYSCTRL_NS_BASE_ADDRESS                                          0x48021000
#define MEMMAP_MCU_SYSCTRL_NS_END_ADDRESS                                           0x48021FFF
#define MEMMAP_MCU_ADC_NS_BASE_ADDRESS                                              0x48022000
#define MEMMAP_MCU_ADC_NS_END_ADDRESS                                               0x48022FFF
#define MEMMAP_MCU_PVT_NS_BASE_ADDRESS                                              0x48023000
#define MEMMAP_MCU_PVT_NS_END_ADDRESS                                               0x48023FFF
#define MEMMAP_MCU_GBL_SEC_NS_BASE_ADDRESS                                          0x48024000
#define MEMMAP_MCU_GBL_SEC_NS_END_ADDRESS                                           0x48024FFF
#define MEMMAP_MCU_GBL_NS_BASE_ADDRESS                                              0x48025000
#define MEMMAP_MCU_GBL_NS_END_ADDRESS                                               0x48025FFF
#define MEMMAP_MCU_DSENSE_NS_BASE_ADDRESS                                           0x48026000
#define MEMMAP_MCU_DSENSE_NS_END_ADDRESS                                            0x48026FFF
#define MEMMAP_MCU_UART0_NS_BASE_ADDRESS                                            0x48030000
#define MEMMAP_MCU_UART0_NS_END_ADDRESS                                             0x48030FFF
#define MEMMAP_MCU_UART1_NS_BASE_ADDRESS                                            0x48031000
#define MEMMAP_MCU_UART1_NS_END_ADDRESS                                             0x48031FFF
#define MEMMAP_MCU_UART2_NS_BASE_ADDRESS                                            0x48032000
#define MEMMAP_MCU_UART2_NS_END_ADDRESS                                             0x48032FFF
#define MEMMAP_MCU_UART3_NS_BASE_ADDRESS                                            0x48033000
#define MEMMAP_MCU_UART3_NS_END_ADDRESS                                             0x48033FFF
#define MEMMAP_MCU_SPI_NS_BASE_ADDRESS                                              0x48034000
#define MEMMAP_MCU_SPI_NS_END_ADDRESS                                               0x48034FFF
#define MEMMAP_MCU_I2C0_NS_BASE_ADDRESS                                             0x48035000
#define MEMMAP_MCU_I2C0_NS_END_ADDRESS                                              0x48035FFF
#define MEMMAP_MCU_I2C1_NS_BASE_ADDRESS                                             0x48036000
#define MEMMAP_MCU_I2C1_NS_END_ADDRESS                                              0x48036FFF
#define MEMMAP_MCU_I3C_NS_BASE_ADDRESS                                              0x48037000
#define MEMMAP_MCU_I3C_NS_END_ADDRESS                                               0x48037FFF
#define MEMMAP_MCU_GPIO0_NS_BASE_ADDRESS                                            0x48038000
#define MEMMAP_MCU_GPIO0_NS_END_ADDRESS                                             0x48038FFF
#define MEMMAP_MCU_GPIO1_NS_BASE_ADDRESS                                            0x48039000
#define MEMMAP_MCU_GPIO1_NS_END_ADDRESS                                             0x48039FFF
#define MEMMAP_MCU_GPIO2_NS_BASE_ADDRESS                                            0x4803A000
#define MEMMAP_MCU_GPIO2_NS_END_ADDRESS                                             0x4803AFFF
#define MEMMAP_MCU_GPIO3_NS_BASE_ADDRESS                                            0x4803B000
#define MEMMAP_MCU_GPIO3_NS_END_ADDRESS                                             0x4803BFFF
#define MEMMAP_MCU_PDM_NS_BASE_ADDRESS                                              0x4803C000
#define MEMMAP_MCU_PDM_NS_END_ADDRESS                                               0x4803CFFF
#define MEMMAP_MCU_SPI_S_NS_BASE_ADDRESS                                            0x4803D000
#define MEMMAP_MCU_SPI_S_NS_END_ADDRESS                                             0x4803DFFF
#define MEMMAP_MCU_SPWM_NS_BASE_ADDRESS                                            0x48040000
#define MEMMAP_MCU_SPWM_NS_END_ADDRESS                                             0x48040FFF
#define MEMMAP_MCU_XSPI_PHY_NS_BASE_ADDRESS                                         0x48050000
#define MEMMAP_MCU_XSPI_PHY_NS_END_ADDRESS                                          0x48053FFF
#define MEMMAP_MCU_XSPI_CTRL_NS_BASE_ADDRESS                                        0x48050000
#define MEMMAP_MCU_XSPI_CTRL_NS_END_ADDRESS                                         0x48050FFF
#define MEMMAP_MCU_CAN0_NS_BASE_ADDRESS                                             0x48060000
#define MEMMAP_MCU_CAN0_NS_END_ADDRESS                                              0x48060FFF
#define MEMMAP_MCU_CAN1_NS_BASE_ADDRESS                                             0x48061000
#define MEMMAP_MCU_CAN1_NS_END_ADDRESS                                              0x48061FFF
#define MEMMAP_MCU_SDMA_S_BASE_ADDRESS                                              0x50000000
#define MEMMAP_MCU_SDMA_S_END_ADDRESS                                               0x50001FFF
#define MEMMAP_MCU_PDMA_S_BASE_ADDRESS                                              0x50004000
#define MEMMAP_MCU_PDMA_S_END_ADDRESS                                               0x50007FFF
#define MEMMAP_MCU_SPROT_OTP_S_BASE_ADDRESS                                         0x50010000
#define MEMMAP_MCU_SPROT_OTP_S_END_ADDRESS                                          0x50013FFF
#define MEMMAP_MCU_SPROT_MBOX_S_BASE_ADDRESS                                        0x50014000
#define MEMMAP_MCU_SPROT_MBOX_S_END_ADDRESS                                         0x50014FFF
#define MEMMAP_MCU_OTF_CRYPTO_S_BASE_ADDRESS                                        0x50015000
#define MEMMAP_MCU_OTF_CRYPTO_S_END_ADDRESS                                         0x50015FFF
#define MEMMAP_MCU_OTF_CACHE_S_BASE_ADDRESS                                         0x50016000
#define MEMMAP_MCU_OTF_CACHE_S_END_ADDRESS                                          0x50016FFF
#define MEMMAP_MCU_APP_CRYPTO_S_BASE_ADDRESS                                        0x50018000
#define MEMMAP_MCU_APP_CRYPTO_S_END_ADDRESS                                         0x5001BFFF
#define MEMMAP_MCU_APP_CRYPTO_RKEK_S_BASE_ADDRESS                                   0x5001C000
#define MEMMAP_MCU_APP_CRYPTO_RKEK_S_END_ADDRESS                                    0x5001CFFF
#define MEMMAP_MCU_TRNG_S_BASE_ADDRESS                                              0x5001D000
#define MEMMAP_MCU_TRNG_S_END_ADDRESS                                               0x5001DFFF
#define MEMMAP_MCU_MAIN_GPV_S_BASE_ADDRESS                                          0x50020000
#define MEMMAP_MCU_MAIN_GPV_S_END_ADDRESS                                           0x5002FFFF
#define MEMMAP_MCU_TIMER0_S_BASE_ADDRESS                                            0x58000000
#define MEMMAP_MCU_TIMER0_S_END_ADDRESS                                             0x58000FFF
#define MEMMAP_MCU_TIMER1_S_BASE_ADDRESS                                            0x58001000
#define MEMMAP_MCU_TIMER1_S_END_ADDRESS                                             0x58001FFF
#define MEMMAP_MCU_TIMER2_S_BASE_ADDRESS                                            0x58002000
#define MEMMAP_MCU_TIMER2_S_END_ADDRESS                                             0x58002FFF
#define MEMMAP_MCU_TIMER3_S_BASE_ADDRESS                                            0x58003000
#define MEMMAP_MCU_TIMER3_S_END_ADDRESS                                             0x58003FFF
#define MEMMAP_MCU_TIMER4_S_BASE_ADDRESS                                            0x58004000
#define MEMMAP_MCU_TIMER4_S_END_ADDRESS                                             0x58004FFF
#define MEMMAP_MCU_WD0_CTRL_S_BASE_ADDRESS                                          0x58006000
#define MEMMAP_MCU_WD0_CTRL_S_END_ADDRESS                                           0x58006FFF
#define MEMMAP_MCU_WD0_REF_S_BASE_ADDRESS                                           0x58007000
#define MEMMAP_MCU_WD0_REF_S_END_ADDRESS                                            0x58007FFF
#define MEMMAP_MCU_WD1_CTRL_S_BASE_ADDRESS                                          0x58008000
#define MEMMAP_MCU_WD1_CTRL_S_END_ADDRESS                                           0x58008FFF
#define MEMMAP_MCU_WD1_REF_S_BASE_ADDRESS                                           0x58009000
#define MEMMAP_MCU_WD1_REF_S_END_ADDRESS                                            0x58009FFF
#define MEMMAP_MCU_WD2_CTRL_S_BASE_ADDRESS                                          0x5800A000
#define MEMMAP_MCU_WD2_CTRL_S_END_ADDRESS                                           0x5800AFFF
#define MEMMAP_MCU_WD2_REF_S_BASE_ADDRESS                                           0x5800B000
#define MEMMAP_MCU_WD2_REF_S_END_ADDRESS                                            0x5800BFFF
#define MEMMAP_MCU_SYSCOUNT_CTRL_S_BASE_ADDRESS                                     0x5800C000
#define MEMMAP_MCU_SYSCOUNT_CTRL_S_END_ADDRESS                                      0x5800CFFF
#define MEMMAP_MCU_SYSCOUNT_FRM_S_BASE_ADDRESS                                      0x5800D000
#define MEMMAP_MCU_SYSCOUNT_FRM_S_END_ADDRESS                                       0x5800DFFF
#define MEMMAP_MCU_TIMER_SLOWCLK_S_BASE_ADDRESS                                     0x5800E000
#define MEMMAP_MCU_TIMER_SLOWCLK_S_END_ADDRESS                                      0x5800EFFF
#define MEMMAP_MCU_WD_SLOWCLK_S_BASE_ADDRESS                                        0x5800F000
#define MEMMAP_MCU_WD_SLOWCLK_S_END_ADDRESS                                         0x5800FFFF
#define MEMMAP_MCU_LCS_S_BASE_ADDRESS                                               0x58010000
#define MEMMAP_MCU_LCS_S_END_ADDRESS                                                0x58010FFF
#define MEMMAP_MCU_FC_S_BASE_ADDRESS                                                0x58011000
#define MEMMAP_MCU_FC_S_END_ADDRESS                                                 0x58011FFF
#define MEMMAP_MCU_PPU_S_BASE_ADDRESS                                               0x58012000
#define MEMMAP_MCU_PPU_S_END_ADDRESS                                                0x58012FFF
#define MEMMAP_MCU_SECCTRL_S_BASE_ADDRESS                                           0x58020000
#define MEMMAP_MCU_SECCTRL_S_END_ADDRESS                                            0x58020FFF
#define MEMMAP_MCU_SYSCTRL_S_BASE_ADDRESS                                           0x58021000
#define MEMMAP_MCU_SYSCTRL_S_END_ADDRESS                                            0x58021FFF
#define MEMMAP_MCU_ADC_S_BASE_ADDRESS                                               0x58022000
#define MEMMAP_MCU_ADC_S_END_ADDRESS                                                0x58022FFF
#define MEMMAP_MCU_PVT_S_BASE_ADDRESS                                               0x58023000
#define MEMMAP_MCU_PVT_S_END_ADDRESS                                                0x58023FFF
#define MEMMAP_MCU_GBL_SEC_S_BASE_ADDRESS                                           0x58024000
#define MEMMAP_MCU_GBL_SEC_S_END_ADDRESS                                            0x58024FFF
#define MEMMAP_MCU_GBL_S_BASE_ADDRESS                                               0x58025000
#define MEMMAP_MCU_GBL_S_END_ADDRESS                                                0x58025FFF
#define MEMMAP_MCU_DSENSE_S_BASE_ADDRESS                                            0x58026000
#define MEMMAP_MCU_DSENSE_S_END_ADDRESS                                             0x58026FFF
#define MEMMAP_MCU_UART0_S_BASE_ADDRESS                                             0x58030000
#define MEMMAP_MCU_UART0_S_END_ADDRESS                                              0x58030FFF
#define MEMMAP_MCU_UART1_S_BASE_ADDRESS                                             0x58031000
#define MEMMAP_MCU_UART1_S_END_ADDRESS                                              0x58031FFF
#define MEMMAP_MCU_UART2_S_BASE_ADDRESS                                             0x58032000
#define MEMMAP_MCU_UART2_S_END_ADDRESS                                              0x58032FFF
#define MEMMAP_MCU_UART3_S_BASE_ADDRESS                                             0x58033000
#define MEMMAP_MCU_UART3_S_END_ADDRESS                                              0x58033FFF
#define MEMMAP_MCU_SPI_S_BASE_ADDRESS                                               0x58034000
#define MEMMAP_MCU_SPI_S_END_ADDRESS                                                0x58034FFF
#define MEMMAP_MCU_I2C0_S_BASE_ADDRESS                                              0x58035000
#define MEMMAP_MCU_I2C0_S_END_ADDRESS                                               0x58035FFF
#define MEMMAP_MCU_I2C1_S_BASE_ADDRESS                                              0x58036000
#define MEMMAP_MCU_I2C1_S_END_ADDRESS                                               0x58036FFF
#define MEMMAP_MCU_I3C_S_BASE_ADDRESS                                               0x58037000
#define MEMMAP_MCU_I3C_S_END_ADDRESS                                                0x58037FFF
#define MEMMAP_MCU_GPIO0_S_BASE_ADDRESS                                             0x58038000
#define MEMMAP_MCU_GPIO0_S_END_ADDRESS                                              0x58038FFF
#define MEMMAP_MCU_GPIO1_S_BASE_ADDRESS                                             0x58039000
#define MEMMAP_MCU_GPIO1_S_END_ADDRESS                                              0x58039FFF
#define MEMMAP_MCU_GPIO2_S_BASE_ADDRESS                                             0x5803A000
#define MEMMAP_MCU_GPIO2_S_END_ADDRESS                                              0x5803AFFF
#define MEMMAP_MCU_GPIO3_S_BASE_ADDRESS                                             0x5803B000
#define MEMMAP_MCU_GPIO3_S_END_ADDRESS                                              0x5803BFFF
#define MEMMAP_MCU_PDM_S_BASE_ADDRESS                                               0x5803C000
#define MEMMAP_MCU_PDM_S_END_ADDRESS                                                0x5803CFFF
#define MEMMAP_MCU_SPI_S_S_BASE_ADDRESS                                             0x5803D000
#define MEMMAP_MCU_SPI_S_S_END_ADDRESS                                              0x5803DFFF
#define MEMMAP_MCU_SPWM_S_BASE_ADDRESS                                             0x58040000
#define MEMMAP_MCU_SPWM_S_END_ADDRESS                                              0x58040FFF
#define MEMMAP_MCU_XSPI_PHY_S_BASE_ADDRESS                                          0x58050000
#define MEMMAP_MCU_XSPI_PHY_S_END_ADDRESS                                           0x58053FFF
#define MEMMAP_MCU_XSPI_CTRL_S_BASE_ADDRESS                                         0x58050000
#define MEMMAP_MCU_XSPI_CTRL_S_END_ADDRESS                                          0x58050FFF
#define MEMMAP_MCU_CAN0_S_BASE_ADDRESS                                              0x58060000
#define MEMMAP_MCU_CAN0_S_END_ADDRESS                                               0x58060FFF
#define MEMMAP_MCU_CAN1_S_BASE_ADDRESS                                              0x58061000
#define MEMMAP_MCU_CAN1_S_END_ADDRESS                                               0x58061FFF
#define MEMMAP_MCU_MPC_ROM_S_BASE_ADDRESS                                           0x58080000
#define MEMMAP_MCU_MPC_ROM_S_END_ADDRESS                                            0x58080FFF
#define MEMMAP_MCU_MPC_XSPI_S_BASE_ADDRESS                                          0x58081000
#define MEMMAP_MCU_MPC_XSPI_S_END_ADDRESS                                           0x58081FFF
#define MEMMAP_MCU_SOC0_NS_BASE_ADDRESS                                             0xA0000000
#define MEMMAP_MCU_SOC0_NS_END_ADDRESS                                              0xAFFFFFFF
#define MEMMAP_MCU_SOC0_S_BASE_ADDRESS                                              0xB0000000
#define MEMMAP_MCU_SOC0_S_END_ADDRESS                                               0xBFFFFFFF
#define MEMMAP_MCU_SOC1_NS_BASE_ADDRESS                                             0xC0000000
#define MEMMAP_MCU_SOC1_NS_END_ADDRESS                                              0xCFFFFFFF
#define MEMMAP_MCU_SOC1_S_BASE_ADDRESS                                              0xD0000000
#define MEMMAP_MCU_SOC1_S_END_ADDRESS                                               0xDFFFFFFF

#define MEMMAP_USB_CTRL_NS_BASE_ADDRESS                                             0x40100000
#define MEMMAP_USB_CTRL_NS_END_ADDRESS                                              0x4010AFFF
#define MEMMAP_USB_PHY_NS_BASE_ADDRESS                                              0x4010B000
#define MEMMAP_USB_PHY_NS_END_ADDRESS                                               0x4010BFFF

#define MEMMAP_USB_CTRL_BASE_ADDRESS                                                0x50100000
#define MEMMAP_USB_CTRL_END_ADDRESS                                                 0x5010AFFF
#define MEMMAP_USB_PHY_BASE_ADDRESS                                                 0x5010B000
#define MEMMAP_USB_PHY_END_ADDRESS                                                  0x5010BFFF

#ifdef __cplusplus
}
#endif

#endif // _NEXUS_MEMMAP_H_
