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

#include <stdio.h>
#include <string.h>
#include "FreeRTOS.h"
#include "task.h"
#include "syna_device.h"
#include "logger.h"
#if CONFIG_SECLIB_ENABLED
#include "mpc_sie200_drv.h"
#endif /* CONFIG_SECLIB_ENABLED */
#include "soc.h"
#include "klamath_memmap.h"
#include "seclib.h"

#define SAU_NUM 8

#define RA_MCS_SEC_REG_MSC_CFG_NS     0x003C
#define RA_MCS_SEC_REG_MSC_INT_EN     0x0040
#define RA_MCS_SEC_REG_MSC_INT_CLR    0x0044
#define RA_MCS_SEC_REG_MSC_INT_STAT   0x0048

#define MSC_CFG_NS_REG                (CPU0_SECCTRL_BASE_ADDRESS + RA_MCS_SEC_REG_MSC_CFG_NS)
#define MSC_INT_EN_REG                (CPU0_SECCTRL_BASE_ADDRESS + RA_MCS_SEC_REG_MSC_INT_EN)
#define MSC_INT_CLR_REG               (CPU0_SECCTRL_BASE_ADDRESS + RA_MCS_SEC_REG_MSC_INT_CLR)
#define MSC_INT_STAT_REG              (CPU0_SECCTRL_BASE_ADDRESS + RA_MCS_SEC_REG_MSC_INT_STAT)

#define MSC_CFG_NS_V                  (*(volatile unsigned int*)(MSC_CFG_NS_REG))
#define MSC_INT_EN_V                  (*(volatile unsigned int*)(MSC_INT_EN_REG))
#define MSC_INT_CLR_V                 (*(volatile unsigned int*)(MSC_INT_CLR_REG))
#define MSC_INT_STAT_V                (*(volatile unsigned int*)(MSC_INT_STAT_REG))

#define PPC_INT_EN_REG        (CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_INT_EN_OFFSET)
#define PPC_INT_CLR_REG       (CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_INT_CLR_OFFSET)
#define PPC_INT_STAT_REG      (CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_INT_STAT_OFFSET)

#define PPC_INT_EN_V          (*(volatile unsigned int*)(PPC_INT_EN_REG))
#define PPC_INT_CLR_V         (*(volatile unsigned int*)(PPC_INT_CLR_REG))
#define PPC_INT_STAT_V        (*(volatile unsigned int*)(PPC_INT_STAT_REG))

#define ARRAY_NUM(a)                (sizeof(a)/sizeof(a[0]))

typedef enum {
    SEC_SECURE = 0,
    SEC_NONSECURE = 1
} sec_state_t;

/**
 * @brief SAU memory region configuration structure definition
 */
typedef struct {
    unsigned int base_addr;
    unsigned int end_addr;
    int enable;
    int nsc;
} sau_mem_cfg_t;

/**
 * @brief Peripheral PPC device configuration structure definition
 */
struct ppc_dev_cfg_t {
    uint32_t const sec_ctrl_base;  /*!< SPCTRL base address */
    uint32_t const priv_ctrl_base; /*!< NSPCTRL base address */
    const char *  ppc_name;
    uint32_t violate_cnt;
    uint32_t const irq_n;
    uint32_t const irq_bit;
};

/**
 * @brief Peripheral PPC configuration structure definition
 */
typedef struct {
    const char *name;
    struct ppc_dev_cfg_t  *dev;
    uint32_t  ppc_bit;
    uint32_t  NS_en;  /* enable non secure */
    uint32_t  priv_only;  /* enable privilege only */
} ppc_perip_cfg;

static struct ppc_dev_cfg_t mcu_ppc0_cfg = {
    .sec_ctrl_base = CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_NS_0_OFFSET,
    .priv_ctrl_base = CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_AP_0_OFFSET,
    .ppc_name = "PPC0",
    .violate_cnt = 0,
    .irq_n = PERIF_PPC_IRQn,
    .irq_bit = 0,
};

static struct ppc_dev_cfg_t mcu_ppc1_cfg = {
    .sec_ctrl_base = CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_NS_1_OFFSET,
    .priv_ctrl_base = CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_AP_1_OFFSET,
    .ppc_name = "PPC1",
    .violate_cnt = 0,
    .irq_n = PERIF_PPC_IRQn,
    .irq_bit = 1,
};
static struct ppc_dev_cfg_t mcu_ppc2_cfg = {
    .sec_ctrl_base = CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_NS_2_OFFSET,
    .priv_ctrl_base = CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_AP_2_OFFSET,
    .ppc_name = "PPC2",
    .violate_cnt = 0,
    .irq_n = PERIF_PPC_IRQn,
    .irq_bit = 2,
};

/* FC validation can install one of these hooks to recover PPC state after a
 * violation when seclib owns the PPC IRQ handler symbol.
 *
 * fc_app_platform_ppc_irq_recover_hook is preferred for FC sample app local
 * override builds, where FC platform state is owned by app-local symbols.
 */
extern void fc_app_platform_ppc_irq_recover_hook(uint32_t status)
    __attribute__((weak));
extern void fc_platform_ppc_irq_recover_hook(uint32_t status)
    __attribute__((weak));

/**
 * @brief Configure Non-secure SAU Regions
 *
*/
static sau_mem_cfg_t sau_region_cfgs[] = {
    /* SAU0 0x40000000 - 0x4002FFFF */
    {MEMMAP_MCU_SDMA_NS_BASE_ADDRESS, MEMMAP_MCU_MAIN_GPV_NS_END_ADDRESS, true, 0 /*nsc*/ },
    /* SAU1 0x48000000 - 0x48061FFF */
    {MEMMAP_MCU_TIMER0_NS_BASE_ADDRESS, MEMMAP_MCU_CAN1_NS_END_ADDRESS, true, 0 /*nsc*/ },
    /* SAU2 0x28000000 - 0x2FFFFFFF */
    {XSPI_XIP_BASE_ADDRESS, XSPI_XIP_END_ADDRESS, true, 0 /*nsc*/ },
};

static ppc_perip_cfg  perif_cfgs[] = {
/*      name                    dev         ppc_bit NS_en
*/
/* 0*/  {"MCU_WD0",             &mcu_ppc0_cfg,  0,  SEC_NONSECURE, 0},
/* 1*/  {"MCU_WD1",             &mcu_ppc0_cfg,  1,  SEC_NONSECURE, 0},
/* 2*/  {"MCU_WD2",             &mcu_ppc0_cfg,  2,  SEC_NONSECURE, 0},
/* 3*/  {"MCU_TIMER0",          &mcu_ppc0_cfg,  3,  SEC_NONSECURE, 0},
/* 4*/  {"MCU_TIMER1",          &mcu_ppc0_cfg,  4,  SEC_NONSECURE, 0},
/* 5*/  {"MCU_TIMER2",          &mcu_ppc0_cfg,  5,  SEC_NONSECURE, 0},
/* 6*/  {"MCU_TIMER3",          &mcu_ppc0_cfg,  6,  SEC_NONSECURE, 0},
/* 7*/  {"MCU_TIMER4",          &mcu_ppc0_cfg,  7,  SEC_NONSECURE, 0},
/* 8*/  {"MCU_SECCTRL",         &mcu_ppc0_cfg,  8,  SEC_SECURE, 0},
/* 9*/  {"MCU_SYSCTRL",         &mcu_ppc0_cfg,  9,  SEC_SECURE, 0},
/*10*/  {"MCU_FC",              &mcu_ppc0_cfg,  10, SEC_SECURE, 0},
/*11*/  {"MCU_LCS",             &mcu_ppc0_cfg,  11, SEC_SECURE, 0},
/*12*/  {"MCU_PPU",             &mcu_ppc0_cfg,  12, SEC_SECURE, 0},

/*13*/  {"MCU_SPI_S",           &mcu_ppc0_cfg,  14, SEC_NONSECURE, 0},

/*14*/  {"MCU_I2C0",            &mcu_ppc0_cfg,  16, SEC_NONSECURE, 0},
/*15*/  {"MCU_I2C1",            &mcu_ppc0_cfg,  17, SEC_NONSECURE, 0},
/*16*/  {"MCU_SPI",             &mcu_ppc0_cfg,  18, SEC_NONSECURE, 0},
/*17*/  {"MCU_UART0",           &mcu_ppc0_cfg,  19, SEC_NONSECURE, 0},
/*18*/  {"MCU_UART1",           &mcu_ppc0_cfg,  20, SEC_NONSECURE, 0},
/*19*/  {"MCU_UART2",           &mcu_ppc0_cfg,  21, SEC_NONSECURE, 0},
/*20*/  {"MCU_UART3",           &mcu_ppc0_cfg,  22, SEC_NONSECURE, 0},
/*21*/  {"MCU_I3C",             &mcu_ppc0_cfg,  23, SEC_NONSECURE, 0},
/*22*/  {"MCU_GPIO0",           &mcu_ppc0_cfg,  24, SEC_NONSECURE, 0},
/*23*/  {"MCU_GPIO1",           &mcu_ppc0_cfg,  25, SEC_NONSECURE, 0},
/*24*/  {"MCU_GPIO2",           &mcu_ppc0_cfg,  26, SEC_NONSECURE, 0},
/*25*/  {"MCU_GPIO3",           &mcu_ppc0_cfg,  27, SEC_NONSECURE, 0},
/*26*/  {"MCU_PDM",             &mcu_ppc0_cfg,  28, SEC_NONSECURE, 0},
/*27*/  {"MCU_SPWM",           &mcu_ppc0_cfg,  29, SEC_NONSECURE, 0},
/*28*/  {"MCU_ADC",             &mcu_ppc0_cfg,  30, SEC_NONSECURE, 0},
/*29*/  {"MCU_XSPI_CTRL",       &mcu_ppc0_cfg,  31, SEC_NONSECURE, 0},
/*30*/  {"MCU_XSPI_PHY",        &mcu_ppc0_cfg,  31, SEC_NONSECURE, 0},

/*31*/  {"MCU_SDMA",            &mcu_ppc1_cfg,  0,  SEC_SECURE, 0},
/*32*/  {"MCU_PDMA",            &mcu_ppc1_cfg,  1,  SEC_SECURE, 0},
/*33*/  {"MCU_OTF_CACHE",       &mcu_ppc1_cfg,  2,  SEC_SECURE, 0},
/*34*/  {"MCU_APP_CRYPTO",      &mcu_ppc1_cfg,  3,  SEC_SECURE, 0},
/*35*/  {"MCU_APP_CRYPTO_RKEK", &mcu_ppc1_cfg,  3,  SEC_SECURE, 0},
/*36*/  {"MCU_TRNG",            &mcu_ppc1_cfg,  4,  SEC_SECURE, 0},
/*37*/  {"MCU_PVT",             &mcu_ppc1_cfg,  5,  SEC_NONSECURE, 0},
/*38*/  {"MCU_DSENSE",          &mcu_ppc1_cfg,  6,  SEC_SECURE, 0},
/*39*/  {"MCU_CAN0",            &mcu_ppc1_cfg,  7,  SEC_NONSECURE, 0},
/*40*/  {"MCU_CAN1",            &mcu_ppc1_cfg,  8,  SEC_NONSECURE, 0},

/*41*/  {"MCU_SYSCOUNT_CTRL",   &mcu_ppc1_cfg,  16,  SEC_SECURE, 0},
/*42*/  {"MCU_SYSCOUNT_FRM",    &mcu_ppc1_cfg,  17,  SEC_SECURE, 0},
/*43*/  {"MCU_TIMER_SLOWCLK",   &mcu_ppc1_cfg,  18,  SEC_SECURE, 0},
/*44*/  {"MCU_WD_SLOWCLK",      &mcu_ppc1_cfg,  19,  SEC_SECURE, 0},
/*45*/  {"MCU_GBL_SEC",         &mcu_ppc1_cfg,  20,  SEC_SECURE, 0},
/*46*/  {"MCU_GBL",             &mcu_ppc1_cfg,  21,  SEC_NONSECURE, 0},

/*47*/  {"MCU_MAIN_GPV",        &mcu_ppc2_cfg,  0,  SEC_SECURE, 0},
/*48*/  {"MCU_OTF_CRYPTO",      &mcu_ppc2_cfg,  1,  SEC_SECURE, 0},
/*49*/  {"MCU_SPROT_OTP",       &mcu_ppc2_cfg,  2,  SEC_SECURE, 0},
/*50*/  {"MCU_SPROT_MBOX",      &mcu_ppc2_cfg,  3,  SEC_SECURE, 0},

};

/**
 * @brief Configure MCU to SoC memory mapping
 *
 * @details Maps a memory region from MCU address space to SoC address space.
 *          Minimum mapping size is 1MB. Configures the SOC interface region
 *          mapping registers with source and destination addresses.
 *
 * @param slot       Mapping slot number (0-7)
 * @param src_start  Source start address in MCU address space (will be shifted right by 20 bits)
 * @param src_end    Source end address in MCU address space (will be shifted right by 20 bits)
 * @param dst_start  Destination start address in SoC address space (will be shifted right by 20 bits)
 *
 * @return int       0 on success, -1 if slot number is invalid or address range is invalid
 *
 * @note The mapping granularity is 1MB (shifted by 20 bits)
 */
static  int mcu2soc_maping(uint32_t slot, uint32_t src_start, uint32_t src_end, uint32_t dst_start)
{
    uint32_t base = CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_SOC_INTF_REGION0_REGION_VALID_OFFSET;
    if (slot >= 8) {
        LOG_INFO(LOG_MOD_SYSTEM, "Invalid slot number %d\n", slot);
        return -1;
    }

    if (src_end  <= src_start) {
        LOG_INFO(LOG_MOD_SYSTEM, "Invalid, start:0x%08x >= end:0x%08x\n", src_start, src_end);
        return -1;
    }

    src_start >>= 20;
    src_end   >>= 20;
    dst_start >>= 20;

    base += slot * 0x10;
    SET_VALUE(base + 0x04,  src_start);
    SET_VALUE(base + 0x08,  src_end);
    SET_VALUE(base + 0x0C,  (0x1000 + dst_start - src_start) & 0xfff);
    SET_VALUE(base + 0x00,  true);
    return 0;
}

/**
 * @brief Invalidate MCU to SoC memory mapping
 *
 * @details Disables and clears a previously configured MCU to SoC memory mapping.
 *          Writes zero to the region valid register to invalidate the specified slot.
 *
 * @param slot       Mapping slot number (0-7)
 *
 * @return int       0 on success, -1 if slot number is invalid
 */
static int mcu2soc_unmaping(uint32_t slot)
{

    uint32_t base = CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_SOC_INTF_REGION0_REGION_VALID_OFFSET;

    if (slot >= 8) {
        LOG_INFO(LOG_MOD_SYSTEM, "Invalid slot number %d\n", slot);
        return -1;
    }

    base += slot * 0x10;
    /* invalidate slot */
    SET_VALUE(base + 0x00, 0);
    return 0;
}

bool is_acpu_pwr_okay(void)
{
    return hw_reg_read(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_STRS_OFFSET) & MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC_CLKRST_RDY_MASK;
}

/*
* @brief Enable or disable ACPU ISO and power control for low-power transitions.
*
* @param off true to power off ACPU, false to power on ACPU.
*/
void acpu_power_off(bool off)
{
    uint32_t reg_val = 0;

    reg_val = hw_reg_read(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET);
    if (off) {
        reg_val |= MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__MCU2ASOC_ISO_EN_MASK;
        reg_val |= MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC2MCU_ISO_EN_MASK;
        reg_val |= MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_CPU_STICKY_RST_MASK;
        reg_val |= MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_CPU_STICKY_RST_MASK;
        reg_val |= MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_STICKY_RST_MASK;
        reg_val |= MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_STICKY_RST_MASK;
    } else {
        reg_val &= ~MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__MCU2ASOC_ISO_EN_MASK;
        reg_val &= ~MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC2MCU_ISO_EN_MASK;
        reg_val &= ~MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_CPU_STICKY_RST_MASK;
        reg_val &= ~MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_CPU_STICKY_RST_MASK;
        reg_val &= ~MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_STICKY_RST_MASK;
        reg_val &= ~MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_STICKY_RST_MASK;
    }
    hw_reg_write(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET, reg_val);
}

/**
 * @brief Setup ACPU
 *
 * @details Releases ACPU resets, configures peripheral access control,
 *          and sets up the ATB clock for the ACPU.
 */
static void setup_acpu(void)
{
    unsigned int reg_val;

    /* release ASOC sticky reset */
    reg_val = hw_reg_read(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET);
    reg_val &= ~MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_STICKY_RST_MASK;
    reg_val &= ~MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_STICKY_RST_MASK;
    reg_val &= ~MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__MCU2ASOC_ISO_EN_MASK;
    reg_val &= ~MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC2MCU_ISO_EN_MASK;
    hw_reg_write(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET, reg_val);

    /* Wait for mcu_gbl_cfg_asoc_pwr_strs[asoc_clkrst_rdy] */
    while((hw_reg_read(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_STRS_OFFSET) & MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC_CLKRST_RDY_MASK) == 0);

    /* release ASOC ISO and ACPU sticky reset */
    reg_val &= ~MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_CPU_STICKY_RST_MASK;
    reg_val &= ~MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_CPU_STICKY_RST_MASK;
    hw_reg_write(GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET, reg_val);

    /* set PPC for SoC APB as secure access */
    hw_reg_write(SOCREG_REGION(MEMMAP_SOC_REG_BASE_ADDRESS + SOC_PERIF_PPC0_CTRL0_OFFSET), 0x1); /* bus fault */
    hw_reg_write(SOCREG_REGION(MEMMAP_SOC_REG_BASE_ADDRESS + SOC_PERIF_PPC0_CTRL2_OFFSET), 0); /* secure only */

    /* ATB clk 600/3 = 200Mhz */
    hw_reg_write(SOCREG_REGION(MEMMAP_CHIP_CTRL_REG_BASE_ADDRESS + 0x045C),0x69);

}

/**
 * @brief Setup SoC
 *
 * @details Configures memory mappings between MCU and SoC, releases ASOC
 *          resets, sets up peripheral access control, and configures ATB clock.
 *          Also establishes mappings for MCU ITCM, DTCM, XSPI, SDMA, and Timer0
 *          to corresponding SoC address ranges.
 *
 * @note This function is critical for proper interoperation between MCU and SoC
 *       components and should be called during early system initialization.
 */
void setup_soc(void)
{
    /* low id has higher priority. using highest regions as background mapping. */
    /* from MCU's 0xB000_0000 (at MCU) to SoC's DDR at 0x0000_0000 (at SOC) */
    mcu2soc_maping(7, MEMMAP_MCU_SOC0_S_BASE_ADDRESS, MEMMAP_MCU_SOC0_S_END_ADDRESS, 0x00000000);
    /* from MCU's 0xD000_0000 (at MCU) to SoC's REG at 0xF000_0000 (at SOC) */
    mcu2soc_maping(6, MEMMAP_MCU_SOC1_S_BASE_ADDRESS, MEMMAP_MCU_SOC1_S_END_ADDRESS, 0xF0000000);

    /* for NS access */
    /* from MCU's 0xA000_0000 (at MCU) to SoC's DDR at 0x0000_0000 (at SOC) */
    mcu2soc_maping(5, MEMMAP_MCU_SOC0_NS_BASE_ADDRESS, MEMMAP_MCU_SOC0_NS_END_ADDRESS, 0x00000000);
    /* from MCU's 0xC000_0000 (at MCU) to SoC's REG at 0xF000_0000 (at SOC) */
    mcu2soc_maping(4, MEMMAP_MCU_SOC1_NS_BASE_ADDRESS, MEMMAP_MCU_SOC1_NS_END_ADDRESS, 0xF0000000);

    /* release ACPU from reset */
    setup_acpu();
}

/**
 * @brief Peripheral PPC interrupt handler
 *
 * @return  int 0 on success
 */
int PERIF_ppc_Hanler(void)
{
    uint32_t i;
    uint32_t status;
    ppc_perip_cfg *p;
    struct ppc_dev_cfg_t *dev;

    status = PPC_INT_STAT_V;
    LOG_INFO(LOG_MOD_SYSTEM, "PPC sts 0x%X\n", status);
    PPC_INT_CLR_V = status;

    if (fc_app_platform_ppc_irq_recover_hook != NULL) {
        fc_app_platform_ppc_irq_recover_hook(status);
    } else if (fc_platform_ppc_irq_recover_hook != NULL) {
        fc_platform_ppc_irq_recover_hook(status);
    }

    for (i = 0; i < ARRAY_NUM(perif_cfgs); i++) {
        p = &perif_cfgs[i];
        dev = p->dev;
        if (status & (1 << p->ppc_bit)) {
            dev->violate_cnt++;
            LOG_INFO(LOG_MOD_SYSTEM, "PPC Violation: %s : %s\n", p->dev->ppc_name, p->name);
        }
    }

    return 0;
}

/**
 * @brief Initialize PPC for a peripheral
 *
 * @param target   Peripheral target index
 * @param NS_en    Non-secure enable flag
 * @param Priv_only Privilege only flag
 * @return int     0 on success, -1 on failure
 */
static int ppc_init(uint32_t target, uint32_t NS_en, uint32_t Priv_only)
{
    ppc_perip_cfg *p;
    uint32_t bit_mask;
    struct ppc_dev_cfg_t *dev = p->dev;

    if (target >= ARRAY_NUM(perif_cfgs)) {
        return -1;
    }
    p = &perif_cfgs[target];
    bit_mask = 1 << p->ppc_bit;
    dev = p->dev;

    if (NS_en)
        SET_VALUE_MASK(dev->sec_ctrl_base, bit_mask, bit_mask);
    else
        SET_VALUE_MASK(dev->sec_ctrl_base, 0, bit_mask);

    if (Priv_only)
        SET_VALUE_MASK(dev->priv_ctrl_base, 0, bit_mask);
    else
        SET_VALUE_MASK(dev->priv_ctrl_base, bit_mask, bit_mask);

    return 0;
}

/**
 * @brief Initialize SAU
 *
 * @details This function initializes the Security Attribution Unit (SAU)
 *          by disabling all regions and enabling the SAU.
 */
void sau_init(void)
{
    int i;

    for (i = 0; i < SAU_NUM; i++) {
        SAU->RNR = i;
        SAU->RLAR = 0;
    }
    SAU->CTRL = 1;
}

/**
 * @brief Configure a SAU region
 *
 * @param region    SAU region number
 * @param base_addr Base address of the region
 * @param end_addr  End address of the region
 * @param enable    Enable or disable the region (1 to enable, 0 to disable)
 * @param nsc       Non-secure callable attribute (1 for NSC, 0 for non-NSC)
 * @return int      0 on success, -1 on failure
 */
int sau_cfg(int region, unsigned int base_addr, unsigned int end_addr, int enable, int nsc)
{
    if (region >= SAU_NUM)
        return -1;

    SAU->RNR = region;
    SAU->RLAR = 0;

    SAU->RBAR = base_addr & SAU_RBAR_BADDR_Msk;
    SAU->RLAR = ((end_addr-1)&(SAU_RLAR_LADDR_Msk)) | (nsc<<SAU_RLAR_NSC_Pos) | enable;
    return 0;
}

void sec_attibutes_set(void)
{
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_MCU_GBL_MCU_PDMA_DST_REQ_MASK_OFFSET, 0x0);
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_MCU_GBL_MCU_PDMA_SRC_REQ_MASK_OFFSET, 0x0);
}

void sec_attibutes_clear(void)
{
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_MCU_GBL_MCU_PDMA_DST_REQ_MASK_OFFSET, 0xFFFFFFFF);
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_MCU_GBL_MCU_PDMA_SRC_REQ_MASK_OFFSET, 0xFFFFFFFF);
}

/**
 * @brief Configure PPC security setting for a peripheral
 *
 * @param[in] peripheral_name  Name of the peripheral (e.g., "MCU_WD0")
 * @param[in] is_secure        true to set as secure, false to set as non-secure
 * @return 0 on success, -1 if peripheral not found
 */
int32_t ppc_set_peripheral_secure(const char *peripheral_name, bool is_secure)
{
    uint32_t i;
    ppc_perip_cfg *p;
    uint32_t ns_en = is_secure ? SEC_SECURE : SEC_NONSECURE;

    for (i = 0; i < ARRAY_NUM(perif_cfgs); i++) {
        p = &perif_cfgs[i];
        if (p->name != NULL && strcmp(p->name, peripheral_name) == 0) {
            ppc_init(i, ns_en, p->priv_only);
            return 0;
        }
    }

    LOG_ERROR(LOG_MOD_SYSTEM, "PPC peripheral '%s' not found\n", peripheral_name);
    return -1;
}

/**
 * @brief Enable PDMA channels for secure access
 *
 * @details This function configures the PDMA channels to allow secure access
 *          by writing to the appropriate request mask registers.
 */
static void enable_pdma_channels(void)
{
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_MCU_GBL_MCU_PDMA_DST_REQ_MASK_OFFSET, 0xFFFFFFFF);
    hw_reg_write(GLOBAL_BASE_ADDRESS + GLOBAL_MCU_GBL_MCU_PDMA_SRC_REQ_MASK_OFFSET, 0xFFFFFFFF);
    hw_reg_write(0x50004000, 0xFFFFFFFF);
}

/**
 * @brief Enable SDMA channels for secure access
 *
 * @details This function configures the SDMA channels to allow secure access
 *          by writing to the appropriate request mask registers.
 */
static void enable_sdma_channels(void)
{
    hw_reg_write(0x50000000, 0x2);
}

/**
 * @brief    Set secure attributes
 * @return    none
 */
void set_secure_attributes(void)
{
    uint32_t i = 0;
    ppc_perip_cfg *p;
    sau_mem_cfg_t *s;
    int32_t status = 0;

    /* Set to secure for all perif */
    SET_VALUE(CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_AP_0_OFFSET, 0x0);
    SET_VALUE(CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_AP_1_OFFSET, 0x0);
    SET_VALUE(CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_AP_2_OFFSET, 0x0);
    SET_VALUE(CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_NS_0_OFFSET, 0x0);
    SET_VALUE(CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_NS_1_OFFSET, 0x0);
    SET_VALUE(CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_NS_2_OFFSET, 0x0);
    SET_VALUE(CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_INT_EN_OFFSET, 0xFFFFFFFF);
    SET_VALUE(CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_INT_CLR_OFFSET, 0xFFFFFFFF);
    SET_VALUE(CPU0_SECCTRL_BASE_ADDRESS + MCS_SEC_REG_PPC_INT_CLR_OFFSET, 0);

    /* Configure PDMA channels before made it as NS */
#if !CONFIG_APP_DMA_SAMPLE_APP_ENABLED
    enable_pdma_channels();
    enable_sdma_channels();
#endif

    for (i = 0; i < ARRAY_NUM(perif_cfgs); i++) {
        p = &perif_cfgs[i];
        ppc_init(i, p->NS_en, p->priv_only);
    }

    for (i = 0; i < ARRAY_NUM(sau_region_cfgs); i++) {
        s = &sau_region_cfgs[i];
        sau_cfg(i, s->base_addr, s->end_addr, s->enable, s->nsc);
    }

    /* set all MSC (master security controller) from non-secure to secure mode */
    MSC_CFG_NS_V  = 0;
    __DSB();
    __ISB();

    setup_soc();
    /* Initialize the security library */
    if (PSA_SUCCESS != sec_lib_mcu_security_init()) {
         LOG_INFO(LOG_MOD_SYSTEM, "Security library initialization failed\n");
        return;
    }

    status = mpc_sie_set_region(MPC_ID_XSPI, XSPI_XIP_BASE_ADDRESS, XSPI_XIP_END_ADDRESS+1, SEC_NONSECURE);
    if (status) {
        LOG_ERROR(LOG_MOD_SYSTEM, "XSPI MPC SIE set region failed status: %d\n", status);
    }

}

#define MAX_MAILBOX_DATA_LEN    8
#define MAX_MAILBOX_PARAM_NUM   (MAX_MAILBOX_DATA_LEN - 1)

typedef union {
    unsigned int cmd_val;
    struct {
        unsigned int cmd_id         :8;
        unsigned int cmd_catgory    :8;
        unsigned int ns             :8;
        unsigned int sender_id      :8;
    };
} cmd_t;

typedef struct mailbox_command {
    cmd_t command;
    unsigned int param[MAX_MAILBOX_PARAM_NUM];
    int param_num;
} mailbox_command_t;

typedef struct mailbox_rsp {
    unsigned int cmd_ret;
    unsigned int cmd_status[7];
} mailbox_rsp_t;

void mailbox_host_tx_init(unsigned int ns);
void mailbox_host_set_tx_mode(unsigned int mode);
int mbox_lock(void);
int mailbox_h2s_send_command(mailbox_command_t cmd);
void mbox_unlock(void);

static psa_status_t seclib_send_command(mailbox_command_t cmd, mailbox_rsp_t *rsp)
{
    psa_status_t status = PSA_ERROR_COMMUNICATION_FAILURE;

    mailbox_host_tx_init(cmd.command.ns);
    mailbox_host_set_tx_mode(0);

    if (mbox_lock()) {
        LOG_INFO(LOG_MOD_SYSTEM, "fail to lock mailbox\n");
        goto exit;
    }

    if (mailbox_h2s_send_command(cmd)) {
        LOG_INFO(LOG_MOD_SYSTEM, "fail to send command 0x%x\n", cmd.command.cmd_val);
        goto unlock;
    }

    status = PSA_SUCCESS;
    LOG_DEBUG(LOG_MOD_SYSTEM, "send command successfully\n");

unlock:
    mbox_unlock();

exit:
    return status;
}

#define SP_PI_ENTER_WFI   0x01000101

/**
 * @brief Send WFI command to secure processor via mailbox.
 * @return 0 on success, negative error code on failure.
 */
int32_t seclib_enter_wfi_sm(void)
{
    mailbox_command_t cmd = {0, };
    mailbox_rsp_t rsp;

    cmd.command.cmd_val = SP_PI_ENTER_WFI;
    LOG_DEBUG(LOG_MOD_SYSTEM, "seclib_enter_wfi_sm\n");
    return (int32_t)seclib_send_command(cmd, &rsp);
}

extern psa_status_t seclib_security_separation_done(void);

int32_t jtag_open(void)
{
    return seclib_security_separation_done();
}

/**
 * @brief Initialize ACPU SYSPLL clock
 *
 * @details Initializes the ACPU system PLL clock configuration.
 *          This must be called before ACPU boot to ensure proper
 *          clock settings for the application processor.
 */
void asoc_init_clock(void)
{
    hw_reg_write(SOCREG_REGION(0XF7E10400), 0X00000008);
    hw_reg_write(SOCREG_REGION(0XF7E32000), 0X00000012);
    hw_reg_write(SOCREG_REGION(0XF7E32000), 0X00000013);
    hw_reg_write(SOCREG_REGION(0XF7E32008), 0X00000000);
    hw_reg_write(SOCREG_REGION(0XF7E3200C), 0X00000032);
    hw_reg_write(SOCREG_REGION(0XF7E32010), 0X00000000);
    hw_reg_write(SOCREG_REGION(0XF7E32004), 0X00000000);
    hw_reg_write(SOCREG_REGION(0XF7E32000), 0X0000001B);
    hw_reg_write(SOCREG_REGION(0XF7E32014), 0X00000001);
    hw_reg_write(SOCREG_REGION(0XF7E32018), 0X00000002);
	delay_us(120);
    hw_reg_write(SOCREG_REGION(0XF7E32000), 0X0000001A);
	delay_us(120);
    hw_reg_write(SOCREG_REGION(0XF7E32000), 0X00000018);
	delay_us(120);
    hw_reg_write(SOCREG_REGION(0XF7E10400), 0X00000000);

    hw_reg_write(SOCREG_REGION(0XF7E10400), 0X00000001);
    hw_reg_write(SOCREG_REGION(0XF7E10200), 0X00000012);
    hw_reg_write(SOCREG_REGION(0XF7E10200), 0X00000013);
    hw_reg_write(SOCREG_REGION(0XF7E10208), 0X00000000);
    hw_reg_write(SOCREG_REGION(0XF7E1020C), 0X00000029);
    hw_reg_write(SOCREG_REGION(0XF7E10210), 0X00000000);
    hw_reg_write(SOCREG_REGION(0XF7E10204), 0X00000000);
    hw_reg_write(SOCREG_REGION(0XF7E10200), 0X0000001B);
    hw_reg_write(SOCREG_REGION(0XF7E10214), 0X00000002);
    hw_reg_write(SOCREG_REGION(0XF7E10218), 0X00000006);
	delay_us(120);
    hw_reg_write(SOCREG_REGION(0XF7E10200), 0X0000001A);
	delay_us(120);
    hw_reg_write(SOCREG_REGION(0XF7E10200), 0X00000018);
	delay_us(120);
    hw_reg_write(SOCREG_REGION(0XF7E10400), 0X00000000);

    hw_reg_write(SOCREG_REGION(0XF7E10400), 0X00000002);
    hw_reg_write(SOCREG_REGION(0XF7E10220), 0X00000012);
    hw_reg_write(SOCREG_REGION(0XF7E10220), 0X00000013);
    hw_reg_write(SOCREG_REGION(0XF7E10228), 0X00000000);
    hw_reg_write(SOCREG_REGION(0XF7E1022C), 0X00000027);
    hw_reg_write(SOCREG_REGION(0XF7E10230), 0X00000000);
    hw_reg_write(SOCREG_REGION(0XF7E10224), 0X00000000);
    hw_reg_write(SOCREG_REGION(0XF7E10220), 0X0000001B);
    hw_reg_write(SOCREG_REGION(0XF7E10234), 0X00000001);
    hw_reg_write(SOCREG_REGION(0XF7E10238), 0X00000004);
	delay_us(120);
    hw_reg_write(SOCREG_REGION(0XF7E10220), 0X0000001A);
	delay_us(120);
    hw_reg_write(SOCREG_REGION(0XF7E10220), 0X00000018);
	delay_us(120);
    hw_reg_write(SOCREG_REGION(0XF7E10400), 0X00000000);
    hw_reg_write(SOCREG_REGION(0XF7E10440), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10440), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10440), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10440), 0X000002B9);
    hw_reg_write(SOCREG_REGION(0XF7E10440), 0X00000299);
    hw_reg_write(SOCREG_REGION(0XF7E10444), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10444), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10444), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10444), 0X000002B9);
    hw_reg_write(SOCREG_REGION(0XF7E10444), 0X000000B9);
    hw_reg_write(SOCREG_REGION(0XF7E10448), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10448), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10448), 0X000002A3);
    hw_reg_write(SOCREG_REGION(0XF7E10448), 0X000002B3);
    hw_reg_write(SOCREG_REGION(0XF7E10448), 0X000001B3);
    hw_reg_write(SOCREG_REGION(0XF7E1044C), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E1044C), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E1044C), 0X000002A3);
    hw_reg_write(SOCREG_REGION(0XF7E1044C), 0X000002B3);
    hw_reg_write(SOCREG_REGION(0XF7E1044C), 0X000000B3);
    hw_reg_write(SOCREG_REGION(0XF7E10450), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10450), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10450), 0X000002A3);
    hw_reg_write(SOCREG_REGION(0XF7E10450), 0X000002B3);
    hw_reg_write(SOCREG_REGION(0XF7E10450), 0X000002F3);
    hw_reg_write(SOCREG_REGION(0XF7E10454), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10454), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10454), 0X000002A3);
    hw_reg_write(SOCREG_REGION(0XF7E10454), 0X000002B3);
    hw_reg_write(SOCREG_REGION(0XF7E10454), 0X000001B3);
    hw_reg_write(SOCREG_REGION(0XF7E10458), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10458), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10458), 0X000002A3);
    hw_reg_write(SOCREG_REGION(0XF7E10458), 0X000002B3);
    hw_reg_write(SOCREG_REGION(0XF7E10458), 0X000001B3);
    hw_reg_write(SOCREG_REGION(0XF7E1045C), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E1045C), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E1045C), 0X000002A3);
    hw_reg_write(SOCREG_REGION(0XF7E1045C), 0X000002B3);
    hw_reg_write(SOCREG_REGION(0XF7E1045C), 0X000001B3);
    hw_reg_write(SOCREG_REGION(0XF7E10460), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10460), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10460), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10460), 0X000002B9);
    hw_reg_write(SOCREG_REGION(0XF7E10460), 0X000000B9);
    hw_reg_write(SOCREG_REGION(0XF7E10464), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10464), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10464), 0X000002A3);
    hw_reg_write(SOCREG_REGION(0XF7E10464), 0X000002B3);
    hw_reg_write(SOCREG_REGION(0XF7E10464), 0X000002F3);
    hw_reg_write(SOCREG_REGION(0XF7E10468), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10468), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10468), 0X000002A3);
    hw_reg_write(SOCREG_REGION(0XF7E10468), 0X000002B3);
    hw_reg_write(SOCREG_REGION(0XF7E10468), 0X000002F3);
    hw_reg_write(SOCREG_REGION(0XF7E1046C), 0X00000272);
    hw_reg_write(SOCREG_REGION(0XF7E1046C), 0X00000273);
    hw_reg_write(SOCREG_REGION(0XF7E10470), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10470), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E10470), 0X000002A7);
    hw_reg_write(SOCREG_REGION(0XF7E10470), 0X000002B7);
    hw_reg_write(SOCREG_REGION(0XF7E10470), 0X00000137);
    hw_reg_write(SOCREG_REGION(0XF7E10474), 0X00000136);
    hw_reg_write(SOCREG_REGION(0XF7E10474), 0X00000137);
    hw_reg_write(SOCREG_REGION(0XF7E10478), 0X00000136);
    hw_reg_write(SOCREG_REGION(0XF7E10478), 0X00000137);
    hw_reg_write(SOCREG_REGION(0XF7E1047C), 0X00000136);
    hw_reg_write(SOCREG_REGION(0XF7E1047C), 0X00000137);
    hw_reg_write(SOCREG_REGION(0XF7E104AC), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E104AC), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E104AC), 0X000002A1);
    hw_reg_write(SOCREG_REGION(0XF7E104AC), 0X000002A1);
    hw_reg_write(SOCREG_REGION(0XF7E104AC), 0X00000280); /* GPU clock disable during resume*/
    hw_reg_write(SOCREG_REGION(0XF7E104B0), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E104B0), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E104B0), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E104B0), 0X000002B9);
    hw_reg_write(SOCREG_REGION(0XF7E104B0), 0X00000299);
    hw_reg_write(SOCREG_REGION(0XF7E104B4), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E104B4), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E104B4), 0X000002A3);
    hw_reg_write(SOCREG_REGION(0XF7E104B4), 0X000002B3);
    hw_reg_write(SOCREG_REGION(0XF7E104B4), 0X000002F3);
    hw_reg_write(SOCREG_REGION(0XF7E104B8), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E104B8), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E104B8), 0X000002A3);
    hw_reg_write(SOCREG_REGION(0XF7E104B8), 0X000002B3);
    hw_reg_write(SOCREG_REGION(0XF7E104B8), 0X000000B3);
    hw_reg_write(SOCREG_REGION(0XF7E104BC), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E104BC), 0X000002A9);
    hw_reg_write(SOCREG_REGION(0XF7E104BC), 0X000002A3);
    hw_reg_write(SOCREG_REGION(0XF7E104BC), 0X000002B3);
    hw_reg_write(SOCREG_REGION(0XF7E104BC), 0X00000133);
    hw_reg_write(SOCREG_REGION(0XF7E104C0), 0X000000B8);
    hw_reg_write(SOCREG_REGION(0XF7E104C0), 0X000000B9);
    hw_reg_write(SOCREG_REGION(0XF7E104C4), 0X000001B2);
    hw_reg_write(SOCREG_REGION(0XF7E104C4), 0X000001B3);
    hw_reg_write(SOCREG_REGION(0XF7E104C8), 0X00000172);
    hw_reg_write(SOCREG_REGION(0XF7E104C8), 0X00000173);
    hw_reg_write(SOCREG_REGION(0XF7E104CC), 0X000000B8);
    hw_reg_write(SOCREG_REGION(0XF7E104CC), 0X000000B9);
    hw_reg_write(SOCREG_REGION(0XF7E104D0), 0X00000172);
    hw_reg_write(SOCREG_REGION(0XF7E104D0), 0X00000173);
    hw_reg_write(SOCREG_REGION(0XF7E104D4), 0X000001B2);
    hw_reg_write(SOCREG_REGION(0XF7E104D4), 0X000001B3);
    hw_reg_write(SOCREG_REGION(0XF7E104E0), 0X00000028);
    hw_reg_write(SOCREG_REGION(0XF7E104E4), 0X00000014);
    hw_reg_write(SOCREG_REGION(0XF7E104E8), 0X00000028);
    hw_reg_write(SOCREG_REGION(0XF7E104EC), 0X00000014);
}
