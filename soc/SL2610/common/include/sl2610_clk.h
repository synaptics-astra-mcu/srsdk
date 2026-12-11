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
 * \file		sl2610_clk.h
 *
 * \brief		Clock definitions for SL2610
 *
 */

#ifndef _SL2610_CLK_H_
#define _SL2610_CLK_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdint.h>
#include "syna_device.h"

/*******************************************************************************
*                          Clock Type Definitions
******************************************************************************/

/**
 * \brief Clock status enumeration
 */
typedef enum {
    CLK_OK = 0,                    /**< Clock operation successful */
    CLK_ERROR_PARAMETER,           /**< Invalid parameter */
    CLK_ERROR_NOT_SUPPORTED,       /**< Operation not supported */
    CLK_ERROR_TIMEOUT,             /**< Operation timeout */
    CLK_ERROR_BUSY,                /**< Clock is busy */
    CLK_ERROR_DISABLED,            /**< Clock is disabled */
    CLK_ERROR,                     /**< General error */
    CLK_ERROR_CHILDREN_ENABLED,    /**< Cannot disable clock with enabled children */
    CLK_ERROR_INVALID_MUX,         /**< Invalid mux selection */
    CLK_ERROR_INVALID_VALUE        /**< Invalid value */
} clk_status_en;

/**
 * \brief Clock enable status enumeration
 */
typedef enum {
    CLK_DISABLED = 0,              /**< Clock is disabled */
    CLK_ENABLED = 1                /**< Clock is enabled */
} clk_enable_status_en;

/**
 * \brief PLL configuration enumeration
 */
 typedef enum {
    CLK_PLL_CFG_OFF = 0,           /**< PLL off (0 MHz) */
    CLK_PLL_CFG_BYPASS,            /**< PLL bypass (25 MHz) */
    CLK_PLL_CFG_LOW,               /**< PLL low (100 MHz) */
    CLK_PLL_CFG_MID,               /**< PLL mid (200 MHz) */
    CLK_PLL_CFG_MID_PLUS,          /**< PLL mid+ (400 MHz) */
    CLK_PLL_CFG_HIGH,              /**< PLL high (600 MHz) */
    CLK_PLL_RATES_MAX              /**< Maximum number of PLL rates */
} clk_pll_config_en;

/**
 * \brief Clock type enumeration
 */
typedef enum {
    OSC = 0,                       /**< Oscillator clock */
    PLL,                           /**< PLL clock */
    GATE,                          /**< Gated clock */
    CGL,                           /**< Clock Generation Logic */
} clk_type_en;

/**
 * \brief PLL enumeration for SL2610
 */
typedef enum {
    CLK_PLL0 = 0,                  /**< MCU PLL (MCUPLL_CLK) */
    CLK_PLL1,                      /**< IO PLL (IOPLL_CLK) */
    MAX_PLL_COUNT                  /**< Maximum number of PLLs */
} clk_pll_en;

/**
 * \brief Clock ID enumeration for SL261x
 */
typedef enum {
    /* Base clocks */
    NULL_CLK = 0,                  /**< Null clock */
    RCOSC_CLK,                     /**< RC Oscillator clock */
    XTAL_CLK,                      /**< Crystal oscillator clock */
    HP_RC,                         /**< High Performance RC clock */
    LP_RC,                         /**< Low Power RC clock */
    CLK32K_IN,                     /**< 32KHz input clock */
    CLK_REF,                       /**< Reference clock */

    /* PLL clocks */
    MCUPLL_CLK,                    /**< MCU PLL clock */
    IOPLL_CLK,                     /**< IO PLL clock */

    /* Main SoC clocks */
    SOC_BASE_CLK,                  /**< MCU main clock */
    CPU_CLK,                       /**< CPU clock */
    CLK_MCU_REF,                   /**< MCU reference clock */
    CPU_CNT_CLK,                   /**< MCU counter clock */
    CLK_POW,                       /**< Power clock */
    CLK_MCU_AXI,                   /**< MCU AXI clock */
    CLK_MCU_AHB,                   /**< MCU AHB clock */
    CLK_MCU_APB,                   /**< MCU APB clock */
    CLK_MCU_EWIC,                  /**< MCU EWIC clock */
    CLK_MCU_DEBUG,                 /**< MCU debug clock */

    /* SPROT clocks */
    CLK_SYS_SPROT,                 /**< System SPROT clock */
    CLK_M3_SPROT,                  /**< M3 SPROT clock */
    CLK_AES_SPROT,                 /**< AES SPROT clock */
    CLK_SHA_SPROT,                 /**< SHA SPROT clock */
    CLK_PKSE_SPROT,                /**< PKSE SPROT clock */
    CLK_DBG_SPROT,                 /**< Debug SPROT clock */
    CLK_TRNG_SPROT,                /**< TRNG SPROT clock */

    /* Other main clocks */
    CLK_OTP_REF,                   /**< OTP reference clock */
    CLK_OTF_CRYPTO,                /**< OTF crypto clock */
    CLK_PDMA,                      /**< PDMA clock */
    CLK_SDMA,                      /**< SDMA clock */
    CLK_APP_CRYPTO,                /**< Application crypto clock */
    CLK_LCS,                       /**< LCS clock */
    CLK_TRNG,                      /**< TRNG clock */

    /* Configuration clocks (APB-based) */
    CLK_CFG_UART0,                 /**< UART0 configuration clock */
    CLK_CFG_UART1,                 /**< UART1 configuration clock */
    CLK_CFG_UART2,                 /**< UART2 configuration clock */
    CLK_CFG_UART3,                 /**< UART3 configuration clock */
    CLK_CFG_GPIO,                  /**< GPIO configuration clock */
    CLK_CFG_I2C0,                  /**< I2C master 0 configuration clock */
    CLK_CFG_I2C1,                  /**< I2C master 1 configuration clock */
    CLK_CFG_SPIM,                  /**< SPI master configuration clock */
    CLK_CFG_SPIS,                  /**< SPI slave configuration clock */
    CLK_CFG_I3C,                   /**< I3C configuration clock */
    CLK_CFG_XSPI,                  /**< XSPI configuration clock */
    CLK_CFG_PVT,                   /**< PVT configuration clock */
    CLK_CFG_ADC,                   /**< ADC configuration clock */
    CLK_CFG_PWM,                   /**< PWM configuration clock */
    CLK_CFG_PDM,                   /**< PDM configuration clock */

    /* Serial interface clocks with dividers */
    CLK_SER_UART0,                 /**< UART0 serial clock */
    CLK_SER_UART1,                 /**< UART1 serial clock */
    CLK_SER_UART2,                 /**< UART2 serial clock */
    CLK_SER_UART3,                 /**< UART3 serial clock */
    CLK_DEB_GPIO,                  /**< GPIO debounce clock */
    CLK_SER_I2C0,                 /**< I2C master 0 serial clock */
    CLK_SER_I2C1,                 /**< I2C master 1 serial clock */
    CLK_SER_SPIM,                  /**< SPI master serial clock */
    CLK_SER_SPIS,                  /**< SPI slave serial clock */
    CLK_SER_I3C,                   /**< I3C serial clock */
    CLK_SER_XSPI,                  /**< XSPI serial clock */
    CLK_HS_PVT,                    /**< High-speed PVT clock */
    CLK_CORE_ADC,                  /**< ADC core clock */
    CLK_PER_PWM,                   /**< PWM peripheral clock */
    CLK_SER_CAN0,                  /**< CAN0 serial clock */
    CLK_SER_CAN1,                  /**< CAN1 serial clock */
    CLK_SER_PDM,                   /**< PDM serial clock */
    CLK_REF_CALIB,                 /**< Reference calibration clock */

    /* Bus clocks */
    CLK_BUS_CAN0,                  /**< CAN0 bus clock */
    CLK_BUS_CAN1,                  /**< CAN1 bus clock */
    CLK_AXI_XSPI,                  /**< XSPI AXI clock */

    /* Test clocks */
    TEST_CLK_MCU_AHB,              /**< Test MCU AHB clock */
    CLK_CFG_LFRCOSC,
    MAX_CLOCKS_CLK,                /**< Maximum number of clocks */

} clk_ids_en;

/*******************************************************************************
*                          Clock Structure Definitions
******************************************************************************/

/**
 * \brief Clock operations structure
 */
typedef struct {
    clk_status_en (*enable)(clk_ids_en clk_id);
    clk_status_en (*disable)(clk_ids_en clk_id);
    int32_t (*is_enabled)(clk_ids_en clk_id);
    uint32_t (*get_rate)(clk_ids_en clk_id);
    uint32_t (*set_rate)(clk_ids_en clk_id, uint32_t rate);
    int32_t (*get_divider)(clk_ids_en clk_id);
    int32_t (*get_mux)(clk_ids_en clk_id);
    clk_status_en (*set_mux)(clk_ids_en clk_id, uint8_t clk_in);
    uint32_t (*get_parent_rate)(clk_ids_en clk_id);
} clk_ops_t;

/**
 * \brief Bitfield flags used with clocks
 */
 typedef union
 {
     uint8_t value;
     struct
     {
         uint8_t propagate_status : 1;     /**< bit 0 */
         uint8_t reserved1 : 7;        /**< bits 1-7 */
     };
 } clk_flags_t;

 /**
  * \brief Clock node metadata
  */
 typedef struct
 {
     clk_ids_en clk_id;
     clk_type_en clk_type;
     const char *name;
     uint8_t parent_id;
     uint8_t parent_id2;
     uint8_t num_children;
     uint8_t ref_count;
     uint8_t child_ref_count;
     uint32_t reg_base;
     uint32_t reg_offset;
     uint8_t position;
     uint32_t rate;
     uint16_t divider_mask;
     const clk_ops_t *p_clk_ops;
     clk_flags_t flags;
 } clk_info_t;

/**
 * \brief Clock divider pair structure
 */
typedef struct {
    clk_ids_en clk_id;             /**< Clock ID */
    uint32_t base_address;         /**< Base register address */
    uint32_t reg_offset;           /**< Register offset */
    uint8_t bit_pos;               /**< Bit position */
    const uint32_t *divider_vals;  /**< Array of divider values */
} clock_divider_pair_t;

/*******************************************************************************
*                          Hardware Register Definitions
*******************************************************************************/
/* CGL register bit positions */
#define CGL_DIV_SEL_POS             2      /* CGL divider select position */

#define HZ_TO_MHZ(hz) ((hz) / 1000000)

#define IS_CLK_REF_CLK(clk_id) (                \
    (clk_id == CLK_MCU_REF) ||     \
    (clk_id == CPU_CLK) ||      \
    (clk_id == SOC_BASE_CLK))


/* Field width definitions for register read/write operations */
#define FIELD_WIDTH_SINGLE_BIT      1       /* Single bit field width */
#define FIELD_WIDTH_THREE_BITS      3       /* 3-bit field width */
#define FIELD_WIDTH_FOUR_BITS       4       /* 4-bit field width */

/* Hardware register access macros */
#define HW_REG_READ_FIELD(addr, pos, width)    (((HW_REG_READ(addr)) >> (pos)) & ((1U << (width)) - 1))
#define HW_REG_WRITE_FIELD(addr, pos, width, val) do { \
                                                   uint32_t reg_val = HW_REG_READ(addr); \
                                                   reg_val &= ~(((1U << (width)) - 1) << (pos)); \
                                                   reg_val |= (((val) & ((1U << (width)) - 1)) << (pos)); \
                                                   HW_REG_WRITE((addr), reg_val); \
                                                 } while(0)

/* Error value for invalid operations */
#define CLK_ERROR_HARDWARE          (-1)
#define CLK_INVALID_VALUE           0xFFFFFFFF

/* PLL Rate Constants */
#define CLK_PLL_HIGH_RATE           600000000UL  /* 600 MHz */
#define CLK_PLL_MID_PLUS_RATE       400000000UL  /* 400 MHz */
#define CLK_PLL_MID_RATE            200000000UL  /* 200 MHz */
#define CLK_PLL_LOW_RATE            100000000UL  /* 100 MHz */
#define BYPASS_BOOT_RATE            25000000UL   /* 25 MHz */

/* PLL Mux Values */
#define BYPASS_PLL                  0
#define PLL_CGL_MUX_MAX_VAL         7

/* Clock Status Values */
#define CLK_STATUS_ENABLED          1
#define CLK_STATUS_DISABLED         0

/* Voltage Core Delay */
#define CLK_VCORE_DELAY             1000


/**
 * \brief   Write to a register using a bit mask.
 *
 * \details This macro:
 *          - Reads the register.
 *          - Clears the bits specified by the mask.
 *          - Sets new bits using the masked input value.
 *          - Writes back the modified register value.
 *
 * \param   reg_addr Address of the register.
 * \param   bit_mask Bit mask specifying the bits to update.
 * \param   value Value to write to the masked bits.
 */
 #define HW_REG_WRITE_MASK(reg_addr, bit_mask, value)        \
 do                                                          \
 {                                                           \
     uint32_t temp_reg;                                  \
     /* Read the current value of the register */        \
     temp_reg = HW_REG_READ((reg_addr));                 \
     /* Clear the bits specified by the mask */          \
     temp_reg &= ~(bit_mask);                            \
     /* Set the new bits using the value masked */       \
     temp_reg |= ((value) & (bit_mask));                 \
     /* Write the modified value back to the register */ \
     HW_REG_WRITE((reg_addr), temp_reg);                 \
 } while (0)

/* Missing intrinsic functions */
#ifndef __NOP
#define __NOP()     do { } while(0)
#endif

/*******************************************************************************
*                          Clock Flags
******************************************************************************/
#define PROPAGATE_STATUS_FLAG       0x01
#define ALWAYS_ON_FLAG              0x02
#define CRITICAL_FLAG               0x04

/*******************************************************************************
*                          Function Prototypes
******************************************************************************/

/**
 * \brief Initialize the clock tree with specified PLL configuration
 * \param pll_config PLL configuration setting
 * \return clk_status_en Status code indicating success or failure
 */
clk_status_en clk_soc_init_tree(clk_pll_config_en pll_config);

/**
 * \brief Enable a specific clock
 * \param clk_id Clock identifier to enable
 * \return clk_status_en Status code indicating success or failure
 */
clk_status_en clk_soc_enable(clk_ids_en clk_id);

/**
 * \brief Disable a specific clock
 * \param clk_id Clock identifier to disable
 * \return clk_status_en Status code indicating success or failure
 */
clk_status_en clk_soc_disable(clk_ids_en clk_id);

/**
 * \brief Force disable a specific clock
 * \param clk_id Clock identifier to force disable
 * \return clk_status_en Status code indicating success or failure
 */
clk_status_en clk_soc_force_disable(clk_ids_en clk_id);

/**
 * \brief Check if a clock is enabled
 * \param clk_id Clock identifier to check
 * \param out_status Pointer to store the enable status
 * \return clk_status_en Status code indicating success or failure
 */
clk_status_en clk_soc_is_enabled(clk_ids_en clk_id, clk_enable_status_en *out_status);

/**
 * \brief Set the rate of a specific clock
 * \param clk_id Clock identifier
 * \param rate Desired clock rate in Hz
 * \param out_rate Pointer to store the actual set rate
 * \return clk_status_en Status code indicating success or failure
 */
clk_status_en clk_soc_set_rate(clk_ids_en clk_id, uint32_t rate, uint32_t *out_rate);

/**
 * \brief Get the rate of a specific clock
 * \param clk_id Clock identifier
 * \param out_rate Pointer to store the clock rate in Hz
 * \return clk_status_en Status code indicating success or failure
 */
clk_status_en clk_soc_get_rate(clk_ids_en clk_id, uint32_t *out_rate);

/**
 * \brief Set PLL configuration
 * \param pll PLL identifier
 * \param pll_config PLL configuration setting
 * \return clk_status_en Status code indicating success or failure
 */
clk_status_en clk_soc_set_pll_config(clk_pll_en pll, clk_pll_config_en pll_config);

/**
 * \brief Get PLL configuration
 * \param pll PLL identifier
 * \param out_config Pointer to store the PLL configuration
 * \return clk_status_en Status code indicating success or failure
 */
clk_status_en clk_soc_get_pll_config(clk_pll_en pll, clk_pll_config_en *out_config);

/**
 * \brief Get the divider value of a specific clock
 * \param clk_id Clock identifier
 * \param out_divider Pointer to store the divider value
 * \return clk_status_en Status code indicating success or failure
 */
clk_status_en clk_soc_get_divider(clk_ids_en clk_id, int32_t *out_divider);

/**
 * \brief Set the mux selection for a specific clock
 * \param clk_id Clock identifier
 * \param mux_out Mux output selection
 * \return clk_status_en Status code indicating success or failure
 */
clk_status_en clk_soc_set_mux(clk_ids_en clk_id, uint8_t mux_out);

/**
 * \brief Log the tabular information of the clock tree
 */
void clk_soc_show_tree_info(void);

#ifdef __cplusplus
}
#endif

#endif /* _SL2610_CLK_H_ */
