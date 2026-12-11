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
 * \file 	 sl2610_device.c
 *
 * \brief	 This file contains Register and fields table (According to: aon_main_registers.h)
 *
 * \details  Structure defines for each register the values of its fields
 */


/*******************************************************************************
*                               Include files
*******************************************************************************/
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "syna_device.h"
#include "pinmux.h"
#include "soc.h"
#include "global.h"
#include "cpu_wrp.h"
#include "region_defs.h"
#include "FreeRTOS.h"
#include "clk.h"

#include "logger.h"

#if CONFIG_MODULE_UART_ENABLED
#include "uart.h"
#endif
#if CONFIG_MODULE_SPI_ENABLED
#include "spi.h"
#endif
#if CONFIG_MODULE_TIMER_ENABLED
#include "timer.h"
#endif
#if CONFIG_MODULE_WATCHDOG_ENABLED
#include "watchdog.h"
#include "watchdog_internal.h"
#endif

#if CONFIG_MODULE_I2C_ENABLED
#include "i2c.h"
#endif

#if CONFIG_MODULE_EMMC_ENABLED
#include "emmc.h"
#endif

#if CONFIG_MODULE_XSPI_FLASH_ENABLED
#include "xspi_init_params.h"
#include "xspic.h"
#endif

#if CONFIG_MODULE_IPC_V2_ENABLED
#include "ipc.h"
#endif

#if CONFIG_MODULE_I3C_ENABLED
#include "i3c.h"
#endif

#if CONFIG_MODULE_FC_ENABLED
#include "fc.h"
#endif

#if CONFIG_MODULE_I2S_ENABLED
#include "i2s.h"
#endif

#if CONFIG_MODULE_DMIC_ENABLED
#include "dmic.h"
#endif

#include "mcu_gbl_cfg.h"

/*******************************************************************************
*                               IRQ Table
*******************************************************************************/
typedef int (*irq_func_t)(unsigned int param);

typedef struct {
    irq_func_t handler;
    unsigned int param;
} soc_irq_entry_t;

static soc_irq_entry_t g_soc_irq_table[IRQ_NUMBER_OF_INTERRUPTS_ENTRIES];

int soc_register_handler(uint32_t irq, irq_func_t handler, unsigned int param)
{
    if (irq >= IRQ_NUMBER_OF_INTERRUPTS_ENTRIES) {
        return -1;
    }
    g_soc_irq_table[irq].handler = handler;
    g_soc_irq_table[irq].param = param;
    return 0;
}

void soc_irq_arch_init(void)
{
    const uint32_t lowest_prio = ((1UL << __NVIC_PRIO_BITS) - 1UL);

    NVIC_SetPriority(PendSV_IRQn, lowest_prio);
    NVIC_SetPriority(SysTick_IRQn, lowest_prio);
}

/*******************************************************************************
*                               Function Definitions
*******************************************************************************/

#if CONFIG_MODULE_DMIC_ENABLED
const dmic_cutoff_map_t dmic_cutoff_map[DMIC_CUTOFF_MAP_SIZE] = {
    { 384000, 18, 18, 0.5f     },
    { 384000, 15, 15, 3.75f    },
    { 384000, 14, 14, 7.5f     },
    { 384000, 13, 13, 15.0f    },
    { 384000, 12, 12, 30.0f    },
    { 384000, 11, 11, 60.0f    },
    { 384000, 10, 10, 120.0f   },
    { 384000, 8,  10, 299.0f   },
    { 384000, 8,  7,  714.0f   },
    { 384000, 6,  6,  1886.0f  },
    { 384000, 0,  14, 3.75f    },
    { 384000, 0,  10, 60.0f    },
    { 192000, 18, 18, 0.25f    },
    { 192000, 15, 15, 1.875f   },
    { 192000, 14, 14, 3.75f    },
    { 192000, 13, 13, 7.5f     },
    { 192000, 12, 12, 15.0f    },
    { 192000, 11, 11, 30.0f    },
    { 192000, 10, 10, 60.0f    },
    { 192000, 8,  10, 149.5f   },
    { 192000, 8,  7,  357.0f   },
    { 192000, 6,  6,  943.0f   },
    { 192000, 0,  14, 1.875f   },
    { 192000, 0,  10, 30.0f    },
    { 96000,  18, 18, 0.125f   },
    { 96000,  15, 15, 0.938f   },
    { 96000,  14, 14, 1.875f   },
    { 96000,  13, 13, 3.75f    },
    { 96000,  12, 12, 7.5f     },
    { 96000,  11, 11, 15.0f    },
    { 96000,  10, 10, 30.0f    },
    { 96000,  8,  10, 74.75f   },
    { 96000,  8,  7,  178.5f   },
    { 96000,  6,  6,  471.5f   },
    { 96000,  0,  14, 0.938f   },
    { 96000,  0,  10, 15.0f    },
    { 48000,  18, 18, 0.062f   },
    { 48000,  15, 15, 0.469f   },
    { 48000,  14, 14, 0.938f   },
    { 48000,  13, 13, 1.875f   },
    { 48000,  12, 12, 3.75f    },
    { 48000,  11, 11, 7.5f     },
    { 48000,  10, 10, 15.0f    },
    { 48000,  8,  10, 37.375f  },
    { 48000,  8,  7,  89.25f   },
    { 48000,  6,  6,  235.75f  },
    { 48000,  0,  14, 0.469f   },
    { 48000,  0,  10, 7.5f     },
    { 24000,  18, 18, 0.031f   },
    { 24000,  15, 15, 0.234f   },
    { 24000,  14, 14, 0.469f   },
    { 24000,  13, 13, 0.938f   },
    { 24000,  12, 12, 1.875f   },
    { 24000,  11, 11, 3.75f    },
    { 24000,  10, 10, 7.5f     },
    { 24000,  8,  10, 18.688f  },
    { 24000,  8,  7,  44.625f  },
    { 24000,  6,  6,  117.875f },
    { 24000,  0,  14, 0.234f   },
    { 24000,  0,  10, 3.75f    },
};

const dmicSampleRateMap_t dmic_sample_rate_map[SAMPLE_RATE_TABLE_LEN] = {
    /* Divider = 1 */
    { 6153846, 1, 6153846, 16, 384000 },
    { 6153846, 1, 6153846, 32, 192000 },
    { 6153846, 1, 6153846, 64, 96000  },
    /* Divider = 2 => Derived DMIC = 3.072 MHz */
    { 6153846, 2, 3072000, 16, 192000 },
    { 6153846, 2, 3072000, 32, 96000  },
    { 6153846, 2, 3072000, 64, 48000  },
    /* Divider = 1 */
    { 3070000, 1, 3070000, 16, 192000 },
    { 3070000, 1, 3070000, 32, 96000  },
    { 3070000, 1, 3070000, 64, 48000  },
    /* Divider = 2 => Derived DMIC = 1.535 MHz */
    { 3070000, 2, 1535000, 16, 96000  },
    { 3070000, 2, 1535000, 32, 48000  },
    { 3070000, 2, 1535000, 64, 24000  },
    /* Divider = 6 => Derived DMIC = 1.024 MHz */
    { 6153846, 6, 1024000, 64, 16000  },
    /* Divider = 3 => Derived DMIC = 1.024 MHz */
    { 3070000, 3, 1024000, 64, 16000  },
    /* Divider = 12 => Derived DMIC = 0.512 MHz */
    { 6153846, 12, 512000, 64, 8000   },
    /* Divider = 6 => Derived DMIC = 0.512 MHz */
    { 3070000, 6, 512000, 64, 8000    }
};
#endif

#if CONFIG_MODULE_FC_ENABLED
const uint32_t FC0_IRQ_LIST[] = {
    FC_INTR0_IRQn,  FC_INTR1_IRQn,  FC_INTR2_IRQn,  FC_INTR3_IRQn,
    FC_INTR4_IRQn,  FC_INTR5_IRQn,  FC_INTR6_IRQn,  FC_INTR7_IRQn,
    FC_INTR8_IRQn,  FC_INTR9_IRQn,  FC_INTR10_IRQn, FC_INTR11_IRQn,
    FC_INTR12_IRQn, FC_INTR13_IRQn, FC_INTR14_IRQn, FC_INTR15_IRQn
};
#endif

#if ( configUSE_TICKLESS_IDLE == 2 )
/**
* @brief Allow Free RTOS to enter WFI state
* @see See documentation in pwr_mng.h for more details */
void mcu_active_sleep(uint32_t expected_idle_time)
{
    clk_init_tree(CLK_PLL_CFG_BYPASS);
    SystemCoreClockUpdate();
}

void mcu_restore_cpu_clk(uint32_t expected_idle_time)
{
    clk_init_tree(CLK_PLL_CFG_MID_PLUS);
    SystemCoreClockUpdate();
}
#endif /* configUSE_TICKLESS_IDLE */

/* Delay helper */
void delay_us(uint32_t us) /* in virtual world */
 {
     uint32_t clk_freq;
     uint32_t cycles_per_us;

     clk_get_rate(CPU_CNT_CLK, &clk_freq);
     cycles_per_us = (clk_freq) / 1000000UL;
     while (us--) {
         for (volatile uint32_t i = 0; i < cycles_per_us; i++) {
             __asm__ __volatile__("nop");
         }
     }
 }

#if defined(CONFIG_MODULE_LP_DISP_ENABLED) && CONFIG_MODULE_LP_DISP_ENABLED
extern void LCDC_IRQ_Handler(void);

ISR_CODE void PERIF_DISP_IRQ_Handler(void)
{
    LCDC_IRQ_Handler();
}

int32_t disp_addr_xlat(uint32_t mcu_addr, uint32_t *soc_addr)
{
    if (soc_addr == NULL) {
        return -1;
    }

    if ((mcu_addr & LP_DISP_DDR_MCU_BASE) == LP_DISP_DDR_MCU_BASE)
        *soc_addr = mcu_addr - LP_DISP_DDR_MCU_BASE;
    else if ((mcu_addr & LP_DISP_XSPI_MCU_BASE) == LP_DISP_XSPI_MCU_BASE)
        *soc_addr = (mcu_addr - LP_DISP_XSPI_MCU_BASE) + LP_DISP_XSPI_SOC_BASE;
    else if ((mcu_addr & LP_DISP_DTCM_MCU_BASE) == LP_DISP_DTCM_MCU_BASE)
        *soc_addr = (mcu_addr - LP_DISP_DTCM_MCU_BASE) + LP_DISP_DTCM_SOC_BASE;
    else if ((mcu_addr & LP_DISP_ITCM_MCU_BASE) == LP_DISP_ITCM_MCU_BASE)
        *soc_addr = (mcu_addr - LP_DISP_ITCM_MCU_BASE) + LP_DISP_ITCM_SOC_BASE;
    else
        return -1;

    return 0;
}
#endif

/*******************************************************************************
* Function Name: software_reset
******************************************************************************
*
* Performs a software reset on the specified peripheral by asserting the reset
* bit, waiting for the reset status to be set, and then clearing the bit.
*
* \param reset_bit
* Bit position indicating which peripheral to reset. If `INVALID_RST_BIT`,
* the function exits without performing any action.
*
* \return void
*
*******************************************************************************/

static void software_reset(int8_t reset_bit)
{

    /* TODO: SL2610 */
    return;
}

/**
 * @brief Check the PLL bypass configuration
 *
 * @details Reads the boot strap register to determine the configured PLL bypass state.
 *          The PLL bypass state determines whether the PLL is bypassed or not.
 *
 * @return PLL bypass value from the boot strap register
 * @retval 0x1 PLL bypass enabled
 * @retval 0x0 PLL bypass disabled
 */
uint32_t check_pll_bypass()
{
    return HW_REG_FIELD_READ(GLOBAL_SEC_BASE_ADDRESS, MCU_GBL_CFG_SEC_BOOT_STRAP, PLL_BYPASS);
}

/**
 * @brief Check the boot source configuration
 *
 * @details Reads the boot strap register to determine the configured boot source.
 *          The boot source determines whether the system should boot from flash,
 *          eMMC, or other configured sources.
 *
 * @return Boot source value from the boot strap register
 * @retval 0x0 Boot from USB-CDC
 * @retval 0x1 Boot from SPI_NOR
 * @retval 0x2 Boot from eMMC
 * @retval 0x3 Boot from SPI_NAND
 * @retval Other values for different boot sources
 */
boot_src_t read_boot_src(void)
{
    /* boot source mask */
    uint32_t boot_src = hw_reg_read(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_BOOT_STRAP_OFFSET) & 0x03;

    switch (boot_src) {
        case 0x1:
            return BOOT_SRC_SPI_NOR;
        case 0x2:
            return BOOT_SRC_EMMC;
        case 0x3:
            return BOOT_SRC_SPI_NAND;
        default:
           return BOOT_SRC_USB_CDC;
    }

}

/**
 * @brief Read the software strap (boot strap) register.
 *
 * @details Performs a volatile 32-bit read of the chip control "bootStrap"
 * register located in the SOC register region. The raw register value is
 * masked with `MSK32Gbl_bootStrap_softwareStrap` to extract only the
 * software-configurable strap bits which indicate board/platform revision
 * or other boot-time configuration set by software or strapping logic.
 *
 * @return The masked 32-bit software strap value.
 */
uint32_t read_sw_strap(void)
{
    /* read SW_STRAP to understand current platform revision */
    return *(volatile uint32_t *)SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_bootStrap) & MSK32Gbl_bootStrap_softwareStrap;
}

/*************************************************************************************************/

/*******************************************************************************
*                               Array Definition
*******************************************************************************/
/**
* \brief Two dimensional array which defines the field value for each register
*/

const uint32_t registers_fields_table[PINMUX_BALL_NAME_LAST][REGISTER_FIELDS] =
{
/*  ball_num	module_GLOBAL_BASE_ADDRESS	register_offset	   field_offset	  control_register_offset    pinmux_reset_val */
    {GPIO31, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS__SM_GPIO31_POS, GLOBAL_MCU_GBL_SM_GPIO31CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS__SM_GPIO31_RESET},
    {GPIO32, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS__SM_GPIO32_POS, GLOBAL_MCU_GBL_SM_GPIO32CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS__SM_GPIO32_RESET},
    {GPIO33, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS__SM_GPIO33_POS, GLOBAL_MCU_GBL_SM_GPIO33CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS__SM_GPIO33_RESET},
    {GPIO34, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS__SM_GPIO34_POS, GLOBAL_MCU_GBL_SM_GPIO34CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS__SM_GPIO34_RESET},
    {GPIO35, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS__SM_GPIO35_POS, GLOBAL_MCU_GBL_SM_GPIO35CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS__SM_GPIO35_RESET},
    {GPIO36, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS__SM_GPIO36_POS, GLOBAL_MCU_GBL_SM_GPIO36CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS__SM_GPIO36_RESET},
    {GPIO37, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS__SM_GPIO37_POS, GLOBAL_MCU_GBL_SM_GPIO37CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS__SM_GPIO37_RESET},
    {GPIO38, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS__SM_GPIO38_POS, GLOBAL_MCU_GBL_SM_GPIO38CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS__SM_GPIO38_RESET},
    {GPIO3, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS_OFFSET,  GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS__SM_GPIO3_POS, GLOBAL_MCU_GBL_SM_GPIO3CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS__SM_GPIO3_RESET},
    {GPIO4, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS_OFFSET,  GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS__SM_GPIO4_POS, GLOBAL_MCU_GBL_SM_GPIO4CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS__SM_GPIO4_RESET},
    {GPIO5, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1_OFFSET , GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1__SM_GPIO5_POS, GLOBAL_MCU_GBL_SM_GPIO5CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1__SM_GPIO5_RESET},
    {GPIO6, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1_OFFSET , GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1__SM_GPIO6_POS, GLOBAL_MCU_GBL_SM_GPIO6CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1__SM_GPIO6_RESET},
    {GPIO9, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1_OFFSET , GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1__SM_GPIO9_POS, GLOBAL_MCU_GBL_SM_GPIO9CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1__SM_GPIO9_RESET},
    {GPIO10, GLOBAL_BASE_ADDRESS,GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1_OFFSET , GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1__SM_GPIO10_POS, GLOBAL_MCU_GBL_SM_GPIO10CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1__SM_GPIO10_RESET},
    {GPIO11, GLOBAL_BASE_ADDRESS,GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1_OFFSET , GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1__SM_GPIO11_POS, GLOBAL_MCU_GBL_SM_GPIO11CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1__SM_GPIO11_RESET},
    {GPIO30, GLOBAL_BASE_ADDRESS,GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1_OFFSET , GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1__SM_GPIO30_POS, GLOBAL_MCU_GBL_SM_GPIO30CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1__SM_GPIO30_RESET},
    {GPIO29, GLOBAL_BASE_ADDRESS,GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1_OFFSET , GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1__SM_GPIO29_POS, GLOBAL_MCU_GBL_SM_GPIO29CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1__SM_GPIO29_RESET},
    {GPIO28, GLOBAL_BASE_ADDRESS,GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1_OFFSET , GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1__SM_GPIO28_POS, GLOBAL_MCU_GBL_SM_GPIO28CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1__SM_GPIO28_RESET},
    {GPIO27, GLOBAL_BASE_ADDRESS,GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1_OFFSET , GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1__SM_GPIO27_POS, GLOBAL_MCU_GBL_SM_GPIO27CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1__SM_GPIO27_RESET},
    {GPIO26, GLOBAL_BASE_ADDRESS,GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1_OFFSET , GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1__SM_GPIO26_POS, GLOBAL_MCU_GBL_SM_GPIO26CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS1__SM_GPIO26_RESET},
    {GPIO25, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2__SM_GPIO25_POS, GLOBAL_MCU_GBL_SM_GPIO25CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2__SM_GPIO25_RESET},
    {GPIO24, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2__SM_GPIO24_POS, GLOBAL_MCU_GBL_SM_GPIO24CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2__SM_GPIO24_RESET},
    {GPIO23, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2__SM_GPIO23_POS, GLOBAL_MCU_GBL_SM_GPIO23CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2__SM_GPIO23_RESET},
    {GPIO22, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2__SM_GPIO22_POS, GLOBAL_MCU_GBL_SM_GPIO22CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2__SM_GPIO22_RESET},
    {GPIO21, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2__SM_GPIO21_POS, GLOBAL_MCU_GBL_SM_GPIO21CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2__SM_GPIO21_RESET},
    {GPIO20, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2__SM_GPIO20_POS, GLOBAL_MCU_GBL_SM_GPIO20CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2__SM_GPIO20_RESET},
    {GPIO19, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2__SM_GPIO19_POS, GLOBAL_MCU_GBL_SM_GPIO19CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2__SM_GPIO19_RESET},
    {GPIO18, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2__SM_GPIO18_POS, GLOBAL_MCU_GBL_SM_GPIO18CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2__SM_GPIO18_RESET},
    {GPIO17, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2__SM_GPIO17_POS, GLOBAL_MCU_GBL_SM_GPIO17CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2__SM_GPIO17_RESET},
    {GPIO15, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2__SM_GPIO15_POS, GLOBAL_MCU_GBL_SM_GPIO15CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS2__SM_GPIO15_RESET},
    {GPIO14, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3__SM_GPIO14_POS, GLOBAL_MCU_GBL_SM_GPIO14CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3__SM_GPIO14_RESET},
    {GPIO16, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3__SM_GPIO16_POS, GLOBAL_MCU_GBL_SM_GPIO16CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3__SM_GPIO16_RESET},
    {GPIO13, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3__SM_GPIO13_POS, GLOBAL_MCU_GBL_SM_GPIO13CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3__SM_GPIO13_RESET},
    {GPIO12, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3__SM_GPIO12_POS, GLOBAL_MCU_GBL_SM_GPIO12CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3__SM_GPIO12_RESET},
    {GPIO8, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3__SM_GPIO8_POS, GLOBAL_MCU_GBL_SM_GPIO8CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3__SM_GPIO8_RESET},
    {GPIO7, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3__SM_GPIO7_POS, GLOBAL_MCU_GBL_SM_GPIO7CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3__SM_GPIO7_RESET},
    {GPIO2, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3__SM_GPIO2_POS, GLOBAL_MCU_GBL_SM_GPIO2CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3__SM_GPIO2_RESET},
    {GPIO1, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3__SM_GPIO1_POS, GLOBAL_MCU_GBL_SM_GPIO1CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3__SM_GPIO1_RESET},
    {GPIO0, GLOBAL_BASE_ADDRESS, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3__SM_GPIO0_POS, GLOBAL_MCU_GBL_SM_GPIO0CNTL_OFFSET, GLOBAL_MCU_GBL_MCU_PINMUX_CNTL_BUS3__SM_GPIO0_RESET},
};

/**
 * \brief SoC power-control register table.
 *
 * \details This table contains a sequence of register addresses and values
 * used to transition the SoC into a low-power / power-off configuration
 * and to restore it back to the previous state.
 */
static reg_write_t soc_pwr_cfg[] = {
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_npu_pwr_ctrl), 0x2},   /* ##LPDISPLAY## 2. NPU OFF: D7E10158=3 D7E10158=2 */
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_gfx3D_pwr_ctrl), 0x2},   /* ##LPDISPLAY## 2. NPU OFF: D7E10158=3 D7E10158=2 */
    // {0xD7E30084, 0x0},   /* ##LPDISPLAY## 4. CPU1 OFF, isolated */
    // {0xD7E30080, 0x0},   /* ##LPDISPLAY## 5. CPU0 OFF, isolated */
    {SOCREG_REGION(ACPU_REG + CPU_WRP_PLL_REG_CTRLA_OFFSET), 0x1},   /* ##LPDISPLAY## 6. CPU PLL OFF */
    {SOCREG_REGION(MCTRLSS_REG + CPU_WRP_CPU_REG_CPUCLKDIVSEL__DSU_POS), 0x1},   /* ##LPDISPLAY## 6. CPU PLL OFF */
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_sysPll_1), 0x1},   /* ##LPDISPLAY## 8. SYSPLL1 OFF */
    {0xD7E10224, 0x1},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_clkEnable), 0x400}, /* ##LPDISPLAY## 9. PERIF Clocks OFF */
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_apbCoreClk), 0x228}, /* ##LPDISPLAY## 10. Gbl_apbCoreClk_ctrl */
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_topStickyResetN), 0x003}, /* ##LPDISPLAY## 12. GPU - NPU */
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_gpuClk), 0x128},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_npuClk), 0x128},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_cpufastRefClk), 0x0a8}, /* ##LPDISPLAY## 14. CPU PLL */
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_avio_dphyrxtxescClk), 0x128}, /* ##LPDISPLAY## 15. Gbl_avio_dphyrxtxescClk_ctrl */
    {SOCREG_REGION(CHIP_CTRL_REG + BA_Gbl_perifResetStatus_usb0SyncReset), 0x0fc}, /* ##LPDISPLAY## 16. usbSyncReset */
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_aioSysClk), 0x128}, /* ##LPDISPLAY## 17. Gbl_aioSysClk_ctrl */
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_cpufastRefClk), 0x0A8},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_memfastRefClk), 0x0A8},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_perifSysClk), 0x128},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_apbCoreClk), 0x228},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_sd0Clk), 0x228},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_atbClk), 0x068},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_emmcClk), 0x128},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_sd0Clk), 0x228},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_sd1Clk), 0x228},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_gethRgmiiClk), 0x128},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_gethRgmii1Clk), 0x128},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_ge0_ptp_refClk), 0x088},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_ge1_ptp_refClk), 0x088},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_gpuClk), 0x128},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_npuClk), 0x128},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_aioSysClk), 0x128},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_avio_lcdc2ScanClk), 0x128},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_avio_ipiClk), 0x128},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_avio_pClk), 0x228},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_avio_dphyrxtxescClk), 0x228},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_avioFpllClk), 0x128},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_avio_rx_scanbyteClk), 0x128},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_avio_rx_scantestClk), 0x228},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_usb2TestClk), 0x2A8},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_usb2TestClk480mGroup0), 0x2A8},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_usb2TestClk480mGroup1), 0x2A8},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_usb2TestClk480mGroup2), 0x2A8},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_usb2TestClk100mGroup0), 0x2A8},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_usb2TestClk100mGroup1), 0x2A8},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_usb2TestClk100mGroup2), 0x2A8},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_usb2TestClk100mGroup3), 0x2A8},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_perifTestClk125mGroup0), 0x2A8},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_perifTestClk200mGroup0), 0x2A8},
    {SOCREG_REGION(CHIP_CTRL_REG + RA_Gbl_perifTestClk200mGroup1), 0x2A8},
};

/*******************************************************************************
*                               Function Definitions
*******************************************************************************/
/**
 * \brief Store current SoC register values used for power control.
 *
 * \details Iterates the `soc_pwr_cfg[]` table and reads the current value
 * of each register address via `hw_reg_read()`, saving the result into the
 * corresponding `restore_val` field. These saved values can later be
 * restored to bring the SoC back to its prior state.
 */
void asoc_chip_ctrl_store(void)
{
    unsigned int i;

    for (i = 0U; i < sizeof(soc_pwr_cfg)/sizeof(soc_pwr_cfg[0]); ++i) {
        soc_pwr_cfg[i].restore_val = hw_reg_read(soc_pwr_cfg[i].addr);
    }
}

/**
 * \brief Restore SoC power-control registers from saved values.
 *
 * \details Writes the previously stored `restore_val` for each entry in
 * the `soc_pwr_cfg[]` table back to its register address using
 * `hw_reg_write()`. This function is intended to re-enable or restore
 * register state after a low-power sequence when `asoc_chip_ctrl_store()`
 * was called earlier.
 */
void asoc_chip_ctrl_poweron(void)
{
    unsigned int i;

    for (i = 0U; i < sizeof(soc_pwr_cfg)/sizeof(soc_pwr_cfg[0]); ++i) {
        hw_reg_write(soc_pwr_cfg[i].addr, soc_pwr_cfg[i].restore_val);
    }
}

/**
 * \brief Apply SoC power-off register configuration.
 *
 * \details Writes the low-power `val` for each entry in `soc_pwr_cfg[]`
 * to the corresponding register address using `hw_reg_write()`. These
 * register writes implement the SoC-level configuration required to
 * transition the chip into a reduced-power or powered-off state.
 */
void asoc_chip_ctrl_poweroff(void)
{
    unsigned int i;

    for (i = 0U; i < sizeof(soc_pwr_cfg)/sizeof(soc_pwr_cfg[0]); ++i) {
        hw_reg_write(soc_pwr_cfg[i].addr, soc_pwr_cfg[i].val);
    }
}

/**
 * Retrieves the index of the pin name from the registers_fields_table
 * \return index of the specific pin
 */

 int16_t pinmux_soc_get_pin_index(pinmux_pin_name_en pin_name)
 {
    uint16_t pin_index;

    for (pin_index = 0; pin_index < PINMUX_BALL_NAME_LAST; pin_index++) {
        if ((pinmux_pin_name_en)registers_fields_table[pin_index][0] == pin_name) {
	        return pin_index;
        }
    }

    return PINMUX_ERROR_PIN_NOT_AVAILABLE;
 }

 /**
  * Retrieves the registers address for configuring electrical characteristics of the specific pin
  * \param pin_index pin_index for which to get the register address
  * \return uint32_t register address of the pin
 */

 uint32_t pinmux_soc_get_elec_config_reg_addr(int16_t pin_index)
 {
    if(pin_index < 0 && pin_index >= PINMUX_BALL_NAME_LAST) {
        return PINMUX_ERROR_PIN_NOT_AVAILABLE;
    }
    return registers_fields_table[pin_index][MOD_BASE_ADDR] + \
	       registers_fields_table[pin_index][CONTROL_REG_OFFSET];
 }

 /**
  * Retrieves the registers address of the specific pin
  * \param pin_index pin_index for which to get the register address
  * \return uint32_t register address of the pin
 */

  uint32_t pinmux_soc_get_register_addr(int16_t pin_index)
 {
    if(pin_index < 0 && pin_index >= PINMUX_BALL_NAME_LAST) {
        return PINMUX_ERROR_PIN_NOT_AVAILABLE;
    }
    return registers_fields_table[pin_index][MOD_BASE_ADDR] + \
	           registers_fields_table[pin_index][REG_OFFSET];
 }

 /**
  * Retrieves the field offset of the specific pin
  * \param pin_index pin_index for which to get the field offset
  * \return uint32_t field offset of the pin
 */
 uint32_t pinmux_soc_get_field_offset(int16_t pin_index)
 {
    if(pin_index < 0 && pin_index >= PINMUX_BALL_NAME_LAST) {
        return PINMUX_ERROR_PIN_NOT_AVAILABLE;
    }
    return registers_fields_table[pin_index][FIELD_OFFSET];
 }

/**
 * Stub implementation for configuring a SWIRE pad.
 *
 * This function is provided as a placeholder on SoCs that do not support
 * SWIRE pads (for example, SL2610). Since SWIRE functionality is not
 * available on such platforms, this API does not perform any pin
 * configuration and always returns an error.
 *
 * \param pin
 * SWIRE pad identifier (unused on unsupported platforms).
 *
 * \param function
 * Requested pin function (unused on unsupported platforms).
 *
 * \return uint32_t
 * Always returns PINMUX_ERROR_PIN_NOT_AVAILABLE to indicate that SWIRE
 * functionality is not supported on this SoC.
 */
uint32_t pinmux_set_swire_pin(pinmux_pin_name_en pin, pinmux_functions_en function)
{
    return PINMUX_ERROR_PIN_NOT_AVAILABLE;
}
/*************************************************************************************************/

/****************************************************************************************
 *                                    EMMC Section
****************************************************************************************/

#if CONFIG_MODULE_EMMC_ENABLED

static void emmc_set_default_clk(void)
{
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_sysPll_0) + MCU_PLL_CFG_CTRLA_OFFSET, 0x00000010);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_sysPll_0) + MCU_PLL_CFG_CTRLC_OFFSET, 0x00000001);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_sysPll_0) + MCU_PLL_CFG_CTRLD_OFFSET, 0x0000001F);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_sysPll_0) + MCU_PLL_CFG_CTRLE_OFFSET, 0x00000000);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_sysPll_0) + MCU_PLL_CFG_CTRLF_OFFSET, 0x00000001);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_sysPll_0) + MCU_PLL_CFG_CTRLG_OFFSET, 0x00000003);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_cfgClk), 0x00000229);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_hpcClk), 0x000000A9);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_avioSysClk), 0x00000128);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_emmcClk), 0x00000129);
}

/** \brief Enable clocks for this instance (SoC global in this platform). */
static uint32_t emmc_clock_enable()
{
    uint32_t reg_val;
    reg_val = *(volatile uint32_t *)SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_clkEnable);
    reg_val |= (1u << LSb32Gbl_clkEnable_emmcSysClkEn);
    *(volatile uint32_t *)SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_clkEnable) = reg_val;
    *(volatile uint32_t *)SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_emmcClk) = 0x129u;
    return 0u;
}

/** \brief Reset the eMMC host. */
static uint32_t emmc_host_reset()
{
    *(volatile uint32_t *)(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS) + RA_Gbl_perifReset) = MSK32Gbl_perifReset_emmcSyncReset;
    *(volatile uint32_t *)(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS) + RA_Gbl_perifReset) = 0u;
    return 0u;
}

/**
 * @brief Setup eMMC pinmux configuration
 */
static void emmc_setup_pinmux(void)
{
#if 0
	/*  fix me please
    UINT_T addr, value;
    LOG_INFO(LOG_MOD_EMMC,"setup pinmux\n");
    pinmux_write(0, E_NAND_CEn,1);    /* EMMC_RSTn */
    pinmux_write(0, E_NAND_IO4, 1); /* DATA4 */
    pinmux_write(0, E_NAND_IO5, 1); /* DATA5 */
    pinmux_write(0, E_NAND_IO6, 1); /* DATA6 */
    pinmux_write(0, E_NAND_IO7, 1); /* DATA7 */
    pinmux_write(0, E_NAND_WPn, 1); /* EMMC_CLK */
    pinmux_write(0, E_NAND_RDY, 1); /* EMMC_CMD */
    pinmux_write(0, E_NAND_IO0, 1); /* DATA0 */
    pinmux_write(0, E_NAND_IO1, 1); /* DATA1 */
    pinmux_write(0, E_NAND_IO2, 1); /* DATA2 */
    pinmux_write(0, E_NAND_IO3, 1); /* DATA3 */
    addr = MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_PERIF +
           RA_PERIF_PXBAR_ASIB_SEL;

    BFM_HOST_Bus_Read32(addr, &value);
    value |= MSK32PERIF_PXBAR_ASIB_SEL_NAND_EMMC;
    BFM_HOST_Bus_Write32(addr, value);
#endif
}

/*******************************************************************************
* Function Name: emmc_soc_init
******************************************************************************
* Initialise and reset eMMC peripherals at the SOC level.
* This function performs a software reset of the eMMC host controller, and
* enables the necessary clocks for eMMC operation.
* \param id
* \return void
*******************************************************************************/
void emmc_soc_init()
{
    emmc_set_default_clk();
    *(volatile uint32_t *)SOCREG_REGION(MEMMAP_SOC_REG_BASE_ADDRESS + SOC_PROTOR_SECUREEMMC_SEAXI_OFFSET) = 0x5u;
    *(volatile uint32_t *)(0x58020000u + 0x003Cu) = 0x0u;
    NVIC_DisableIRQ(SOC2MCU_EMMC_IRQn);
    NVIC_ClearPendingIRQ(SOC2MCU_EMMC_IRQn);
    emmc_host_reset();
    emmc_clock_enable();
    emmc_intr_enable(EMMC_INSTANCE_0, true);
    emmc_setup_pinmux();
}

/*******************************************************************************
* Function Name: PERIF_EMMC_Handler
****************************************************************************//**
*
* Interrupt service routine for EMMC.
* Invokes the common EMMC ISR with EMMC0 instance.
*
* \return void
*
*******************************************************************************/
ISR_CODE void PERIF_EMMC_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[SOC2MCU_EMMC_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}
#endif


#if CONFIG_MODULE_UART_ENABLED
/****************************************************************************************
 *                                    UART Section
****************************************************************************************/

/*******************************************************************************
* Function Name: PERIF_UART0_Handler
********************************************************************************
*
* Interrupt service routine for UART0.
* Invokes the common UART ISR with UART0 instance.
*
* \return void
*
*******************************************************************************/
ISR_CODE void PERIF_UART0_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_UART0_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/*******************************************************************************
* Function Name: PERIF_UART1_Handler
********************************************************************************
*
* Interrupt service routine for UART1.
* Invokes the common UART ISR with UART1 instance.
*
* \return void
*
*******************************************************************************/
ISR_CODE void PERIF_UART1_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_UART1_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/*******************************************************************************
* Function Name: PERIF_UART2_Handler
********************************************************************************
*
* Interrupt service routine for UART2.
* Invokes the common UART ISR with UART2 instance.
*
* \return void
*
*******************************************************************************/
ISR_CODE void PERIF_UART2_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_UART2_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}
/*******************************************************************************
* Function Name: PERIF_UART3_Handler
********************************************************************************
*
* Interrupt service routine for UART3.
* Invokes the common UART ISR with UART3 instance.
*
* \return void
*
*******************************************************************************/
ISR_CODE void PERIF_UART3_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_UART3_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/*******************************************************************************
* Function Name: uart_soc_init
********************************************************************************
*
* Initializes the UART hardware clocks and performs a software reset for the
* specified UART instance. This function enables the configuration and core
* clocks necessary for UART operation.
*
* \param id
* UART instance identifier (e.g., UART0, UART1, UARTLP).
*
* \return void
*
*******************************************************************************/
void uart_soc_init(uart_instance_en id)
{
    switch (id)
    {
        case UART0:
            /* software_reset(GLOBAL_APB_PERIF_RST__UART0_SYNC_RST_POS); */	/* reset the device*/
            clk_enable(CLK_CFG_UART0);
            break;

        case UART1:
            /* software_reset(GLOBAL_APB_PERIF_RST__UART1_SYNC_RST_POS); */	/* reset the device*/
            clk_enable(CLK_CFG_UART1);
            break;

        case UART2:
            /* software_reset(GLOBAL_APB_PERIF_RST__UART1_SYNC_RST_POS); */	/* reset the device*/
            clk_enable(CLK_CFG_UART2);
            break;

        case UART3:
            /* software_reset(GLOBAL_APB_PERIF_RST__UART1_SYNC_RST_POS); */	/* reset the device*/
            clk_enable(CLK_CFG_UART3);
            break;

        default:
            return;
    }
}

/*******************************************************************************
* Function Name: uart_soc_deinit
******************************************************************************
*
* Deinitializes the specified UART instance by disabling the UART clocks and
* performing a software reset. This releases the UART hardware and reduces
* power consumption.
*
* \param id
* UART instance identifier (e.g., UART0, UART1, UARTLP).
*
* \return void
*
*******************************************************************************/
void uart_soc_deinit(uart_instance_en id)
{
        switch (id)
    {
        case UART0:
            /* software_reset(GLOBAL_APB_PERIF_RST__UART0_SYNC_RST_POS); */	/* reset the device*/
            clk_disable(CLK_CFG_UART0);
            break;

        case UART1:
            /* software_reset(GLOBAL_APB_PERIF_RST__UART1_SYNC_RST_POS); */	/* reset the device*/
            clk_disable(CLK_CFG_UART1);
            break;

        case UART2:
            /* software_reset(GLOBAL_APB_PERIF_RST__UART1_SYNC_RST_POS); */	/* reset the device*/
            clk_disable(CLK_CFG_UART2);
            break;

        case UART3:
            /* software_reset(GLOBAL_APB_PERIF_RST__UART1_SYNC_RST_POS); */	/* reset the device*/
            clk_disable(CLK_CFG_UART3);
            break;

        default:
            return;
    }
}

#endif /* CONFIG_MODULE_UART_ENABLED */
/*************************************************************************************************/

#if CONFIG_MODULE_SPI_ENABLED
/****************************************************************************************
 *                                    SPI Section
****************************************************************************************/

/*******************************************************************************
 *                             Function definitions
 *******************************************************************************/
extern void spi_transfer_non_blocking_interrupt(spi_instance_en inst_id);

void spi_soc_init(spi_instance_en id)
{
    switch (id) {
        case SPI_C:
            clk_enable(CLK_CFG_SPIM);
            break;
        case SPI_P:
            clk_enable(CLK_CFG_SPIS);
            break;
        default:
            break;
    }
}

void spi_soc_deinit(spi_instance_en id)
{
    switch (id) {
        case SPI_C:
            clk_disable(CLK_CFG_SPIM);
            break;
        case SPI_P:
            clk_disable(CLK_CFG_SPIS);
            break;
        default:
            break;
    }
}

ISR_CODE void PERIF_SPI_M_Handler(void)
{
    spi_transfer_non_blocking_interrupt(SPI_C);
}

ISR_CODE void PERIF_SPI_S_Handler(void)
{
    spi_transfer_non_blocking_interrupt(SPI_P);
}
#endif /* CONFIG_MODULE_SPI_ENABLED */

#if CONFIG_MODULE_TIMER_ENABLED
/****************************************************************************************
 *                                   TIMER Section
 * ************************************************************************************/

/*******************************************************************************
* Function Name: wic_interrupt_init
********************************************************************************
*
* Initializes the slow clock timer as a wakeup source in the Power Control and
* Sleep Manager (PCSM) by configuring the wake mask register.
* \return void
*******************************************************************************/
void wic_interrupt_init(void)
{
    uint32_t wic_base = GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK_OFFSET;
    uint32_t update_mask = (1 << SLOWCLK_TIMER_IRQn);
    uint32_t polarity_mask = (0 << SLOWCLK_TIMER_IRQn);
    uint32_t wake_mask = 0;

    wake_mask = hw_reg_read(wic_base);
    wake_mask |= update_mask | (polarity_mask << MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_POL_POS);
    hw_reg_write(wic_base, wake_mask);
}

/*----------------------------------------------------------------------------
  TIMER ISR Handlers
 *----------------------------------------------------------------------------*/

ISR_CODE void TIMER0_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[TIMER0_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void TIMER1_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[TIMER1_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void TIMER2_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[TIMER2_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void TIMER3_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[TIMER3_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void TIMER4_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[TIMER4_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void SLOWCLK_Timer_Handler(void)
{
#if CONFIG_MODULE_USE_SLOWCLK_TIMER_AS_SYSTICK
    uint32_t ulPreviousMask;

    ulPreviousMask = portSET_INTERRUPT_MASK_FROM_ISR();
    {
    /* Increment the RTOS tick. */
        if( xTaskIncrementTick() != pdFALSE )
        {
            /* Pend a context switch. */
            portNVIC_INT_CTRL_REG = portNVIC_PENDSVSET_BIT;
        }
    }
    /* Acl Slow timer interrupt at APB */
    hw_reg_write(TIMER_SLOWCLK_BASE_ADDRESS  + TIMER_SLOWCLK_INTCLEAR_OFFSET, 1);

    /* Clear Pendind in IRQ */
    NVIC_ClearPendingIRQ(SLOWCLK_TIMER_IRQn);

    /* Clear mask interrupt */
    portCLEAR_INTERRUPT_MASK_FROM_ISR( ulPreviousMask );
#else
    timer_isr_handler(5);
#endif
}

#endif /* CONFIG_MODULE_TIMER_ENABLED */

/*************************************************************************************************/
/*******************************************************************************
 *                                  Watchdog Section
 *******************************************************************************/
#if CONFIG_MODULE_WATCHDOG_ENABLED

/*
 * get_active_sp - Returns the active stack pointer (MSP or PSP) at ISR entry.
 * Must be always_inline to ensure LR still holds the EXC_RETURN value read by the asm.
 */
static __inline __attribute__((always_inline)) uint32_t get_active_sp(void)
{
    uint32_t sp;
    /* EXC_RETURN[2]: 0 = MSP was active, 1 = PSP was active */
    __asm__ volatile(
        "TST LR, #4\n\t"
        "ITE EQ\n\t"
        "MRSEQ R0, MSP\n\t"
        "MRSNE R0, PSP\n\t"
        "MOV %0, R0" : "=r"(sp)
    );
    return sp;
}

ISR_CODE void NMI_Handler(void) /* Called when watchdog timer expires the first time (NonMaskableInt_IRQn)   */
{
    watchdog_isr_handler(0, get_active_sp());
}

ISR_CODE void WATCHDOG0_Handler(void)
{
    volatile uint32_t sp;

    __asm__ volatile(
        "TST LR, #4\n\t"
        "ITE EQ\n\t"
        "MRSEQ R0, MSP\n\t"
        "MRSNE R0, PSP\n\t"
        "MOV %0, R0" : "=r"(sp)
    );
    watchdog_set_isr_sp(sp);

    soc_irq_entry_t *e = &g_soc_irq_table[WATCHDOG0_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void WATCHDOG1_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[WATCHDOG1_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void WATCHDOG2_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[WATCHDOG2_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void WATCHDOG0_Rst_Handler(void)
{
    NVIC_DisableIRQ(WATCHDOG0_RST_IRQn);
#if CONFIG_MODULE_FC_ENABLED
    watchdog_isr_handler(0, get_active_sp());
#else
    soc_irq_entry_t *e = &g_soc_irq_table[WATCHDOG0_RST_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
#endif
}

ISR_CODE void WATCHDOG1_Rst_Handler(void)
{
    NVIC_DisableIRQ(WATCHDOG1_RST_IRQn);
#if CONFIG_MODULE_FC_ENABLED
    watchdog_isr_handler(1, get_active_sp());
#else
    soc_irq_entry_t *e = &g_soc_irq_table[WATCHDOG1_RST_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
#endif
}

ISR_CODE void WATCHDOG2_Rst_Handler(void)
{
    NVIC_DisableIRQ(WATCHDOG2_RST_IRQn);
#if CONFIG_MODULE_FC_ENABLED
    watchdog_isr_handler(2, get_active_sp());
#else
    soc_irq_entry_t *e = &g_soc_irq_table[WATCHDOG2_RST_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
#endif
}

ISR_CODE void WATCHDOG_SLWCLK_Handler(void)
{
    NVIC_DisableIRQ(WATCHDOG_SLWCLK_IRQn);
}

ISR_CODE void WATCHDOG_SLWCLK_Rst_Handler(void)
{
    NVIC_DisableIRQ(WATCHDOG_SLWCLK_RST_IRQn);
    (void)watchdog_stop(WDG_SLOWCLK_INSTANCE);
    watchdog_isr_handler(WDG_SLOWCLK_INSTANCE, get_active_sp());
}

ISR_CODE __attribute__((weak)) void watchdog_hook(void* event)
{
    (void)event;
    /* SL2610 CMSDK watchdog does not have a second-stage hardware reset
     * like SR110 GWDT. Trigger a hardware reset via the global register. */
    hw_reg_write(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_RESET_TRIGGER_OFFSET, 1);
}

static void handle_watchdog_events(void* p_wdg)
{
    if (p_wdg == NULL) {
        LOG_ERROR(LOG_MOD_WATCHDOG, "handle_watchdog_events: NULL event pointer\n");
        return;
    }

    wdg_event_t *w_event = (wdg_event_t *)p_wdg;

    switch (w_event->event_id) {
        case E_WATCHDOG_START:
            break;
        case E_WATCHDOG_STOP:
            break;
        case E_WATCHDOG_REFRESH:
            break;
        case E_WATCHDOG_REBOOT:
            watchdog_hook((void *)w_event);
            break;
        default:
            LOG_WARNING(LOG_MOD_WATCHDOG, "handle_watchdog_events: unknown event id %d\n", w_event->event_id);
            break;
    }
}

int32_t wdg_driver_event(e_driver_event event_id, void *msg)
{
    switch (event_id)
    {
        case DRIVER_EVENT_MSG:
            handle_watchdog_events(msg);
            break;
        case DRIVER_EVENT_HW_RESET:
            break;
        case DRIVER_EVENT_GBL_INIT:
            break;
        case DRIVER_EVENT_GBL_DEINIT:
            break;
        default:
            return -1;
    }
    return 0;
}

#endif  /* CONFIG_MODULE_WATCHDOG_ENABLED*/
/*************************************************************************************************/

void soc_trigger_reset(void)
{
    hw_reg_write(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_RESET_TRIGGER_OFFSET, 1U);
}

uint32_t soc_get_reset_cause(void)
{
    return hw_reg_read(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS_OFFSET);
}

bool soc_is_sw_reset_cause(uint32_t rst_cause)
{
    return ((rst_cause >> MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__SRST_STS_POS) & 0x1U) != 0U;
}

#if CONFIG_MODULE_I2C_ENABLED

/******************************************************************************
 *                                    I2C Section
*******************************************************************************/

/*
* Deinitializes the specified I2C instance by disabling the I2C clocks and
* performing a software reset. This releases the I2C hardware and reduces
* power consumption.
*
* \param id
* I2C instance identifier (e.g., I2C0, I2C1).
*
* \return void
*
*/

extern i2c_status_en i2c_isr(i2c_instance_en id);

void i2c_soc_init(i2c_instance_en id)
{

    switch(id)
    {
    case I2C0:
        /* software_reset(GLOBAL_APB_PERIF_RST__I2C0_MSTR_SYNC_RST_POS); */
        clk_enable(CLK_CFG_I2C0);
        break;
    case I2C1:
        /* software_reset(GLOBAL_APB_PERIF_RST__I2C1_MSTR_SYNC_RST_POS); */
        clk_enable(CLK_CFG_I2C1);
        break;
    default:
        break;
    }
}

/*
* Deinitializes the specified I2C instance by disabling the I2C clocks and
* performing a software reset. This releases the I2C hardware and reduces
* power consumption.
*
* \param id
* I2C instance identifier (e.g., I2C0, I2C1).
*
* \return void
*/

void i2c_soc_deinit(i2c_instance_en id)
{

    switch(id)
    {
        case I2C0:
            clk_disable(CLK_CFG_I2C0);
            break;
        case I2C1:
            clk_disable(CLK_CFG_I2C1);
            break;
        default:
            return;
   }
}


/*
* Interrupt service routine for I2C (I2C0).
* Invokes the common I2C ISR with I2CLP instance.
*
* \return void
*/
ISR_CODE void PERIF_I2C0_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_I2C0_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/*
* Interrupt service routine for I2C (I2C1).
* Invokes the common I2C ISR with I2CLP instance.
*
* \return void
*/
ISR_CODE void PERIF_I2C1_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_I2C1_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

#endif /* CONFIG_MODULE_I2C_ENABLED */

/*************************************************************************************************/

#if CONFIG_MODULE_ADC_ENABLED
/******************************************************************************
 *                                  ADC Section
 ******************************************************************************/
#include "adc.h"

extern adc_status_en adc_isr(adc_instance_en id);

/*
 * Enables the SAR ADC configuration clock, preparing the peripheral
 * register interface before the generic driver accesses any registers.
 *
 * \param id  ADC instance identifier.
 *
 * \return void
 */
void adc_soc_init(adc_instance_en id)
{
    switch (id)
    {
    case ADC_INSTANCE_0:
        clk_enable(CLK_CFG_ADC);
        break;
    default:
        break;
    }
}

/*
 * Disables the SAR ADC configuration clock, gating the peripheral
 * register interface after the driver has finished using it.
 *
 * \param id  ADC instance identifier.
 *
 * \return void
 */
void adc_soc_deinit(adc_instance_en id)
{
    switch (id)
    {
    case ADC_INSTANCE_0:
        clk_disable(CLK_CFG_ADC);
        break;
    default:
        break;
    }
}

/*
 * Interrupt service routine for the SAR ADC.
 * Delegates to the common ISR in drivers/adc/adc.c.
 *
 * \return void
 */
ISR_CODE void PERIF_ADC_Handler(void)
{
    adc_isr(ADC_INSTANCE_0);
}

#endif /* CONFIG_MODULE_ADC_ENABLED */

/*************************************************************************************************/

#if CONFIG_MODULE_GPIO_ENABLED
/**********************************************************************************
 *                              GPIO Section
**********************************************************************************/

/**
 * \brief	Initialise and reset peripherals corresponding to GPIO driver
 *
 * \param 	id    GPIO instance id
 * \return	void
 */
void gpio_soc_init(gpio_instance_en id)
{
    uint32_t reset_reg_addr;
    uint32_t reset_stat_reg_addr;

    switch (id)
    {
        case GPIO_PORT0:
        case GPIO_PORT1:
        case GPIO_PORT2:
        case GPIO_PORT3:
            /* reset_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_RST_OFFSET; */
            /* reset_stat_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_RST_STS_OFFSET; */

            /* hw_reg_write_field(reset_reg_addr, GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_POS, 1, 1); */
            /* hw_reg_write_field(reset_stat_reg_addr, GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_POS, 1, 0); */
            /* hw_reg_write_field(reset_reg_addr, GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_POS, 1, 0); */

            clk_enable(CLK_DEB_GPIO);
            clk_enable(CLK_CFG_GPIO);
            break;
        default:
            break;
    }
}

/**
 * \brief	Deinitialise and reset peripherals corresponding to GPIO driver
 *
 * \param 	id    GPIO instance id
 * \return	void
 */
void gpio_soc_deinit(gpio_instance_en id)
{
    uint32_t reset_reg_addr;
    uint32_t reset_stat_reg_addr;

    switch (id)
    {
        case GPIO_PORT0:
        case GPIO_PORT1:
        case GPIO_PORT2:
        case GPIO_PORT3:
            /* reset_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_RST_OFFSET; */
            /* reset_stat_reg_addr = GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_RST_STS_OFFSET; */

            /* hw_reg_write_field(reset_reg_addr, GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_POS, 1, 1); */
            /* hw_reg_write_field(reset_stat_reg_addr, GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_POS, 1, 0); */
            /* hw_reg_write_field(reset_reg_addr, GLOBAL_APB_PERIF_RST_STS__GPIO_SYNC_RST_POS, 1, 0);*/

            clk_disable(CLK_DEB_GPIO);
            clk_disable(CLK_CFG_GPIO);
            break;
        default:
            break;
    }
}

#endif /* CONFIG_MODULE_GPIO_ENABLED */

#if CONFIG_MODULE_XSPI_FLASH_ENABLED

#define FLASH_SOC_ATTR_FALLBACK_PLL_OFF_MHZ (XSPIC_INIT_PLL_OFF_CLK_FREQ / 1000000U)

static uint32_t clk_ids[3] = {CLK_SER_XSPI, CLK_AXI_XSPI, CLK_CFG_XSPI};

void soc_set_default_flash_attributes(st_adjustment_attr *attr, uint8_t mfg_id)
{
    memset(attr, 0, sizeof(*attr));

    attr->Pll_Off_Max_QSPI_Frequency_in_MHz = FLASH_SOC_ATTR_FALLBACK_PLL_OFF_MHZ;
    attr->Pll_On_Max_QSPI_Frequency_in_MHz = 75;
    attr->Support_4_bit = 1;
    attr->QuadRead_Num_Dummy_Cycles = 6;
    attr->RD_SR1_CMD = 5;
    attr->RD_SR2_CMD = 0;
    attr->WR_SR_CMD = 1;
    attr->SR_QE_BIT = 6;
    attr->Enable_QE_CMD = 0;
    attr->Disable_QE_CMD = 0;

    attr->Pll_Off_PHY_Parameters_valid = 0;
    attr->PLL_Off_Phy_parameters.dq_timing_reg_val = 0x00000101;
    attr->PLL_Off_Phy_parameters.dqs_timing_reg_val = 0x00700404;
    attr->PLL_Off_Phy_parameters.gate_lpbk_ctrl_reg_val = 0x00200030;
    attr->PLL_Off_Phy_parameters.dll_master_ctrl_reg_val = 0x00800000;
    attr->PLL_Off_Phy_parameters.dll_slave_ctrl_reg_val = 0x0000ff01;
    attr->PLL_Off_Phy_parameters.phy_ctrl_reg_val = 0x00000000;
    attr->PLL_Off_Phy_parameters.dll_phy_ctrl_reg_val = 0x00000707;

    attr->Pll_On_PHY_Parameters_valid = 1;
    attr->PLL_On_Phy_parameters.dq_timing_reg_val = 0x00000101;
    attr->PLL_On_Phy_parameters.dqs_timing_reg_val = 0x00700404;
    attr->PLL_On_Phy_parameters.gate_lpbk_ctrl_reg_val = 0x00200030;
    attr->PLL_On_Phy_parameters.dll_master_ctrl_reg_val = 0x0014008e;
    attr->PLL_On_Phy_parameters.dll_slave_ctrl_reg_val = 0x00003322;
    attr->PLL_On_Phy_parameters.phy_ctrl_reg_val = 0x00004000;
    attr->PLL_On_Phy_parameters.dll_phy_ctrl_reg_val = 0x00000707;

    attr->Delay_after_switch_to_DIRECT_MODE = 0;

    if (mfg_id == JEDEC_ID_WINBOND || mfg_id == JEDEC_ID_GIGADEVICE) {
        attr->RD_SR2_CMD = 0x35;
        attr->SR_QE_BIT = 9;
    }
}

void PERIF_XSPI_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_XSPI_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

static int32_t xspi_enable_clk()
{
    int32_t ret;

    for (int32_t i = 0; i < 3; i++) {
        if ((ret = clk_enable(clk_ids[i])) != 0)
            return ret;
    }

    return 0;
}

static int32_t xspi_disable_clk()
{
    int32_t ret;

    for(int32_t i = 0; i < 3; i++) {
        if ((ret = clk_disable(clk_ids[i])) != 0)
            return ret;
    }

    return ret;
}

static void xspi_init_bootstrap()
{
    uint32_t gbl_base = GLOBAL_BASE_ADDRESS;
    uint32_t reg_val;

    hw_reg_write(gbl_base + GLOBAL_PERIF_XSPI_RB_VALID_TIME_OFFSET, INIT_RB_VALID_TIME);
    hw_reg_write(gbl_base + GLOBAL_PERIF_XSPI_CTRL0_OFFSET,
            (INIT_INHIBIT << (GLOBAL_PERIF_XSPI_CTRL0__INHIBIT_POS)) |
            (INIT_WP_ENABLE<<(GLOBAL_PERIF_XSPI_CTRL0__WP_EN_POS)) |
            (INIT_SW_CTRLED_HW_RST_OPTION<<(GLOBAL_PERIF_XSPI_CTRL0__SW_CTRL_HW_RST_POS)) |
            (INIT_RST_DQ3_ENABLE<<(GLOBAL_PERIF_XSPI_CTRL0__RST_DQ3_ENABLE_POS)) |
            (INIT_SEQ_TYPE<<(GLOBAL_PERIF_XSPI_CTRL0__SEQ_TYPE_POS)) |
            (INIT_SEQ_DATA_SWAP<<(GLOBAL_PERIF_XSPI_CTRL0__SEQ_DATA_SWAP_POS)) |
            (INIT_SEQ_CRC_EN<<(GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_EN_POS)) |
            (INIT_SEQ_CRC_OE<<(GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_OE_POS)) |
            (INIT_SEQ_CRC_CHUNK_SIZE<<(GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_CHUNK_SIZE_POS)) |
            (INIT_SEQ_CRC_UAL_CHUNK_EN<<(GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_EN_POS)) |
            (INIT_SEQ_CRC_UAL_CHUNK_CHK<<(GLOBAL_PERIF_XSPI_CTRL0__SEQ_CRC_UAL_CHUNK_CHK_POS))
            );
    reg_val = hw_reg_read(gbl_base + GLOBAL_PERIF_XSPI_CTRL1_OFFSET);
    reg_val |= 2;  //DQS_REMOD_EN set to 0 to enable CLK_N
    hw_reg_write(gbl_base + GLOBAL_PERIF_XSPI_CTRL1_OFFSET, reg_val);

    hw_reg_write(gbl_base + GLOBAL_PERIF_XSPI_CTRL3_OFFSET,
            (INIT_READ_SEQ_P1_CMD_VAL<<(GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_VAL_POS)) |
            (INIT_READ_SEQ_P1_CMD_IOS<<(GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_IOS_POS)) |
            (INIT_READ_SEQ_P1_CMD_EDGE<<(GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_CMD_EDGE_POS)) |
            (INIT_READ_SEQ_P1_ADDR_CNT<<(GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_CNT_POS)) |
            (INIT_READ_SEQ_P1_ADDR_IOS<<(GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_IOS_POS)) |
            (INIT_READ_SEQ_P1_ADDR_EDGE<<(GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_ADDR_EDGE_POS)) |
            (INIT_READ_SEQ_P1_DATA_IOS<<(GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_IOS_POS)) |
            (INIT_READ_SEQ_P1_DATA_EDGE<<(GLOBAL_PERIF_XSPI_CTRL3__READ_SEQ_P1_DATA_EDGE_POS))
            );
    hw_reg_write(gbl_base + GLOBAL_PERIF_XSPI_CTRL2_OFFSET,
            (INIT_READ_SEQ_P1_MB_EN<<(GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_PL_MB_EN_POS)) |
            (INIT_READ_SEQ_P1_MB_DUMMY_CNT<<(GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_MB_DUMMY_CNT_POS)) |
            (INIT_READ_SEQ_P1_DUMMY_CNT<<(GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_DUMMY_CNT_POS)) |
            (INIT_READ_SEQ_P1_CMD_EXT_EN<<(GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_EN_POS)) |
            (INIT_READ_SEQ_P1_CMD_EXT_VAL<<(GLOBAL_PERIF_XSPI_CTRL2__READ_SEQ_P1_CMD_EXT_VAL_POS))
            );

    hw_reg_write(gbl_base + GLOBAL_PERIF_XSPI_PHY_DQ_TIMING_OFFSET, INIT_PHY_DQ_TIMING_REG);
    hw_reg_write(gbl_base + GLOBAL_PERIF_XSPI_PHY_DQS_TIMING_OFFSET, INIT_PHY_DQS_TIMING_REG);
    hw_reg_write(gbl_base + GLOBAL_PERIF_XSPI_PHY_GATE_LPBK_CTRL_OFFSET, INIT_PHY_GATE_LPBK_CTRL_REG);
    hw_reg_write(gbl_base + GLOBAL_PERIF_XSPI_PHY_DLL_MASTER_CTRL_OFFSET, INIT_PHY_DLL_MASTER_CTRL_REG);
    hw_reg_write(gbl_base + GLOBAL_PERIF_XSPI_PHY_DLL_SLAVE_CTRL_OFFSET, INIT_PHY_DLL_SLAVE_CTRL_REG);

}

/**
 * @brief reset xSPI controller
 *
 * @return
 */
static void xspi_reset(void)
{
    uint32_t rdata;
    uint32_t gbl_base = GLOBAL_BASE_ADDRESS;
    xspi_disable_clk();

    rdata = hw_reg_read(gbl_base + GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST1_OFFSET); //sticky reset
    rdata &= ~(XSPI_RESET_BITS);
    hw_reg_write(gbl_base + GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST1_OFFSET,rdata);
    rdata = hw_reg_read(gbl_base + GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST1_OFFSET);

    // wait for 200 cycles
    for (volatile uint32_t i = 0; i < (200); i++) {
        __NOP();
    }

    rdata |= XSPI_RESET_BITS;
    hw_reg_write(gbl_base + GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST1_OFFSET,rdata);
    rdata = hw_reg_read(gbl_base + GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST1_OFFSET);

    // release otf_crypto reset
    rdata = hw_reg_read(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0_OFFSET);
    rdata |= MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__OTF_CRYPTO_STICKY_PRSTN_MASK;
    hw_reg_write(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0_OFFSET, rdata);

    // sram power on
    hw_reg_write(gbl_base + GLOBAL_MCU_GBL_XSPI_SRAM_PWR_CTRL_OFFSET, 0);

    xspi_enable_clk();
}

/**
 * @brief xspi controller wait_init_comp
 *
 * @return
 */
static int32_t xspi_wait_init_comp(void )
{
    uint32_t init_comp;
    uint32_t gbl_base = GLOBAL_BASE_ADDRESS;

    do {
        init_comp = hw_reg_read(gbl_base + GLOBAL_PERIF_XSPI_STATUS_OFFSET);
    } while ((init_comp != GLOBAL_PERIF_XSPI_STATUS__INIT_COMP_MASK));

    if (init_comp != GLOBAL_PERIF_XSPI_STATUS__INIT_COMP_MASK)
        return -1;

    return 0;
}

/*******************************************************************************
* Function Name: xspi_soc_init
********************************************************************************
* Initializes the XSPI hardware clocks and performs a software reset for the
* specified XSPI instance. This function enables the configuration and core
* clocks necessary for XSPI operation.
* \param None
* \return void
*   *****************************************************************************/
int32_t xspi_soc_init()
{
    int32_t ret_code = 0;
    uint32_t xspi_clk_freq, xspi_core_clk_freq;

    xspi_enable_clk();
    if ((ret_code = clk_get_rate(CLK_SER_XSPI, &xspi_clk_freq)) != 0)
        return ret_code;

    if (xspi_clk_freq == XSPIC_INPUT_CLK_PLL_OFF) {   //PLL OFF
        if ((ret_code = clk_set_rate(CLK_SER_XSPI, XSPIC_INIT_PLL_OFF_CLK_FREQ, &xspi_core_clk_freq)) != 0)
            return ret_code;
    } else {    //PLL ON
        if ((ret_code = clk_set_rate(CLK_SER_XSPI, XSPIC_INIT_PLL_ON_CLK_FREQ, &xspi_core_clk_freq)) != 0)
            return ret_code;
    }

    xspi_init_bootstrap();
    xspi_reset();

    if ((ret_code = xspi_wait_init_comp()) != 0)
        return ret_code;

    return ret_code;
}

/*******************************************************************************
* Function Name: soc_memcpy
****************************************************************************//**
*
* Copy `size` bytes from `data` to the mapped memory region at `mem_base`
* using the SoC-specific access method required by the platform.
*
* \param mem_base  Base address of the mapped memory region.
* \param data      Source buffer to copy from.
* \param size      Number of bytes to copy.
*
*******************************************************************************/
void soc_memcpy(uint32_t mem_base, const void *data, uint32_t size)
{
    volatile unsigned char *cdest = (volatile unsigned char *)mem_base;
    const unsigned char *csrc = (const unsigned char *)data;

    for (uint32_t i = 0; i < size; i++) {
        cdest[i] = csrc[i];
    }
}



#endif /* CONFIG_MODULE_XSPI_FLASH_ENABLED */

#if CONFIG_MODULE_USB_ENABLED

extern void dcd_int_handler(uint8_t rhport);

/*******************************************************************************
* Function Name: PERIF_USB_Handler
******************************************************************************
*
* Interrupt service routine for the USB device controller.
* Routes the SoC USB IRQ into the TinyUSB DWC2 device interrupt handler.
*
* \return void
*
*******************************************************************************/
ISR_CODE void PERIF_USB_Handler(void)
{
    dcd_int_handler(0);
}

/**
 * \brief   Apply SoC-specific USB PHY reset configuration.
 * \details Performs any SoC-required configuration steps on the USB PHY.
 *          For SL2610, no additional configuration is required,
 *          so this function is intentionally left empty.
 * \return  None.
 */
void usb_soc_phy_reset()
{
    /* NOT REQUIRED FOR SL2610 */
}

/**
 * \brief   Perform hardware reset of the USB PHY for a given instance.
 * \details Asserts and then deasserts the USB2 PHY sticky reset bit in the
 *          SoC configuration register corresponding to the specified USB
 *          instance (USB0 or USB1). This sequence brings the PHY out of reset.
 * \param   inst USB2 instance index (0 for USB0, 1 for USB1).
 * \return  0 on success, -1 if the instance is invalid.
 */
static int usb_phy_hw_reset(int inst)
{
    uint32_t reg_val;
    uintptr_t sticky_reg;
    uint32_t phy_rst_lsb;

    if (inst == 0) {
        sticky_reg  = USB2_CONFIG_STICKY_RESET0_ADDRESS;
        phy_rst_lsb = USB2_CONFIG_STICKY_RESET_PHY0_LSB;
    } else if (inst == 1) {
        sticky_reg  = USB2_CONFIG_STICKY_RESET1_ADDRESS;
        phy_rst_lsb = USB2_CONFIG_STICKY_RESET_PHY1_LSB;
    } else {
        return -1;
    }

    /* Assert PHY sticky reset */
    reg_val = GET_VALUE(sticky_reg);
    SET_BIT(reg_val, 0, phy_rst_lsb, 1);
    SET_VALUE(sticky_reg, reg_val);

    __asm volatile ("nop");

    /* Deassert PHY sticky reset */
    reg_val = GET_VALUE(sticky_reg);
    SET_BIT(reg_val, 1, phy_rst_lsb, 1);
    SET_VALUE(sticky_reg, reg_val);

    return 0;
}

/**
 * \brief   Perform hardware reset of the USB controller and PHY.
 * \details Resets the USB subsystem for the specified instance by first
 *          resetting the associated PHY, then asserting and releasing the
 *          sync and sticky resets for the USB core and M-AHB interface.
 *          This sequence ensures the USB controller is fully brought out
 *          of reset in a known-good state.
 * \param   inst USB instance index (0 for USB0, 1 for USB1).
 * \return  0 on success, -1 if the instance is invalid or PHY reset fails.
 */
static int usb_hw_reset(int inst)
{
    uint32_t sync_val, sticky_val;
    uintptr_t sync_reg, sticky_reg;
    uint32_t sync_lsb, core_lsb, mahb_lsb;

    if (usb_phy_hw_reset(inst))
        return -1;

    if (inst == 0) {
        sync_reg   = USB2_CONFIG_SYNC_RESET0_ADDRESS;
        sticky_reg = USB2_CONFIG_STICKY_RESET0_ADDRESS;
        sync_lsb   = USB2_CONFIG_SYNC_RESET0_LSB;
        core_lsb   = USB2_CONFIG_STICKY_RESET_CORE0_LSB;
        mahb_lsb   = USB2_CONFIG_STICKY_RESET_MAHB0_LSB;
    } else if (inst == 1) {
        sync_reg   = USB2_CONFIG_SYNC_RESET1_ADDRESS;
        sticky_reg = USB2_CONFIG_STICKY_RESET1_ADDRESS;
        sync_lsb   = USB2_CONFIG_SYNC_RESET1_LSB;
        core_lsb   = USB2_CONFIG_STICKY_RESET_CORE1_LSB;
        mahb_lsb   = USB2_CONFIG_STICKY_RESET_MAHB1_LSB;
    } else {
        return -1;
    }

    /* Assert sync reset */
    sync_val = GET_VALUE(sync_reg);
    SET_BIT(sync_val, 1, sync_lsb, 1);
    SET_VALUE(sync_reg, sync_val);

    /* Assert sticky resets */
    sticky_val = GET_VALUE(sticky_reg);
    SET_BIT(sticky_val, 0, core_lsb, 1);
    SET_BIT(sticky_val, 0, mahb_lsb, 1);
    SET_VALUE(sticky_reg, sticky_val);

    for (volatile int i = 0; i < 1000; i++)
        __asm volatile ("nop");

    /* Release sync reset */
    sync_val = GET_VALUE(sync_reg);
    SET_BIT(sync_val, 0, sync_lsb, 1);
    SET_VALUE(sync_reg, sync_val);

    /* Release sticky resets */
    sticky_val = GET_VALUE(sticky_reg);
    SET_BIT(sticky_val, 1, core_lsb, 1);
    SET_BIT(sticky_val, 1, mahb_lsb, 1);
    SET_VALUE(sticky_reg, sticky_val);

    return 0;
}

/**
 * \brief   Enable or disable clocks for the USB controller and PHY.
 * \details Controls the USB core clock and PHY reference clock for the
 *          specified USB instance. Also manages the associated USB SRAM
 *          power state when enabling or disabling the clocks.
 * \param   inst   USB2 instance index (0 for USB0, 1 for USB1).
 * \param   enable Non-zero to enable clocks and power on SRAM,
 *                 zero to disable clocks and power off SRAM.
 * \return  0 on success, -1 if the instance is invalid.
 */
static int usb_clock_enable(int inst, int enable)
{
    uintptr_t clk_reg, sram_reg;
    uint32_t core_clk_lsb, phy_clk_lsb;
    uint32_t val;

    if (inst == 0) {
        clk_reg      = USB2_CONFIG_CORE_CLOCK0_ADDRESS;
        sram_reg     = USB2_CONFIG_SRAM_POWER0_ADDRESS;
        core_clk_lsb = USB2_CONFIG_CORE_CLOCK0_LSB;
        phy_clk_lsb  = USB2_CONFIG_PHY_REF_CLOCK0_LSB;
    } else if (inst == 1) {
        clk_reg      = USB2_CONFIG_CORE_CLOCK1_ADDRESS;
        sram_reg     = USB2_CONFIG_SRAM_POWER1_ADDRESS;
        core_clk_lsb = USB2_CONFIG_CORE_CLOCK1_LSB;
        phy_clk_lsb  = USB2_CONFIG_PHY_REF_CLOCK1_LSB;
    } else {
        return -1;
    }

    val = GET_VALUE(clk_reg);

    if (enable) {
        SET_BIT(val, 1, core_clk_lsb, 1);
        SET_BIT(val, 1, phy_clk_lsb, 1);
        SET_VALUE(clk_reg, val);
        SET_VALUE(sram_reg, 0);   /* SRAM ON */
    } else {
        SET_BIT(val, 0, core_clk_lsb, 1);
        SET_BIT(val, 0, phy_clk_lsb, 1);
        SET_VALUE(clk_reg, val);
        SET_VALUE(sram_reg, 1);   /* SRAM OFF */
    }

    return 0;
}

/**
 * \brief   Initialize the USB PHY for a given role.
 * \details Configures PHY control registers based on the desired USB role.
 *          In host mode, DP/DM pull-downs are enabled and IDDIG is cleared.
 *          In device mode, DP/DM pull-downs are disabled and IDDIG is set.
 * \param   inst USB instance index (0 .. USB_MAX_INSTANCES-1).
 * \param   role USB role (USB_ROLE_HOST or USB_ROLE_DEVICE).
 * \return  0 on success, -1 if the instance index is invalid.
 */
int usb_soc_phy_init(int inst, usb_role_t role)
{
    uintptr_t phy_base;
    uint32_t reg_val;

    if (inst >= USB_MAX_INSTANCES) {
        return -1;
    }

    phy_base = USB_PHY_BASE(inst);
    reg_val  = GET_VALUE(phy_base + USB_PHY_CTRL_REG);

    if (role == USB_ROLE_HOST) {
        /* DP/DM pulldown enabled, IDDIG = 0 */
        SET_BIT(reg_val, 0x3, USB_PHY_DPDM_PD_LSB, USB_PHY_DPDM_PD_WIDTH);
        SET_BIT(reg_val, 0x0, USB_PHY_IDDIG_LSB, 1);
    } else {
        /* DP/DM pulldown disabled, IDDIG = 1 */
        SET_BIT(reg_val, 0x0, USB_PHY_DPDM_PD_LSB, USB_PHY_DPDM_PD_WIDTH);
        SET_BIT(reg_val, 0x1, USB_PHY_IDDIG_LSB, 1);
    }

    SET_VALUE(phy_base + USB_PHY_CTRL_REG, reg_val);
    return 0;
}

/**
 * \brief   Perform SoC-level initialization of the USB subsystem.
 * \details Enables clocks, performs hardware reset of the USB controller
 *          and PHY, and applies PHY configuration based on the requested
 *          USB role. This function must be called before initializing
 *          the DWC2 core driver.
 * \param   inst USB instance index (e.g., USB0 or USB1).
 * \param   role Desired USB role (USB_ROLE_HOST or USB_ROLE_DEVICE).
 * \return  None.
 */
void usb_soc_init(int inst, usb_role_t role)
{
    usb_clock_enable(inst, 1);
    usb_hw_reset(inst);
    usb_soc_phy_init(inst, role);
}

/**
 * \brief   Perform SoC-level deinitialization of the USB subsystem.
 * \details Disables the USB clocks and places the USB controller
 *          and PHY into a reset state. This function should be
 *          called after the DWC2 core driver has been deinitialized
 *          and all USB activity has stopped.
 * \param   inst USB instance index (e.g., USB0 or USB1).
 * \return  None.
 */
void usb_soc_deinit(int inst)
{
    usb_hw_reset(inst);
    usb_clock_enable(inst, 0);
}

#endif /* CONFIG_MODULE_USB_ENABLED */

#if CONFIG_MODULE_DMA_ENABLED
/****************************************************************************************
 *                                    DMA Section
****************************************************************************************/

/*******************************************************************************
 *                             Function definitions
 *******************************************************************************/
extern void dma_channel_interrupt_handler(dma_instance_en id, uint32_t channel);

/**
 * \brief   Unmask PDMA channel request for a given direction.
 * \details Enables the hardware request for the specified PDMA channel
 *          based on the transfer direction (TX/RX). This allows the
 *          peripheral to trigger DMA transfers on the channel.
 *
 * \param   channel PDMA channel index.
 * \param   is_tx Transfer direction (true = TX, false = RX).
 *
 * \return  None.
 */
static void pdma_channel_unmask(uint32_t channel, bool is_tx)
{
    if (channel >= DMA1_NUM_CHANNELS) {
        return;
    }

    volatile uint32_t * const req_mask_reg_ns = (volatile uint32_t *)(
        MEMMAP_MCU_GBL_NS_BASE_ADDRESS +
        (is_tx ? RA_mcu_gbl_cfg_mcu_pdma_dst_req_mask : RA_mcu_gbl_cfg_mcu_pdma_src_req_mask));
    uint32_t reg_val_ns = *req_mask_reg_ns;

    reg_val_ns |= (1UL << channel);
    *req_mask_reg_ns = reg_val_ns;

    {
        volatile uint32_t * const req_mask_reg_s = (volatile uint32_t *)(
            MEMMAP_MCU_GBL_S_BASE_ADDRESS +
            (is_tx ? RA_mcu_gbl_cfg_mcu_pdma_dst_req_mask : RA_mcu_gbl_cfg_mcu_pdma_src_req_mask));
        uint32_t reg_val_s = *req_mask_reg_s;
        reg_val_s |= (1UL << channel);
        *req_mask_reg_s = reg_val_s;
    }
}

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
            clk_soc_enable(CLK_SDMA);
            uint32_t sticky_rst0 = *(volatile uint32_t*)(MEMMAP_MCU_GBL_SEC_S_BASE_ADDRESS
                + RA_mcu_gbl_cfg_sec_rst_sync + RA_RST_SYNC_sticky_rst0);
            sticky_rst0 &= ~(0x1 << LSb32RST_SYNC_SEC_sticky_rst0_sys_dma_sticky_srstn);
            sticky_rst0 |= (0x1 << LSb32RST_SYNC_SEC_sticky_rst0_sys_dma_sticky_srstn);
            *(volatile uint32_t*)(MEMMAP_MCU_GBL_SEC_S_BASE_ADDRESS + RA_mcu_gbl_cfg_sec_rst_sync
                + RA_RST_SYNC_sticky_rst0)
                = sticky_rst0;

            /* Reset all registers in DMA 0 */
            sticky_rst0 = *(volatile uint32_t*)(MEMMAP_MCU_GBL_SEC_S_BASE_ADDRESS
                + 0x041C + RA_RST_SYNC_sticky_rst0);

            sticky_rst0 |= (0x1 << LSb32RST_SYNC_SEC_sync_rst_sys_dma_sync_rstn);
            *(volatile uint32_t*)(MEMMAP_MCU_GBL_SEC_S_BASE_ADDRESS
                + 0x041C + RA_RST_SYNC_sticky_rst0) = sticky_rst0;

            sticky_rst0 &= ~(0x1 << LSb32RST_SYNC_SEC_sync_rst_sys_dma_sync_rstn);
            *(volatile uint32_t*)(MEMMAP_MCU_GBL_SEC_S_BASE_ADDRESS
                + 0x041C + RA_RST_SYNC_sticky_rst0) = sticky_rst0;
            break;
        case DMA_1:
            clk_soc_enable(CLK_PDMA);
            uint32_t sticky_rst1 = *(volatile uint32_t*)(MEMMAP_MCU_GBL_SEC_S_BASE_ADDRESS
                + RA_mcu_gbl_cfg_sec_rst_sync + RA_RST_SYNC_sticky_rst1);
            sticky_rst1 &= ~(0x1 << LSb32RST_SYNC_SEC_sticky_rst0_perif_dma_sticky_srstn);
            sticky_rst1 |= (0x1 << LSb32RST_SYNC_SEC_sticky_rst0_perif_dma_sticky_srstn);
            *(volatile uint32_t*)(MEMMAP_MCU_GBL_SEC_S_BASE_ADDRESS + RA_mcu_gbl_cfg_sec_rst_sync
                + RA_RST_SYNC_sticky_rst1)
                = sticky_rst1;

            /* Reset all registers in DMA 1 */
            sticky_rst1 = *(volatile uint32_t*)(MEMMAP_MCU_GBL_SEC_S_BASE_ADDRESS
                + 0x041C + RA_RST_SYNC_sticky_rst1);

            sticky_rst1 |= (0x1 << LSb32RST_SYNC_SEC_sync_rst_perif_dma_sync_rstn);
            *(volatile uint32_t*)(MEMMAP_MCU_GBL_SEC_S_BASE_ADDRESS
                + 0x041C + RA_RST_SYNC_sticky_rst1) = sticky_rst1;

            sticky_rst1 &= ~(0x1 << LSb32RST_SYNC_SEC_sync_rst_perif_dma_sync_rstn);
            *(volatile uint32_t*)(MEMMAP_MCU_GBL_SEC_S_BASE_ADDRESS
                + 0x041C + RA_RST_SYNC_sticky_rst1) = sticky_rst1;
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
            clk_soc_disable(CLK_SDMA);
            break;
        case DMA_1:
            clk_soc_disable(CLK_PDMA);
            break;
        default:
            break;
    }
}

/**
 * \brief   Unmask DMA peripheral request for a given channel.
 * \details Enables the peripheral request for the specified DMA channel
 *          and transfer direction. This operation is applicable only for
 *          DMA instance DMA_1. For other instances, the function returns
 *          without any action.
 *
 * \param   id DMA instance identifier.
 * \param   channel DMA channel index.
 * \param   is_tx Transfer direction (true = TX, false = RX).
 *
 * \return  None.
 */
void dma_soc_unmask_peripheral_request(dma_instance_en id, uint32_t channel, bool is_tx)
{
    if (id != DMA_1) {
        return;
    }

    pdma_channel_unmask(channel, is_tx);
}

/**
 * \brief   Get SoC-specific DMA channel mapping for a peripheral.
 * \details Determines the DMA channel mapped to the given peripheral
 *          based on instance, direction, and peripheral type.
 *          Currently supports PDM RX (instance 0) on DMA_1 only.
 *          Returns false for unsupported configurations.
 *
 * \param   id DMA instance identifier (must be DMA_1).
 * \param   periph Peripheral type.
 * \param   periph_instance Peripheral instance index.
 * \param   is_tx Transfer direction (true = TX, false = RX).
 * \param   channel Pointer to store the mapped DMA channel
 *          (must not be NULL).
 *
 * \return  true  : Valid mapping found and channel assigned
 * \return  false : Invalid parameters or unsupported mapping
 */
bool dma_soc_get_peripheral_mapped_channel(dma_instance_en id, dma_peripheral_type_en periph,
                                           uint32_t periph_instance, bool is_tx,
                                           uint32_t *channel)
{
    if (!channel) {
        return false;
    }

    if (id != DMA_1) {
        return false;
    }

    switch (periph) {
        case DMA_PERIPH_PDM:
            if (!is_tx && periph_instance == 0U) {
                *channel = 8U;
                return true;
            }
            return false;
        case DMA_PERIPH_SPI:
            if (periph_instance == 0) {
                *channel = is_tx ? 16 : 6;
                return true;
            } else if (periph_instance == 1) {
                *channel = is_tx ? 18 : 9;
                return true;
            }
            return false;
        default:
            return false;
    }
}

/**
 * \brief   Get SoC-specific DMA trigger selection for a peripheral.
 * \details Determines the DMA trigger input selection based on the
 *          given peripheral type, instance, and transfer direction.
 *          Currently supports PDM RX (instance 0) mapping only.
 *          Returns false for unsupported configurations.
 *
 * \param   id DMA instance identifier.
 * \param   periph Peripheral type.
 * \param   periph_instance Peripheral instance index.
 * \param   is_tx Transfer direction (true = TX, false = RX).
 * \param   trig_sel Pointer to store the trigger selection
 *          (must not be NULL).
 *
 * \return  true  : Valid mapping found and trigger selection assigned
 * \return  false : Invalid parameters or unsupported peripheral mapping
 */
bool dma_soc_get_peripheral_trigger_sel(dma_instance_en id, dma_peripheral_type_en periph,
                                        uint32_t periph_instance, bool is_tx,
                                        dma_trigger_in_sel_en *trig_sel)
{
    if (!trig_sel) {
        return false;
    }

    if (id != DMA_1) {
        return false;
    }

    switch (periph) {
        case DMA_PERIPH_PDM:
            if (!is_tx && periph_instance == 0U) {
                *trig_sel = DMA_TRIG_AUDIO_THRS;
                return true;
            }
            return false;
        case DMA_PERIPH_SPI:
            if (periph_instance == 0) {
                *trig_sel = is_tx ? DMA_TRIG_SPIM_TX : DMA_TRIG_SPIM_RX;
                return true;
            } else if (periph_instance == 1) {
                *trig_sel = is_tx ? DMA_TRIG_SPI_TX : DMA_TRIG_SPI_RX;
                return true;
            }
            return false;
        default:
            return false;
    }
}

/**
 * \brief  DMA0 Channel 0 ISR
 * \details Handles interrupt for DMA0 Channel 0
 */
ISR_CODE void DMA0_Channel0_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA0_CHANNEL0_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA0 Channel 1 ISR
 * \details Handles interrupt for DMA0 Channel 1
 */
ISR_CODE void DMA0_Channel1_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA0_CHANNEL1_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 0 ISR
 * \details Handles interrupt for DMA1 Channel 0
 */
ISR_CODE void DMA1_Channel0_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL0_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 1 ISR
 * \details Handles interrupt for DMA1 Channel 1
 */
ISR_CODE void DMA1_Channel1_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL1_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 2 ISR
 * \details Handles interrupt for DMA1 Channel 2
 */
ISR_CODE void DMA1_Channel2_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL2_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 3 ISR
 * \details Handles interrupt for DMA1 Channel 3
 */
ISR_CODE void DMA1_Channel3_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL3_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 4 ISR
 * \details Handles interrupt for DMA1 Channel 4
 */
ISR_CODE void DMA1_Channel4_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL4_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 5 ISR
 * \details Handles interrupt for DMA1 Channel 5
 */
ISR_CODE void DMA1_Channel5_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL5_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 6 ISR
 * \details Handles interrupt for DMA1 Channel 6
 */
ISR_CODE void DMA1_Channel6_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL6_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 7 ISR
 * \details Handles interrupt for DMA1 Channel 7
 */
ISR_CODE void DMA1_Channel7_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL7_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 8 ISR
 * \details Handles interrupt for DMA1 Channel 8
 */
ISR_CODE void DMA1_Channel8_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL8_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 9 ISR
 * \details Handles interrupt for DMA1 Channel 9
 */
ISR_CODE void DMA1_Channel9_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL9_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 10 ISR
 * \details Handles interrupt for DMA1 Channel 10
 */
ISR_CODE void DMA1_Channel10_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL10_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 11 ISR
 * \details Handles interrupt for DMA1 Channel 11
 */
ISR_CODE void DMA1_Channel11_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL11_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 12 ISR
 * \details Handles interrupt for DMA1 Channel 12
 */
ISR_CODE void DMA1_Channel12_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL12_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 13 ISR
 * \details Handles interrupt for DMA1 Channel 13
 */
ISR_CODE void DMA1_Channel13_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL13_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 14 ISR
 * \details Handles interrupt for DMA1 Channel 14
 */
ISR_CODE void DMA1_Channel14_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL14_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 15 ISR
 * \details Handles interrupt for DMA1 Channel 15
 */
ISR_CODE void DMA1_Channel15_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL15_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 16 ISR
 * \details Handles interrupt for DMA1 Channel 16
 */
ISR_CODE void DMA1_Channel16_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL16_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 17 ISR
 * \details Handles interrupt for DMA1 Channel 17
 */
ISR_CODE void DMA1_Channel17_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL17_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 18 ISR
 * \details Handles interrupt for DMA1 Channel 18
 */
ISR_CODE void DMA1_Channel18_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL18_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 19 ISR
 * \details Handles interrupt for DMA1 Channel 19
 */
ISR_CODE void DMA1_Channel19_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL19_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 20 ISR
 * \details Handles interrupt for DMA1 Channel 20
 */
ISR_CODE void DMA1_Channel20_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL20_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 21 ISR
 * \details Handles interrupt for DMA1 Channel 21
 */
ISR_CODE void DMA1_Channel21_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL21_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 22 ISR
 * \details Handles interrupt for DMA1 Channel 22
 */
ISR_CODE void DMA1_Channel22_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL22_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 23 ISR
 * \details Handles interrupt for DMA1 Channel 23
 */
ISR_CODE void DMA1_Channel23_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL23_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 24 ISR
 * \details Handles interrupt for DMA1 Channel 24
 */
ISR_CODE void DMA1_Channel24_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL24_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 25 ISR
 * \details Handles interrupt for DMA1 Channel 25
 */
ISR_CODE void DMA1_Channel25_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL25_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 26 ISR
 * \details Handles interrupt for DMA1 Channel 26
 */
ISR_CODE void DMA1_Channel26_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL26_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 27 ISR
 * \details Handles interrupt for DMA1 Channel 27
 */
ISR_CODE void DMA1_Channel27_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL27_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 28 ISR
 * \details Handles interrupt for DMA1 Channel 28
 */
ISR_CODE void DMA1_Channel28_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL28_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 29 ISR
 * \details Handles interrupt for DMA1 Channel 29
 */
ISR_CODE void DMA1_Channel29_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL29_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 30 ISR
 * \details Handles interrupt for DMA1 Channel 30
 */
ISR_CODE void DMA1_Channel30_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL30_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
 * \brief  DMA1 Channel 31 ISR
 * \details Handles interrupt for DMA1 Channel 31
 */
ISR_CODE void DMA1_Channel31_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[DMA1_CHANNEL31_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}


#endif /* CONFIG_MODULE_DMA_ENABLED */

#if CONFIG_MODULE_IPC_V2_ENABLED

/****************************************************************************************
 *                                    IPC Section
****************************************************************************************/

/**
 * @brief Write a value to a remote mailbox register.
 *
 * @param base The base address of the IPC register.
 * @param mbox_idx The mailbox index (0-3).
 * @param value The value to write to the mailbox register.
 */
void soc_ipc_write_remote_mailbox(IPC_REG_Type *base, uint32_t mbox_idx, uint32_t value)
{
    switch (mbox_idx) {
        case SOC_IPC_MBX0: IPC_P0_MBX0(base) = value; break;
        case SOC_IPC_MBX1: IPC_P0_MBX1(base) = value; break;
        case SOC_IPC_MBX2: IPC_P0_MBX2(base) = value; break;
        case SOC_IPC_MBX3: IPC_P0_MBX3(base) = value; break;
        default: (void)0; break;
    }
}

/**
 * @brief Read a value from a remote mailbox register.
 *
 * @param base The base address of the IPC register.
 * @param mbox_idx The mailbox index (0-3).
 * @return The value read from the mailbox register.
 */
uint32_t soc_ipc_read_remote_mailbox(IPC_REG_Type *base, uint32_t mbox_idx)
{
    switch (mbox_idx) {
        case SOC_IPC_MBX0: return IPC_P0_MBX0(base);
        case SOC_IPC_MBX1: return IPC_P0_MBX1(base);
        case SOC_IPC_MBX2: return IPC_P0_MBX2(base);
        case SOC_IPC_MBX3: return IPC_P0_MBX3(base);
        default: return 0;
    }
}

/**
 * @brief Write a value to a local mailbox register.
 *
 * @param base The base address of the IPC register.
 * @param mbox_idx The mailbox index (0-3).
 * @param value The value to write to the mailbox register.
 */
void soc_ipc_write_local_mailbox(IPC_REG_Type *base, uint32_t mbox_idx, uint32_t value)
{
    switch (mbox_idx) {
        case SOC_IPC_MBX0: IPC_P1_MBX0(base) = value; break;
        case SOC_IPC_MBX1: IPC_P1_MBX1(base) = value; break;
        case SOC_IPC_MBX2: IPC_P1_MBX2(base) = value; break;
        case SOC_IPC_MBX3: IPC_P1_MBX3(base) = value; break;
        default: (void)0; break;
    }
}

/**
 * @brief Read a value from a local mailbox register.
 *
 * @param base The base address of the IPC register.
 * @param mbox_idx The mailbox index (0-3).
 * @return The value read from the mailbox register.
 */
uint32_t soc_ipc_read_local_mailbox(IPC_REG_Type *base, uint32_t mbox_idx)
{
    switch (mbox_idx) {
        case SOC_IPC_MBX0: return IPC_P1_MBX0(base);
        case SOC_IPC_MBX1: return IPC_P1_MBX1(base);
        case SOC_IPC_MBX2: return IPC_P1_MBX2(base);
        case SOC_IPC_MBX3: return IPC_P1_MBX3(base);
        default: return 0;
    }
}


/**
* \brief IPC mailbox 0 interrupt service routine handler.
*
* This ISR handles interrupts from IPC mailbox 0.
*
*/
void PERIF_IPC_IRQ_MB0_IRQHandler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_IPC_IRQ_MB0];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
* \brief IPC mailbox 1 interrupt service routine handler.
*
* This ISR handles interrupts from IPC mailbox 1.
*
*/
void PERIF_IPC_IRQ_MB1_IRQHandler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_IPC_IRQ_MB1];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
* \brief IPC mailbox 2 interrupt service routine handler.
*
* This ISR handles interrupts from IPC mailbox 2.
*
*/
void PERIF_IPC_IRQ_MB2_IRQHandler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_IPC_IRQ_MB2];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
* \brief IPC mailbox 3 interrupt service routine handler.
*
* This ISR handles interrupts from IPC mailbox 3.
*
*/
void PERIF_IPC_IRQ_MB3_IRQHandler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_IPC_IRQ_MB3];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

/**
* \brief IPC mailbox lock interrupt service routine handler.
*
* This ISR handles interrupts from IPC mailbox lock.
*
*/
void PERIF_IPC_IRQ_LOCK_IRQHandler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_IPC_IRQ_LOCK];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}
#endif

#if CONFIG_MODULE_SPWM_ENABLED
/**********************************************************************************
 *                              SPWM Section
**********************************************************************************/
extern void spwm_irq_handler(spwm_instance_en instance);

int spwm_soc_hw_reset(spwm_instance_en id)
{
    uint32_t reg_val;

    switch (id)
    {
        case SPWM0:
            reg_val = hw_reg_read(GLOBAL_BASE_ADDRESS + GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST0_OFFSET);

            /* Clear bits first */
            reg_val &= GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST0__PWM_STICKY_PRSTN_CLEAR;
            reg_val &= GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST0__PWM_STICKY_PERI_RSTN_CLEAR;

            /* Set both reset bits = 0 (assert reset) */
            reg_val |= GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST0__PWM_STICKY_PRSTN_SET(0);
            reg_val |= GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST0__PWM_STICKY_PERI_RSTN_SET(0);

            hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST0_OFFSET, reg_val);

            reg_val &= GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST0__PWM_STICKY_PRSTN_CLEAR;
            reg_val &= GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST0__PWM_STICKY_PERI_RSTN_CLEAR;

            reg_val |= GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST0__PWM_STICKY_PRSTN_SET(1);
            reg_val |= GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST0__PWM_STICKY_PERI_RSTN_SET(1);

            hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST0_OFFSET, reg_val);

            break;
        default:
            break;
    }
    return 0;
}

void spwm_soc_init(spwm_instance_en id)
{
    uint32_t reg_val;

    switch (id)
    {
        case SPWM0:
            spwm_soc_hw_reset(SPWM0);
            hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_MCU_GBL_SPWM_SRAM_PWR_CTRL_OFFSET, 0);

            clk_enable(CLK_CFG_PWM);
            break;
        default:
            break;
    }
}

void spwm_soc_deinit(spwm_instance_en id)
{
    switch (id)
    {
        case SPWM0:
            clk_disable(CLK_CFG_PWM);
            break;
        default:
            break;
    }
}

ISR_CODE void PERIF_PWM0_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_PWM0_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void PERIF_PWM1_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_PWM1_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void PERIF_PWM2_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_PWM2_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void PERIF_PWM3_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_PWM3_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void PERIF_PWM4_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_PWM4_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void PERIF_PWM5_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_PWM5_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void PERIF_PWM6_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_PWM6_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void PERIF_PWM7_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_PWM7_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void PERIF_PWM8_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_PWM8_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void PERIF_PWM9_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_PWM9_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void PERIF_PWM10_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_PWM10_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void PERIF_PWM11_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_PWM11_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void PERIF_PWM12_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_PWM12_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void PERIF_PWM13_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_PWM13_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}

ISR_CODE void PERIF_PWM14_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_PWM14_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Hanlder */
    }
}
#endif

#if CONFIG_MODULE_I3C_ENABLED

/****************************************************************************************
 *                                    I3C Section
****************************************************************************************/

/*
* Deinitializes the specified I3C instance by disabling the I3C clocks and
* performing a software reset. This releases the I3C hardware and reduces
* power consumption.
*
* \param id
* I3C instance identifier (e.g., I3C0, I3C1).
*
* \return void
*
*/
extern i3c_status_en i3c_isr(i3c_instance_en id);

void i3c_soc_init(i3c_instance_en id, i3c_peripheral_mode_t mode)
{
    switch(id)
    {
        case I3C0:
            hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_MCU_GBL_I3C_SRAM_PWR_CTRL_OFFSET, 0);
            hw_reg_write_field((GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_I3C_CTRL0_OFFSET), GLOBAL_PERIF_I3C_CTRL0__MODE_I2C_POS, 1, (int8_t)mode);

            clk_enable(CLK_CFG_I3C);
            break;
        default:
            break;
    }
}

/*
* Deinitializes the specified I3C instance by disabling the I3C clocks and
* performing a software reset. This releases the I3C hardware and reduces
* power consumption.
*
* \param id
* I3C instance identifier (e.g., I3C0, I3C1).
*
* \return void
*/

void i3c_soc_deinit(i3c_instance_en id)
{
    switch(id)
    {
        case I3C0:
            clk_disable(CLK_CFG_I3C);
            break;
        default:
            return;
   }
}


/*
* Interrupt service routine for I3C.
* Invokes the common I3C ISR.
*
* \return void
*/
ISR_CODE void PERIF_I3C_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_I3C_IRQn];
    if (e->handler) {
        e->handler(e->param);
        return;
    } else {
        while(1); /* Default Handler */
    }
}

/*************************************************************************************************/

#endif /* CONFIG_MODULE_I3C_ENABLED */

#if CONFIG_MODULE_I2S_ENABLED

/****************************************************************************************
 *                                    I2S Section
****************************************************************************************/

extern void i2s_irq_handler(void);

static const i2s_hw_map_t i2s_hw_map[I2S_INSTANCE_COUNT] = {
    [I2S1_TX] = { I2S_HW_TYPE_SEC, 0U },
    [I2S2_TX] = { I2S_HW_TYPE_SEC, 1U },
    [I2S3_TX] = { I2S_HW_TYPE_SEC, 2U },
    [I2S1_RX] = { I2S_HW_TYPE_MIC, 0U },
    [I2S2_RX] = { I2S_HW_TYPE_MIC, 1U },
    [I2S3_RX] = { I2S_HW_TYPE_MIC, 2U },
};

/**
 * \brief Check whether the provided I2S instance is valid for SL2610.
 *
 * \param id
 * I2S instance identifier.
 *
 * \return true if valid, false otherwise.
 */
bool i2s_soc_instance_valid(i2s_instance_en id)
{
    return ((uint32_t)id < (uint32_t)I2S_INSTANCE_COUNT);
}

/**
 * \brief Check whether the provided I2S instance is a TX path.
 *
 * \param id
 * I2S instance identifier.
 *
 * \return true if TX, false otherwise.
 */
bool i2s_soc_is_tx_instance(i2s_instance_en id)
{
    return i2s_soc_instance_valid(id) &&
           (i2s_hw_map[(uint32_t)id].type == I2S_HW_TYPE_SEC);
}

/**
 * \brief Check whether the provided I2S instance is an RX path.
 *
 * \param id
 * I2S instance identifier.
 *
 * \return true if RX, false otherwise.
 */
bool i2s_soc_is_rx_instance(i2s_instance_en id)
{
    return i2s_soc_instance_valid(id) &&
           (i2s_hw_map[(uint32_t)id].type == I2S_HW_TYPE_MIC);
}

/**
 * \brief Return the module index for a valid I2S instance.
 *
 * \param id
 * I2S instance identifier.
 *
 * \return Module index for valid ids, or I2S_INSTANCE_COUNT for invalid ids.
 */
uint32_t i2s_soc_get_module_idx(i2s_instance_en id)
{
    if (!i2s_soc_instance_valid(id)) {
        return (uint32_t)I2S_INSTANCE_COUNT;
    }
    return (uint32_t)i2s_hw_map[(uint32_t)id].hw_index;
}

/**
 * \brief Return DHUB channel id for the requested direction.
 *
 * \param id
 * I2S instance identifier.
 *
 * \param is_tx
 * true for TX channel mapping, false for RX channel mapping.
 *
 * \return DHUB channel id on success, or -1 on invalid mapping.
 */
int i2s_soc_get_dhub_channel(i2s_instance_en id, bool is_tx)
{
    if (is_tx) {
        if (!i2s_soc_is_tx_instance(id)) {
            return -1;
        }
        switch (id) {
            case I2S1_TX:
                return I2S1_TX_CHANNEL_ID;
            case I2S2_TX:
                return I2S2_TX_CHANNEL_ID;
            case I2S3_TX:
                return I2S3_TX_CHANNEL_ID;
            default:
                return -1;
        }
    }

    if (!i2s_soc_is_rx_instance(id)) {
        return -1;
    }

    switch (id) {
        case I2S1_RX:
            return I2S1_RX_CHANNEL_ID;
        case I2S2_RX:
            return I2S2_RX_CHANNEL_ID;
        case I2S3_RX:
            return I2S3_RX_CHANNEL_ID;
        default:
            return -1;
    }
}

static void i2s_set_default_clk(void)
{
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_sysPll_0) + MCU_PLL_CFG_CTRLA_OFFSET, 0x00000018);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_sysPll_0) + MCU_PLL_CFG_CTRLB_OFFSET, 0x00000000);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_sysPll_0) + MCU_PLL_CFG_CTRLC_OFFSET, 0x00000000);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_sysPll_0) + MCU_PLL_CFG_CTRLD_OFFSET, 0x00000029);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_sysPll_0) + MCU_PLL_CFG_CTRLE_OFFSET, 0x00000000);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_sysPll_0) + MCU_PLL_CFG_CTRLF_OFFSET, 0x00000002);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_sysPll_0) + MCU_PLL_CFG_CTRLG_OFFSET, 0x00000006);

    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_sysPll_1) + MCU_PLL_CFG_CTRLA_OFFSET, 0x00000018);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_sysPll_1) + MCU_PLL_CFG_CTRLB_OFFSET, 0x00000000);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_sysPll_1) + MCU_PLL_CFG_CTRLC_OFFSET, 0x00000000);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_sysPll_1) + MCU_PLL_CFG_CTRLD_OFFSET, 0x00000027);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_sysPll_1) + MCU_PLL_CFG_CTRLE_OFFSET, 0x00000000);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_sysPll_1) + MCU_PLL_CFG_CTRLF_OFFSET, 0x00000001);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_sysPll_1) + MCU_PLL_CFG_CTRLG_OFFSET, 0x00000004);

    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_cfgClk), 0x00000229);
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_hpcClk), 0x000000A9);
    /* Configure AIO system clock */
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_aioSysClk), 0x00000129);
    /* Configure AVIO system clock */
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_avioSysClk), 0x00000129);

}

/**
 * \brief Reset I2S host reference clock logic.
 *
 * Performs a software reset of the I2S host reference clock by
 * asserting and deasserting the REFCLK reset bit in the AIO
 * software reset register.
 *
 * This function does not return a status and is expected to
 * succeed when the AIO clock domain is enabled.
 */
static void i2s_host_reset(void)
{
    uint32_t rst_reg_addr =
        SOCREG_REGION(MEMMAP_AVIO_AIO_GBL_BASE_ADDRESS + I2S_AIO_SW_RST_OFFSET);
    uint32_t reg_val;

    /* Read current reset register state */
    reg_val = hw_reg_read(rst_reg_addr);

    /* Assert REFCLK reset */
    reg_val = I2S_REG_FIELD_UPDATE(reg_val, AIO_SW_RST, SW_RST_REFCLK, 1u);
    hw_reg_write(rst_reg_addr, reg_val);

    /* Ensure reset propagation */
    (void)hw_reg_read(rst_reg_addr);

    /* Deassert REFCLK reset */
    reg_val = I2S_REG_FIELD_UPDATE(reg_val, AIO_SW_RST, SW_RST_REFCLK, 0u);
    hw_reg_write(rst_reg_addr, reg_val);
}

/**
 * @brief Setup I2S pinmux configuration
 */
static void i2s_setup_pinmux(void)
{
    uintptr_t reg_bus3 =
        SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_pinmux_cntl_bus3);
    uintptr_t reg_bus4 =
        SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_pinmux_cntl_bus4);
    uintptr_t reg_bus5 =
        SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_pinmux_cntl_bus5);

    uintptr_t reg_gpio0 =
        SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_GPIO0Cntl);

    uintptr_t reg_gpio26 =
        SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_GPIO26Cntl);

    uint32_t bus3_val = hw_reg_read(reg_bus3);
    uint32_t bus4_val = hw_reg_read(reg_bus4);
    uint32_t bus5_val = hw_reg_read(reg_bus5);

    /* I2S1: GPIO0..GPIO4 */
    SET32Gbl_pinmux_cntl_bus_GPIO0(bus3_val, 1);
    SET32Gbl_pinmux_cntl_bus_GPIO1(bus3_val, 1);
    SET32Gbl_pinmux_cntl_bus_GPIO2(bus3_val, 1);

    SET32Gbl_pinmux_cntl_bus_GPIO3(bus4_val, 1);
    SET32Gbl_pinmux_cntl_bus_GPIO4(bus4_val, 1);

    /* I2S2: GPIO5..GPIO8, GPIO11 */
    SET32Gbl_pinmux_cntl_bus_GPIO5(bus4_val, 1);
    SET32Gbl_pinmux_cntl_bus_GPIO6(bus4_val, 1);
    SET32Gbl_pinmux_cntl_bus_GPIO7(bus4_val, 1);
    SET32Gbl_pinmux_cntl_bus_GPIO8(bus4_val, 1);
    SET32Gbl_pinmux_cntl_bus_GPIO11(bus4_val, 1);

    /* I2S3: GPIO12..GPIO15 */
    SET32Gbl_pinmux_cntl_bus_GPIO12(bus4_val, 1);
    SET32Gbl_pinmux_cntl_bus_GPIO13(bus5_val, 1);
    SET32Gbl_pinmux_cntl_bus_GPIO14(bus5_val, 1);
    SET32Gbl_pinmux_cntl_bus_GPIO15(bus5_val, 1);

    hw_reg_write(reg_bus3, bus3_val);
    hw_reg_write(reg_bus4, bus4_val);
    hw_reg_write(reg_bus5, bus5_val);

    hw_reg_write(reg_gpio26, 0x00000037);

    hw_reg_write(SOCREG_REGION(MEMMAP_GPIO0_REG_BASE_ADDRESS), 0x04000000);
}

/**
 * \brief Initialize SoC I2S clocks, resets, and pinmux for a given instance.
 *
 * \param id
 * I2S instance identifier.
 *
 * \return void
 */
void i2s_soc_init(i2s_instance_en id)
{
    i2s_set_default_clk();

    i2s_intr_enable(id, false);

    i2s_host_reset();

    i2s_intr_enable(id, true);

    i2s_setup_pinmux();
}

ISR_CODE void PERIF_DHUB_AVIO1_1_Handler(void)
{
    i2s_irq_handler();
}

ISR_CODE void PERIF_DHUB_AVIO1_0_Handler(void)
{
    i2s_irq_handler();
}

#endif /* CONFIG_MODULE_I2S_ENABLED */

#if CONFIG_MODULE_DHUB_ENABLED

/****************************************************************************************
 *                                    DHUB Section
****************************************************************************************/

/**
 * \brief Enable or disable the SoC-specific DHUB interrupt line.
 */
void i2s_dhub_soc_irq_control(int cpu_id, int enable)
{
    IRQn_Type dhubIRQ;

    switch (cpu_id) {
        case 1:
            dhubIRQ = PERIF_DHUB_AVIO0_0;
            break;
        case 0:
        default:
            dhubIRQ = PERIF_DHUB_AVIO1_0;
            break;
    }

    if (enable) {
        NVIC_EnableIRQ((IRQn_Type)dhubIRQ);
    } else {
        NVIC_DisableIRQ((IRQn_Type)dhubIRQ);
    }
}
#endif /* CONFIG_MODULE_DHUB_ENABLED */

#if CONFIG_MODULE_SDIO_ENABLED

/*******************************************************************************
*                              SDIO Section
*******************************************************************************/

/**
 * \brief Initialize SoC SDIO clocks, resets, and pinmux for a given instance.
 *
 * \param id
 * SDIO instance identifier.
 *
 * \return void
 */
void sdio_soc_init(sdio_instance_en id)
{
    uint32_t sdio_reg_val;

    switch(id)
    {
        case SDIO0:

            /* Enable SDIO0 system clock */
            sdio_reg_val = hw_reg_read(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_clkEnable));
            sdio_reg_val |= (1u << LSb32Gbl_clkEnable_sdioSysClkEn);
            hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_clkEnable), sdio_reg_val);

            /* Handle sticky reset for SDIO0 */
            uint32_t sticky_rst0 = hw_reg_read(MEMMAP_MCU_GBL_SEC_S_BASE_ADDRESS
                + RA_mcu_gbl_cfg_sec_rst_sync + RA_RST_SYNC_sticky_rst0);
            hw_reg_write(MEMMAP_MCU_GBL_SEC_S_BASE_ADDRESS + RA_mcu_gbl_cfg_sec_rst_sync
                + RA_RST_SYNC_sticky_rst0,
                sticky_rst0);

            /* Reset SDIO0 peripheral */
            uint32_t reset_reg_val = hw_reg_read(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS) + RA_Gbl_perifReset);
            reset_reg_val = MSK32Gbl_perifReset_sdioSyncReset;
            hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS) + RA_Gbl_perifReset, reset_reg_val);

            uint32_t chip_cntl_val = hw_reg_read(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_chipCntl));
            chip_cntl_val |= 0x00000030;
            hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_chipCntl), chip_cntl_val);
            break;
        case SDIO1:
            /* Enable SDIO1 controller core clock (required for SDIO internal clock stability). */
            hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_sd1Clk), 0x229u);

            /* Enable SDIO1 system clock */
            sdio_reg_val = hw_reg_read(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_clkEnable));
            sdio_reg_val |= (1u << LSb32Gbl_clkEnable_sdio1SysClkEn);
            hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_clkEnable), sdio_reg_val);

            /* Handle sticky reset for SDIO1 */
            uint32_t sticky_rst1 = hw_reg_read(MEMMAP_MCU_GBL_SEC_S_BASE_ADDRESS
                + RA_mcu_gbl_cfg_sec_rst_sync + RA_RST_SYNC_sticky_rst1);
            hw_reg_write(MEMMAP_MCU_GBL_SEC_S_BASE_ADDRESS + RA_mcu_gbl_cfg_sec_rst_sync
                + RA_RST_SYNC_sticky_rst1,
                sticky_rst1);

            /* Reset SDIO1 peripheral */
            uint32_t reset_reg_val1 = hw_reg_read(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS) + RA_Gbl_perifReset);
            reset_reg_val1 = MSK32Gbl_perifReset_sdio1SyncReset;
            hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS) + RA_Gbl_perifReset, reset_reg_val1);

            uint32_t chip_cntl_val1 = hw_reg_read(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_chipCntl));
            chip_cntl_val1 |= 0x00000030;
            hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_chipCntl), chip_cntl_val1);

            /* Pinmux configuration */
            uintptr_t reg_bus5 =
                SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_pinmux_cntl_bus5);

            uint32_t bus5_val = hw_reg_read(reg_bus5);

            SET32Gbl_pinmux_cntl_bus_GPIO16(bus5_val, 3);
            SET32Gbl_pinmux_cntl_bus_GPIO17(bus5_val, 3);
            SET32Gbl_pinmux_cntl_bus_GPIO18(bus5_val, 3);
            SET32Gbl_pinmux_cntl_bus_GPIO19(bus5_val, 3);
            SET32Gbl_pinmux_cntl_bus_GPIO20(bus5_val, 3);
            SET32Gbl_pinmux_cntl_bus_GPIO21(bus5_val, 3);
            SET32Gbl_pinmux_cntl_bus_GPIO22(bus5_val, 3);

            hw_reg_write(reg_bus5, bus5_val);

            break;
        default:
            break;
    }
}

/**
 * \brief Deinitialize SoC SDIO clocks, resets, and pinmux for a given instance.
 *
 * \param id
 * SDIO instance identifier.
 *
 * \return void
 */
void sdio_soc_deinit(sdio_instance_en id)
{
    switch(id)
    {
        case SDIO0:
            /* Disable SDIO0 system clock */
            uint32_t sdio_reg_val = hw_reg_read(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_clkEnable));
            sdio_reg_val &= ~(1u << LSb32Gbl_clkEnable_sdioSysClkEn);
            hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_clkEnable), sdio_reg_val);
            break;

        case SDIO1:
            /* Disable SDIO1 system clock */
            sdio_reg_val = hw_reg_read(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_clkEnable));
            sdio_reg_val &= ~(1u << LSb32Gbl_clkEnable_sdio1SysClkEn);
            hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_clkEnable), sdio_reg_val);
            break;

        default:
            break;
    }
}

#endif  /*CONFIG_MODULE_SDIO_ENABLED*/

/*******************************************************************************
 *                                  PDM DMIC Section
 *******************************************************************************/
#if CONFIG_MODULE_DMIC_ENABLED

static void dmic_soc_delay_us(uint32_t n)
{
    volatile uint32_t delay;
    uint32_t cycles = n * 4U;

    for (delay = 0U; delay < cycles; ++delay) {
        __asm volatile ("nop");
    }
}

int32_t dmic_global_reset(void)
{
    uint32_t sticky_rst0;
    uint32_t perif_ctrl;

    sticky_rst0 = hw_reg_read(GLOBAL_BASE_ADDRESS + RA_RST_SYNC_sticky_rst0);
    sticky_rst0 &= ~(1U << LSb32RST_SYNC_sticky_rst0_pdm_sticky_prstn);
    sticky_rst0 &= ~(1U << LSb32RST_SYNC_sticky_rst0_pdm_sticky_srstn);
    hw_reg_write(GLOBAL_BASE_ADDRESS + RA_RST_SYNC_sticky_rst0, sticky_rst0);

    dmic_soc_delay_us(100U);

    sticky_rst0 |= (1U << LSb32RST_SYNC_sticky_rst0_pdm_sticky_prstn);
    sticky_rst0 |= (1U << LSb32RST_SYNC_sticky_rst0_pdm_sticky_srstn);
    hw_reg_write(GLOBAL_BASE_ADDRESS + RA_RST_SYNC_sticky_rst0, sticky_rst0);

    perif_ctrl = hw_reg_read(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_DMIC_CTRL_OFFSET);
    perif_ctrl &= GLOBAL_PERIF_DMIC_CTRL__DM_CLK_MSTR_CLEAR;
    perif_ctrl |= GLOBAL_PERIF_DMIC_CTRL__DM_CLK_MSTR_SET(1U);
    perif_ctrl &= GLOBAL_PERIF_DMIC_CTRL__ASOC_DM0_SEL_CLEAR;
    perif_ctrl |= GLOBAL_PERIF_DMIC_CTRL__ASOC_DM0_SEL_SET(0U);
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_PERIF_DMIC_CTRL_OFFSET, perif_ctrl);

    return 0;
}

void dmic_soc_init(dmic_instance_en id)
{
    uint32_t reg_val;

    switch (id)
    {
        case DMIC_INSTANCE_0:
            clk_enable(CLK_CFG_PDM);
            clk_enable(CLK_CFG_ADC);
            reg_val = GET_VALUE(
                SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_chipCntl));
            SET_BIT(reg_val, bGbl_chipCntl_MCU_PDM_SEL,
                    LSb32Gbl_chipCntl_MCU_PDM_SEL, 0x0);
            SET_VALUE(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + RA_Gbl_chipCntl),
                      reg_val);
            break;

        default:
            break;
    }
}

#if CONFIG_MODULE_DMA_ENABLED
/**
 * \brief   Retrieve the DMA routing for the given DMIC instance.
 * \details Returns the SoC-specific DMA controller instance mapped to
 *          the specified DMIC instance. This mapping defines which DMA
 *          engine is used for data transfers associated with the DMIC.
 * \param   id DMIC instance identifier.
 * \param   dma_instance Pointer to store the mapped DMA instance
 *          (must not be NULL).
 * \return  None.
 */
void dmic_soc_get_dma_route(dmic_instance_en id, dma_instance_en *dma_instance)
{
    if (dma_instance == NULL) {
        return;
    }

    switch (id)
    {
        case DMIC_INSTANCE_0:
            *dma_instance = DMA_1;
            break;

        default:
            *dma_instance = DMA_0;
            break;
    }
}
#endif /* CONFIG_MODULE_DMA_ENABLED */

/**
 * @brief	Interrupt service routine (ISR) for DMIC Module
 * 			Calls the common pdm isr
 *
 * @return	none
 */
ISR_CODE void PERIF_DMIC_Handler(void)
{
    dmic_isr(DMIC_INSTANCE_0);
    return;
}

#endif  /* CONFIG_MODULE_DMIC_ENABLED*/
/*************************************************************************************************/

#if CONFIG_MODULE_CAN_ENABLED
/**********************************************************************************
 *                              CAN Section
**********************************************************************************/
/*******************************************************************************
* Function Name: can_soc_hw_reset
****************************************************************************//**
*
* Performs a sticky peripheral and system reset sequence for the selected CAN
* instance.
*
* \param id
* CAN instance identifier.
*
* \return int
* Returns 0 after the reset request is handled. Invalid instances are ignored.
*
*******************************************************************************/
int can_soc_hw_reset(can_instance_en id)
{
    uint32_t reg_val;
    uint32_t reset_mask;

    switch (id)
    {
        case CAN0:
            reset_mask = GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST0__CAN0_STICKY_PRSTN_MASK |
                         GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST0__CAN0_STICKY_SRSTN_MASK;
            break;
        case CAN1:
            reset_mask = GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST0__CAN1_STICKY_PRSTN_MASK |
                         GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST0__CAN1_STICKY_SRSTN_MASK;
            break;
        default:
            return 0;
    }

    reg_val = hw_reg_read(GLOBAL_BASE_ADDRESS + GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST0_OFFSET);
    reg_val &= ~reset_mask;
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST0_OFFSET, reg_val);

    reg_val |= reset_mask;
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_MCU_GBL_RST_SYNC_STICKY_RST0_OFFSET, reg_val);

    return 0;
}

/*******************************************************************************
* Function Name: can_soc_init
****************************************************************************//**
*
* Initializes the selected CAN instance at the SoC level by resetting the CAN
* hardware and enabling the corresponding CAN bus clock.
*
* \param id
* CAN instance identifier.
*
* \return 0 on success, otherwise non-zero.
*
*******************************************************************************/
int can_soc_init(can_instance_en id)
{
    switch (id)
    {
        case CAN0:
            can_soc_hw_reset(CAN0);
            return (clk_enable(CLK_BUS_CAN0) == CLK_OK) ? 0 : -1;
        case CAN1:
            can_soc_hw_reset(CAN1);
            return (clk_enable(CLK_BUS_CAN1) == CLK_OK) ? 0 : -1;

        default:
            break;
    }

    return -1;
}

/*******************************************************************************
* Function Name: can_soc_deinit
****************************************************************************//**
*
* Deinitializes the selected CAN instance at the SoC level by disabling the
* corresponding CAN bus clock.
*
* \param id
* CAN instance identifier.
*
* \return void
*
*******************************************************************************/
void can_soc_deinit(can_instance_en id)
{
    switch (id)
    {
        case CAN0:
            clk_disable(CLK_BUS_CAN0);
            break;
        case CAN1:
            clk_disable(CLK_BUS_CAN1);
            break;
        default:
            break;
    }
}

/*******************************************************************************
* Function Name: PERIF_CAN0_Handler
****************************************************************************//**
*
* CAN0 interrupt service routine. Dispatches the interrupt to the common CAN
* driver ISR.
*
* \return void
*
*******************************************************************************/
ISR_CODE void PERIF_CAN0_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_CAN0_IRQn];

    if (e->handler) {
        (void)e->handler(e->param);
    }
}

/*******************************************************************************
* Function Name: PERIF_CAN1_Handler
****************************************************************************//**
*
* CAN1 interrupt service routine. Dispatches the interrupt to the common CAN
* driver ISR.
*
* \return void
*
*******************************************************************************/
ISR_CODE void PERIF_CAN1_Handler(void)
{
    soc_irq_entry_t *e = &g_soc_irq_table[PERIF_CAN1_IRQn];

    if (e->handler) {
        (void)e->handler(e->param);
    }
}

#endif /* CONFIG_MODULE_CAN_ENABLED */
/*************************************************************************************************/

#if CONFIG_MODULE_FC_ENABLED

/****************************************************************************************
 *                                    FC Section
****************************************************************************************/

int fc_soc_init(fc_instance_en id)
{
    uint32_t reg_val;

    switch (id)
    {
        case FC0:
            reg_val = hw_reg_read(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET);
            hw_reg_write(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET,
                         reg_val & MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_POW_CLK_EN_CLEAR);
            hw_reg_write(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET,
                         reg_val | MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_POW_CLK_EN_SET(1));

            reg_val = hw_reg_read(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0_OFFSET);
            hw_reg_write(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0_OFFSET,
                         reg_val & MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__POW_STICKY_RSTN_CLEAR);
            hw_reg_write(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0_OFFSET,
                         reg_val | MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__POW_STICKY_RSTN_SET(1));

            return (clk_enable(CLK_POW) == CLK_OK) ? 0 : -1;
        default:
            break;
    }

    return -1;
}

void fc_soc_deinit(fc_instance_en id)
{
    switch (id)
    {
        case FC0:
            clk_disable(CLK_POW);
            break;
        default:
            break;
    }
}

/*
* Interrupt service routines for FC0.
* Each hardware FC interrupt line is represented in FC_INTR_STATUS; the common
* driver ISR samples and clears the active status bits.
*
* \return void
*/
#define FC_IRQ_HANDLER(INTR_ID)                \
ISR_CODE void FC_INTR##INTR_ID##_Handler(void) \
{                                              \
    (void)fc_isr(FC0);                         \
}

FC_IRQ_HANDLER(0)
FC_IRQ_HANDLER(1)
FC_IRQ_HANDLER(2)
FC_IRQ_HANDLER(3)
FC_IRQ_HANDLER(4)
FC_IRQ_HANDLER(5)
FC_IRQ_HANDLER(6)
FC_IRQ_HANDLER(7)
FC_IRQ_HANDLER(8)
FC_IRQ_HANDLER(9)
FC_IRQ_HANDLER(10)
FC_IRQ_HANDLER(11)
FC_IRQ_HANDLER(12)
FC_IRQ_HANDLER(13)
FC_IRQ_HANDLER(14)
FC_IRQ_HANDLER(15)

#undef FC_IRQ_HANDLER

#endif /* CONFIG_MODULE_FC_ENABLED */
/*************************************************************************************************/
/**
 * \brief   Get PCSM ID that controls the power domain of running CPU.
 * \details Returns the PCSM ID for the current CPU's power domain.
 * \return  PCSM ID.
 */
int32_t mcu_domain_soc_domain_self(void)
{
	return PM_SELF_DOMAIN_ID;
}

/**
 * \brief   Clear reset cause flags for a given PPU ID.
 * \details Clears all reset cause flags for the specified PPU instance.
 * \param   ppu_id  PPU instance id.
 * \return  0 on success, -1 on invalid ppu_id.
 */
int32_t clear_rst_cause_flags(pd_instance_en id)
{
	uint32_t rst_cause_reg = 0U;

	if (id == PD_INSTANCE_0)
		rst_cause_reg = GLOBAL_SEC_S_BASE_ADDRESS + MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS_OFFSET;
	else
		return -1; /* invalid id */

	hw_reg_write(rst_cause_reg, 0x7F); /* Clear all reset cause flags (bits [6:0]) */

	return 0;
}

uint32_t read_rst_cause_flags(pd_instance_en id)
{
    uint32_t rst_cause_val = 0U;

    if (id == PD_INSTANCE_0) {
        rst_cause_val = hw_reg_read(GLOBAL_SEC_S_BASE_ADDRESS + MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS_OFFSET);
        /* clear rst_cause_val */
        hw_reg_write(GLOBAL_SEC_S_BASE_ADDRESS + MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS_OFFSET, rst_cause_val);
    } else {
        return 0; /* invalid id */
    }

    return rst_cause_val;
}

const char* rst_cause_str(uint32_t rst_val)
{
    chip_rst_cause_sts_t sts = *(chip_rst_cause_sts_t *)&rst_val;

    if (sts.pad_rst_sts)
        return "PAD reset";
    if (sts.por_rst_sts)
        return "POR reset";
    if (sts.srst_sts)
        return "SW reset";
    if (sts.fault_rst_sts)
        return "FM reset";
    if (sts.memret_rst_sts)
        return "DS-MRET reset";
    if (sts.fullret_rst_sts)
        return "DS-FRET reset";
    if (sts.standby_rst_sts)
        return "DS-STD reset";

    return NULL;
}

int32_t pm_soc_drv_hook(pd_instance_en pd_id, power_state_e pwr_policy)
{
    switch (pd_id) {
        case PD_INSTANCE_0: /* HP domain */
            break;
        default:
            return -1; /* invalid pd_id */
    }
    return 0;
}
