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

#ifndef _XSPI_REG_H_
#define _XSPI_REG_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#ifndef __IOM
#define __IOM volatile            /* read/write */
#endif

#ifndef __IM
#define __IM volatile const       /* read-only */
#endif

#ifndef __OM
#define __OM volatile             /* write-only */
#endif
/**
 * @brief XSPI Register Map Structure
 *
 * All fields represent memory-mapped I/O registers.
 */
typedef volatile struct {
    __IOM uint32_t cmd_reg0;              /** 0x0000: Command Register 0 */
    __IOM uint32_t cmd_reg1;              /** 0x0004: Command Register 1 */
    __IOM uint32_t cmd_reg2;              /** 0x0008: Command Register 2 */
    __IOM uint32_t cmd_reg3;              /** 0x000C: Command Register 3 */
    __IOM uint32_t cmd_reg4;              /** 0x0010: Command Register 4 */
    uint32_t       RESERVED0[12];         /** 0x0014 - 0x0040: Reserved */
    __IOM uint32_t cmd_status;            /** 0x0044: Command Status */
    uint32_t       RESERVED1[46];         /** 0x0048 - 0x00FC: Reserved */
    __IOM uint32_t ctrl_status;           /** 0x0100: Control Status */
    uint32_t       RESERVED2[3];          /** 0x0104 - 0x010C: Reserved */
    __IOM uint32_t intr_status;           /** 0x0110: Interrupt Status */
    __IOM uint32_t intr_enable;           /** 0x0114: Interrupt Enable */
    uint32_t       RESERVED3[70];         /** 0x0118 - 0x022C: Reserved */
    __IOM uint32_t ctrl_config;           /** 0x0230: Control Configuration */
    uint32_t       RESERVED4[2];          /** 0x0234 - 0x0238: Reserved */
    __IOM uint32_t dma_settings;          /** 0x023C: DMA Settings */
    __IOM uint32_t sdma_size;             /** 0x0240: SDMA Size */
    __IOM uint32_t sdma_trd_info;         /** 0x0244: SDMA Thread Info */
    uint32_t       RESERVED5[80];         /** 0x0248 - 0x0384: Reserved */
    __IOM uint32_t xip_mode_cfg;          /** 0x0388: XIP Mode Configuration */
    uint32_t       RESERVED6[1];          /** 0x038C: Reserved */
    __IOM uint32_t global_seq_cfg;        /** 0x0390: Global Sequence Config */
    __IOM uint32_t global_seq_cfg_1;      /** 0x0394: Global Sequence Config 1 */
    __IOM uint32_t direct_access_cfg;     /** 0x0398: Direct Access Config */
    __IOM uint32_t direct_access_rmp;     /** 0x039C: Direct Access Remap */
    __IOM uint32_t direct_access_rmp_1;   /** 0x03A0: Direct Access Remap 1 */
    uint32_t       RESERVED7[31];         /** 0x03A4 - 0x041C: Reserved */
    __IOM uint32_t prog_seq_cfg_0;        /** 0x0420: Program Sequence Config 0 */
    __IOM uint32_t prog_seq_cfg_1;        /** 0x0424: Program Sequence Config 1 */
    __IOM uint32_t prog_seq_cfg_2;        /** 0x0428: Program Sequence Config 2 */
    uint32_t       RESERVED8[1];          /** 0x042C - 0x042F: Reserved */
    __IOM uint32_t read_seq_cfg_0;        /** 0x0430: Read Sequence Config 0 */
    __IOM uint32_t read_seq_cfg_1;        /** 0x0434: Read Sequence Config 1 */
    __IOM uint32_t read_seq_cfg_2;        /** 0x0438: Read Sequence Config 2 */
    uint32_t       RESERVED9[1];          /** 0x043C - 0x043F: Reserved */
    __IOM uint32_t we_seq_cfg_0;          /** 0x0440: Write Enable Sequence Config 0 */
    uint32_t       RESERVED10[3];         /** 0x0444 - 0x044C: Reserved */
    __IOM uint32_t stat_seq_cfg_0;        /** 0x0450: Status Sequence Config 0 */
    __IOM uint32_t stat_seq_cfg_1;        /** 0x0454: Status Sequence Config 1 */
    __IOM uint32_t stat_seq_cfg_2;        /** 0x0458: Status Sequence Config 2 */
    __IOM uint32_t stat_seq_cfg_3;        /** 0x045C: Status Sequence Config 3 */
    __IOM uint32_t stat_seq_cfg_4;        /** 0x0460: Status Sequence Config 4 */
    __IOM uint32_t stat_seq_cfg_5;        /** 0x0464: Status Sequence Config 5 */
    uint32_t       RESERVED11[1];         /** 0x0468: Reserved */
    __IOM uint32_t stat_seq_cfg_7;        /** 0x046C: Status Sequence Config 7 */
    __IOM uint32_t stat_seq_cfg_8;        /** 0x0470: Status Sequence Config 8 */
    uint32_t       RESERVED12[1];         /** 0x0474: Reserved */
    __IOM uint32_t stat_seq_cfg_10;       /** 0x0478: Status Sequence Config 10 */
    uint32_t       RESERVED13[673];       /** 0x047C - 0x0EFC: Reserved */
    __IOM uint32_t xspi_ctrl_version;     /** 0x0F00: XSPI Controller Version */
    __IOM uint32_t ctrl_features_reg;     /** 0x0F04: Controller Feature Register */
    uint32_t       RESERVED14[62];        /** 0x0F08 - 0x0FFC: Reserved */
    __IOM uint32_t wp_settings;           /** 0x1000: Write Protect Settings */
    __IOM uint32_t reset_pin_settings;    /** 0x1004: Reset Pin Settings */
    __IOM uint32_t clock_mode_settings;   /** 0x1008: Clock Mode Settings */
    __IOM uint32_t jedec_rst_timing_reg;  /** 0x100C: JEDEC Reset Timing */
    __IOM uint32_t dev_delay_reg;         /** 0x1010: Device Delay */
    uint32_t       RESERVED15[1];         /** 0x1014: Reserved */
    __IOM uint32_t dev_active_max_reg;    /** 0x1018: Device Active Max Time */
    uint32_t       RESERVED16[5];         /** 0x101C - 0x102F: Reserved */
    __IOM uint32_t dll_phy_update_cnt;    /** 0x1030: DLL PHY Update Count */
    __IOM uint32_t dll_phy_ctrl;          /** 0x1034: DLL PHY Control */
} xspi_reg_t;

/**
 * @brief XSPI PHY Register Map Structure
 *
 * Defines all the memory-mapped registers related to PHY timing,
 * delay, control, version, and GPIOs.
 */
typedef volatile struct {
    __IOM uint32_t reserved0[0x800];          /**< 0x0000 - 0x1FFC: Reserved to offset 0x2000 */
    __IOM uint32_t phy_dq_timing_reg;         /**< 0x2000: PHY DQ Timing Register */
    __IOM uint32_t phy_dqs_timing_reg;        /**< 0x2004: PHY DQS Timing Register */
    __IOM uint32_t phy_gate_lpbk_ctrl_reg;    /**< 0x2008: PHY Gate Loopback Ctrl Register */
    __IOM uint32_t phy_dll_master_ctrl_reg;   /**< 0x200C: PHY DLL Master Control Register */
    __IOM uint32_t phy_dll_slave_ctrl_reg;    /**< 0x2010: PHY DLL Slave Control Register */
    __IOM uint32_t phy_ie_timing_reg;         /**< 0x2014: PHY IE Timing Register */
    __IOM uint32_t phy_obs_reg_0;             /**< 0x2018: PHY Observation Register 0 */
    __IOM uint32_t phy_dll_obs_reg_0;         /**< 0x201C: PHY DLL Observation Register 0 */
    __IOM uint32_t phy_dll_obs_reg_1;         /**< 0x2020: PHY DLL Observation Register 1 */
    __IOM uint32_t reserved_1[2];             /**< 0x2024 - 0x2027: Reserved */
    __IOM uint32_t phy_static_togg_reg;       /**< 0x2028: PHY Static Toggle Register */
    __IOM uint32_t reserved_2[3];             /**< 0x202C - 0x2033: Reserved */
    __IOM uint32_t phy_wr_deskew_pd_ctrl_0_reg;/**< 0x2034: PHY Write Deskew Power-Down Ctrl */
    __IOM uint32_t reserved_3[15];            /**< 0x2038 - 0x206F: Reserved */
    __IOM uint32_t phy_version_reg;           /**< 0x2070: PHY Version Register */
    __IOM uint32_t phy_features_reg;          /**< 0x2074: PHY Features Register */
    __IOM uint32_t reserved_4[3];             /**< 0x2078 - 0x207F: Reserved */
    __IOM uint32_t phy_ctrl_reg;              /**< 0x2080: PHY Control Register */
    __IOM uint32_t phy_tsel_reg;              /**< 0x2084: PHY TSEL Register */
    __IOM uint32_t phy_gpio_ctrl_0;           /**< 0x2088: PHY GPIO Control 0 */
    __IOM uint32_t phy_gpio_ctrl_1;           /**< 0x208C: PHY GPIO Control 1 */
    __IOM uint32_t phy_gpio_status_0;         /**< 0x2090: PHY GPIO Status 0 */
    __IOM uint32_t phy_gpio_status_1;         /**< 0x2094: PHY GPIO Status 1 */
} xspi_phy_t;

/************************************************************************
                            XSPI Register
*************************************************************************/

#define XSPI_OP_WRSR        0x01
#define XSPI_OP_RDSR        0x05
#define XSPI_OP_WREN        0x06

/**
 * \addtogroup group_xspi_register_access
 * \{
 * \brief Register Access Macros for XSPI Controller
 */

#define XSPI_CMD_REG0(base)                (((xspi_reg_t *)(base))->cmd_reg0)
#define XSPI_CMD_REG1(base)                (((xspi_reg_t *)(base))->cmd_reg1)
#define XSPI_CMD_REG2(base)                (((xspi_reg_t *)(base))->cmd_reg2)
#define XSPI_CMD_REG3(base)                (((xspi_reg_t *)(base))->cmd_reg3)
#define XSPI_CMD_REG4(base)                (((xspi_reg_t *)(base))->cmd_reg4)
#define XSPI_CMD_STATUS(base)             (((xspi_reg_t *)(base))->cmd_status)

#define XSPI_CTRL_STATUS(base)            (((xspi_reg_t *)(base))->ctrl_status)
#define XSPI_INTR_STATUS(base)            (((xspi_reg_t *)(base))->intr_status)
#define XSPI_INTR_ENABLE(base)            (((xspi_reg_t *)(base))->intr_enable)

#define XSPI_CTRL_CONFIG(base)            (((xspi_reg_t *)(base))->ctrl_config)
#define XSPI_DMA_SETTINGS(base)           (((xspi_reg_t *)(base))->dma_settings)
#define XSPI_SDMA_SIZE(base)              (((xspi_reg_t *)(base))->sdma_size)
#define XSPI_SDMA_TRD_INFO(base)          (((xspi_reg_t *)(base))->sdma_trd_info)

#define XSPI_XIP_MODE_CFG(base)           (((xspi_reg_t *)(base))->xip_mode_cfg)
#define XSPI_GLOBAL_SEQ_CFG(base)         (((xspi_reg_t *)(base))->global_seq_cfg)
#define XSPI_GLOBAL_SEQ_CFG_1(base)       (((xspi_reg_t *)(base))->global_seq_cfg_1)

#define XSPI_DIRECT_ACCESS_CFG(base)      (((xspi_reg_t *)(base))->direct_access_cfg)
#define XSPI_DIRECT_ACCESS_RMP(base)      (((xspi_reg_t *)(base))->direct_access_rmp)
#define XSPI_DIRECT_ACCESS_RMP_1(base)    (((xspi_reg_t *)(base))->direct_access_rmp_1)

#define XSPI_PROG_SEQ_CFG_0(base)         (((xspi_reg_t *)(base))->prog_seq_cfg_0)
#define XSPI_PROG_SEQ_CFG_1(base)         (((xspi_reg_t *)(base))->prog_seq_cfg_1)
#define XSPI_PROG_SEQ_CFG_2(base)         (((xspi_reg_t *)(base))->prog_seq_cfg_2)

#define XSPI_READ_SEQ_CFG_0(base)         (((xspi_reg_t *)(base))->read_seq_cfg_0)
#define XSPI_READ_SEQ_CFG_1(base)         (((xspi_reg_t *)(base))->read_seq_cfg_1)
#define XSPI_READ_SEQ_CFG_2(base)         (((xspi_reg_t *)(base))->read_seq_cfg_2)

#define XSPI_WE_SEQ_CFG_0(base)           (((xspi_reg_t *)(base))->we_seq_cfg_0)

#define XSPI_STAT_SEQ_CFG_0(base)         (((xspi_reg_t *)(base))->stat_seq_cfg_0)
#define XSPI_STAT_SEQ_CFG_1(base)         (((xspi_reg_t *)(base))->stat_seq_cfg_1)
#define XSPI_STAT_SEQ_CFG_2(base)         (((xspi_reg_t *)(base))->stat_seq_cfg_2)
#define XSPI_STAT_SEQ_CFG_3(base)         (((xspi_reg_t *)(base))->stat_seq_cfg_3)
#define XSPI_STAT_SEQ_CFG_4(base)         (((xspi_reg_t *)(base))->stat_seq_cfg_4)
#define XSPI_STAT_SEQ_CFG_5(base)         (((xspi_reg_t *)(base))->stat_seq_cfg_5)
#define XSPI_STAT_SEQ_CFG_7(base)         (((xspi_reg_t *)(base))->stat_seq_cfg_7)
#define XSPI_STAT_SEQ_CFG_8(base)         (((xspi_reg_t *)(base))->stat_seq_cfg_8)
#define XSPI_STAT_SEQ_CFG_10(base)        (((xspi_reg_t *)(base))->stat_seq_cfg_10)

#define XSPI_CTRL_VERSION(base)           (((xspi_reg_t *)(base))->xspi_ctrl_version)
#define XSPI_CTRL_FEATURES(base)          (((xspi_reg_t *)(base))->ctrl_features_reg)

#define XSPI_WP_SETTINGS(base)            (((xspi_reg_t *)(base))->wp_settings)
#define XSPI_RESET_PIN_SETTINGS(base)     (((xspi_reg_t *)(base))->reset_pin_settings)
#define XSPI_CLOCK_MODE_SETTINGS(base)    (((xspi_reg_t *)(base))->clock_mode_settings)
#define XSPI_JEDEC_RST_TIMING(base)       (((xspi_reg_t *)(base))->jedec_rst_timing_reg)
#define XSPI_DEV_DELAY_REG(base)          (((xspi_reg_t *)(base))->dev_delay_reg)
#define XSPI_DEV_ACTIVE_MAX(base)         (((xspi_reg_t *)(base))->dev_active_max_reg)

#define XSPI_DLL_PHY_UPDATE_CNT(base)     (((xspi_reg_t *)(base))->dll_phy_update_cnt)
#define XSPI_DLL_PHY_CTRL(base)           (((xspi_reg_t *)(base))->dll_phy_ctrl)

/** \} group_xspi_register_access */

/**************************************************************************
 *                      XSPI PHY Register Accessor Macros
 **************************************************************************/

/**
 * \addtogroup group_xspi_phy_register_access
 * \{
 * \brief Direct access macros for XSPI PHY registers.
 */

#define XSPI_PHY_DQ_TIMING(base)             (((xspi_phy_t *)(base))->phy_dq_timing_reg)
#define XSPI_PHY_DQS_TIMING(base)            (((xspi_phy_t *)(base))->phy_dqs_timing_reg)
#define XSPI_PHY_GATE_LPBK_CTRL(base)        (((xspi_phy_t *)(base))->phy_gate_lpbk_ctrl_reg)
#define XSPI_PHY_DLL_MASTER_CTRL(base)       (((xspi_phy_t *)(base))->phy_dll_master_ctrl_reg)
#define XSPI_PHY_DLL_SLAVE_CTRL(base)        (((xspi_phy_t *)(base))->phy_dll_slave_ctrl_reg)
#define XSPI_PHY_IE_TIMING(base)             (((xspi_phy_t *)(base))->phy_ie_timing_reg)
#define XSPI_PHY_OBS_0(base)                 (((xspi_phy_t *)(base))->phy_obs_reg_0)
#define XSPI_PHY_DLL_OBS_0(base)             (((xspi_phy_t *)(base))->phy_dll_obs_reg_0)
#define XSPI_PHY_DLL_OBS_1(base)             (((xspi_phy_t *)(base))->phy_dll_obs_reg_1)
#define XSPI_PHY_STATIC_TOGG(base)           (((xspi_phy_t *)(base))->phy_static_togg_reg)
#define XSPI_PHY_WR_DESKEW_PD_CTRL_0(base)   (((xspi_phy_t *)(base))->phy_wr_deskew_pd_ctrl_0_reg)
#define XSPI_PHY_VERSION(base)               (((xspi_phy_t *)(base))->phy_version_reg)
#define XSPI_PHY_FEATURES(base)              (((xspi_phy_t *)(base))->phy_features_reg)
#define XSPI_PHY_CTRL(base)                  (((xspi_phy_t *)(base))->phy_ctrl_reg)
#define XSPI_PHY_TSEL(base)                  (((xspi_phy_t *)(base))->phy_tsel_reg)
#define XSPI_PHY_GPIO_CTRL_0(base)           (((xspi_phy_t *)(base))->phy_gpio_ctrl_0)
#define XSPI_PHY_GPIO_CTRL_1(base)           (((xspi_phy_t *)(base))->phy_gpio_ctrl_1)
#define XSPI_PHY_GPIO_STATUS_0(base)         (((xspi_phy_t *)(base))->phy_gpio_status_0)
#define XSPI_PHY_GPIO_STATUS_1(base)         (((xspi_phy_t *)(base))->phy_gpio_status_1)

/** \} */ /* End of group_xspi_phy_register_access */

/* Register CMD_REG1 */
#define XSPI_CMD_REG1_OFFSET                      0x0004
#define XSPI_CMD_REG1_SIZE                        32
#define XSPI_CMD_REG1_RESET                       0x00000000

/* Field: STIG_INST_TYPE */
#define STIG_INST_TYPE_POS                        0
#define STIG_INST_TYPE_WIDTH                      8
#define STIG_INST_TYPE_MASK                       (0xFF << STIG_INST_TYPE_POS)
#define STIG_INST_TYPE_SET(x)                     (((x) & 0xFF) << STIG_INST_TYPE_POS)
#define STIG_INST_TYPE_CLEAR                      (~STIG_INST_TYPE_MASK)
#define STIG_INST_TYPE_RESET                      0x00

/* Field: STIG_INST_DATA0 */
#define STIG_INST_DATA0_POS                       8
#define STIG_INST_DATA0_WIDTH                     8
#define STIG_INST_DATA0_MASK                      (0xFF << STIG_INST_DATA0_POS)
#define STIG_INST_DATA0_SET(x)                    (((x) & 0xFF) << STIG_INST_DATA0_POS)
#define STIG_INST_DATA0_CLEAR                     (~STIG_INST_DATA0_MASK)
#define STIG_INST_DATA0_RESET                     0x00

/* Field: STIG_INST_DATA1 */
#define STIG_INST_DATA1_POS                       16
#define STIG_INST_DATA1_WIDTH                     8
#define STIG_INST_DATA1_MASK                      (0xFF << STIG_INST_DATA1_POS)
#define STIG_INST_DATA1_SET(x)                    (((x) & 0xFF) << STIG_INST_DATA1_POS)
#define STIG_INST_DATA1_CLEAR                     (~STIG_INST_DATA1_MASK)
#define STIG_INST_DATA1_RESET                     0x00

/* Field: STIG_INST_ADDR0 */
#define STIG_INST_ADDR0_POS                       24
#define STIG_INST_ADDR0_WIDTH                     8
#define STIG_INST_ADDR0_MASK                      (0xFF << STIG_INST_ADDR0_POS)
#define STIG_INST_ADDR0_SET(x)                    (((x) & 0xFF) << STIG_INST_ADDR0_POS)
#define STIG_INST_ADDR0_CLEAR                     (~STIG_INST_ADDR0_MASK)
#define STIG_INST_ADDR0_RESET                     0x00

/* Register CMD_REG2 */
#define XSPI_CMD_REG2_OFFSET                      0x0008
#define XSPI_CMD_REG2_SIZE                        32
#define XSPI_CMD_REG2_RESET                       0x00000000

/* Field: STIG_INST_ADDR1 */
#define STIG_INST_ADDR1_POS                       0
#define STIG_INST_ADDR1_WIDTH                     8
#define STIG_INST_ADDR1_MASK                      (0xFF << STIG_INST_ADDR1_POS)
#define STIG_INST_ADDR1_SET(x)                    (((x) & 0xFF) << STIG_INST_ADDR1_POS)
#define STIG_INST_ADDR1_CLEAR                     (~STIG_INST_ADDR1_MASK)
#define STIG_INST_ADDR1_RESET                     0x00

/* Field: STIG_INST_ADDR2 */
#define STIG_INST_ADDR2_POS                       8
#define STIG_INST_ADDR2_WIDTH                     8
#define STIG_INST_ADDR2_MASK                      (0xFF << STIG_INST_ADDR2_POS)
#define STIG_INST_ADDR2_SET(x)                    (((x) & 0xFF) << STIG_INST_ADDR2_POS)
#define STIG_INST_ADDR2_CLEAR                     (~STIG_INST_ADDR2_MASK)
#define STIG_INST_ADDR2_RESET                     0x00

/* Field: STIG_INST_ADDR3 */
#define STIG_INST_ADDR3_POS                       16
#define STIG_INST_ADDR3_WIDTH                     8
#define STIG_INST_ADDR3_MASK                      (0xFF << STIG_INST_ADDR3_POS)
#define STIG_INST_ADDR3_SET(x)                    (((x) & 0xFF) << STIG_INST_ADDR3_POS)
#define STIG_INST_ADDR3_CLEAR                     (~STIG_INST_ADDR3_MASK)
#define STIG_INST_ADDR3_RESET                     0x00

/* Field: STIG_INST_ADDR4 */
#define STIG_INST_ADDR4_POS                       24
#define STIG_INST_ADDR4_WIDTH                     8
#define STIG_INST_ADDR4_MASK                      (0xFF << STIG_INST_ADDR4_POS)
#define STIG_INST_ADDR4_SET(x)                    (((x) & 0xFF) << STIG_INST_ADDR4_POS)
#define STIG_INST_ADDR4_CLEAR                     (~STIG_INST_ADDR4_MASK)
#define STIG_INST_ADDR4_RESET                     0x00

/* Register CMD_REG3 */
#define XSPI_CMD_REG3_OFFSET                      0x000C
#define XSPI_CMD_REG3_SIZE                        32
#define XSPI_CMD_REG3_RESET                       0x00000000

/* Field: STIG_INST_ADDR5 */
#define STIG_INST_ADDR5_POS                       0
#define STIG_INST_ADDR5_WIDTH                     8
#define STIG_INST_ADDR5_MASK                      (0xFF << STIG_INST_ADDR5_POS)
#define STIG_INST_ADDR5_SET(x)                    (((x) & 0xFF) << STIG_INST_ADDR5_POS)
#define STIG_INST_ADDR5_CLEAR                     (~STIG_INST_ADDR5_MASK)
#define STIG_INST_ADDR5_RESET                     0x00

/* Field: STIG_INST_CMD_EXT */
#define STIG_INST_CMD_EXT_POS                     8
#define STIG_INST_CMD_EXT_WIDTH                   8
#define STIG_INST_CMD_EXT_MASK                    (0xFF << STIG_INST_CMD_EXT_POS)
#define STIG_INST_CMD_EXT_SET(x)                  (((x) & 0xFF) << STIG_INST_CMD_EXT_POS)
#define STIG_INST_CMD_EXT_CLEAR                   (~STIG_INST_CMD_EXT_MASK)
#define STIG_INST_CMD_EXT_RESET                   0x00

/* Field: STIG_INST_CMD */
#define STIG_INST_CMD_POS                         16
#define STIG_INST_CMD_WIDTH                       8
#define STIG_INST_CMD_MASK                        (0xFF << STIG_INST_CMD_POS)
#define STIG_INST_CMD_SET(x)                      (((x) & 0xFF) << STIG_INST_CMD_POS)
#define STIG_INST_CMD_CLEAR                       (~STIG_INST_CMD_MASK)
#define STIG_INST_CMD_RESET                       0x00

/* Field: STIG_INST_DAT_NUM */
#define STIG_INST_DAT_NUM_POS                     24
#define STIG_INST_DAT_NUM_WIDTH                   4
#define STIG_INST_DAT_NUM_MASK                    (0xF << STIG_INST_DAT_NUM_POS)
#define STIG_INST_DAT_NUM_SET(x)                  (((x) & 0xF) << STIG_INST_DAT_NUM_POS)
#define STIG_INST_DAT_NUM_CLEAR                   (~STIG_INST_DAT_NUM_MASK)
#define STIG_INST_DAT_NUM_RESET                   0x0

/* Field: STIG_INST_ADDR_NUM */
#define STIG_INST_ADDR_NUM_POS                    28
#define STIG_INST_ADDR_NUM_WIDTH                  4
#define STIG_INST_ADDR_NUM_MASK                   (0xF << STIG_INST_ADDR_NUM_POS)
#define STIG_INST_ADDR_NUM_SET(x)                 (((x) & 0xF) << STIG_INST_ADDR_NUM_POS)
#define STIG_INST_ADDR_NUM_CLEAR                  (~STIG_INST_ADDR_NUM_MASK)
#define STIG_INST_ADDR_NUM_RESET                  0x0


/* Register CMD_REG4 */
#define XSPI_CMD_REG4_OFFSET                      0x0010
#define XSPI_CMD_REG4_SIZE                        32
#define XSPI_CMD_REG4_RESET                       0x00000000

/* Field: STIG_INST_ADDR_IOS */
#define STIG_INST_ADDR_IOS_POS                    0
#define STIG_INST_ADDR_IOS_WIDTH                  3
#define STIG_INST_ADDR_IOS_MASK                   (0x7 << STIG_INST_ADDR_IOS_POS)
#define STIG_INST_ADDR_IOS_SET(x)                 (((x) & 0x7) << STIG_INST_ADDR_IOS_POS)
#define STIG_INST_ADDR_IOS_CLEAR                  (~STIG_INST_ADDR_IOS_MASK)
#define STIG_INST_ADDR_IOS_RESET                  0x0

/* Field: STIG_INST_ADDR_EDGE */
#define STIG_INST_ADDR_EDGE_POS                   3
#define STIG_INST_ADDR_EDGE_WIDTH                 1
#define STIG_INST_ADDR_EDGE_MASK                  (0x1 << STIG_INST_ADDR_EDGE_POS)
#define STIG_INST_ADDR_EDGE_SET(x)                (((x) & 0x1) << STIG_INST_ADDR_EDGE_POS)
#define STIG_INST_ADDR_EDGE_CLEAR                 (~STIG_INST_ADDR_EDGE_MASK)
#define STIG_INST_ADDR_EDGE_RESET                 0x0

/* Field: STIG_INST_CMD_EXT_EN */
#define STIG_INST_CMD_EXT_EN_POS                  4
#define STIG_INST_CMD_EXT_EN_WIDTH                1
#define STIG_INST_CMD_EXT_EN_MASK                 (0x1 << STIG_INST_CMD_EXT_EN_POS)
#define STIG_INST_CMD_EXT_EN_SET(x)               (((x) & 0x1) << STIG_INST_CMD_EXT_EN_POS)
#define STIG_INST_CMD_EXT_EN_CLEAR                (~STIG_INST_CMD_EXT_EN_MASK)
#define STIG_INST_CMD_EXT_EN_RESET                0x0

/* Field: STIG_INST_CMD_IOS */
#define STIG_INST_CMD_IOS_POS                     8
#define STIG_INST_CMD_IOS_WIDTH                   3
#define STIG_INST_CMD_IOS_MASK                    (0x7 << STIG_INST_CMD_IOS_POS)
#define STIG_INST_CMD_IOS_SET(x)                  (((x) & 0x7) << STIG_INST_CMD_IOS_POS)
#define STIG_INST_CMD_IOS_CLEAR                   (~STIG_INST_CMD_IOS_MASK)
#define STIG_INST_CMD_IOS_RESET                   0x0

/* Field: STIG_INST_CMD_EDGE */
#define STIG_INST_CMD_EDGE_POS                    11
#define STIG_INST_CMD_EDGE_WIDTH                  1
#define STIG_INST_CMD_EDGE_MASK                   (0x1 << STIG_INST_CMD_EDGE_POS)
#define STIG_INST_CMD_EDGE_SET(x)                 (((x) & 0x1) << STIG_INST_CMD_EDGE_POS)
#define STIG_INST_CMD_EDGE_CLEAR                  (~STIG_INST_CMD_EDGE_MASK)
#define STIG_INST_CMD_EDGE_RESET                  0x0

/* Field: STIG_INST_BK_NUM */
#define STIG_INST_BK_NUM_POS                      12
#define STIG_INST_BK_NUM_WIDTH                    3
#define STIG_INST_BK_NUM_MASK                     (0x7 << STIG_INST_BK_NUM_POS)
#define STIG_INST_BK_NUM_SET(x)                   (((x) & 0x7) << STIG_INST_BK_NUM_POS)
#define STIG_INST_BK_NUM_CLEAR                    (~STIG_INST_BK_NUM_MASK)
#define STIG_INST_BK_NUM_RESET                    0x0

/* Field: STIG_INST_ADDR_SHIFT */
#define STIG_INST_ADDR_SHIFT_POS                  19
#define STIG_INST_ADDR_SHIFT_WIDTH                1
#define STIG_INST_ADDR_SHIFT_MASK                 (0x1 << STIG_INST_ADDR_SHIFT_POS)
#define STIG_INST_ADDR_SHIFT_SET(x)               (((x) & 0x1) << STIG_INST_ADDR_SHIFT_POS)
#define STIG_INST_ADDR_SHIFT_CLEAR                (~STIG_INST_ADDR_SHIFT_MASK)
#define STIG_INST_ADDR_SHIFT_RESET                0x0

/* Field: STIG_INST_XIP_ENABLE */
#define STIG_INST_XIP_ENABLE_POS                  20
#define STIG_INST_XIP_ENABLE_WIDTH                1
#define STIG_INST_XIP_ENABLE_MASK                 (0x1 << STIG_INST_XIP_ENABLE_POS)
#define STIG_INST_XIP_ENABLE_SET(x)               (((x) & 0x1) << STIG_INST_XIP_ENABLE_POS)
#define STIG_INST_XIP_ENABLE_CLEAR                (~STIG_INST_XIP_ENABLE_MASK)
#define STIG_INST_XIP_ENABLE_RESET                0x0

/* Field: STIG_INST_CRC_ENABLE */
#define STIG_INST_CRC_ENABLE_POS                  21
#define STIG_INST_CRC_ENABLE_WIDTH                1
#define STIG_INST_CRC_ENABLE_MASK                 (0x1 << STIG_INST_CRC_ENABLE_POS)
#define STIG_INST_CRC_ENABLE_SET(x)               (((x) & 0x1) << STIG_INST_CRC_ENABLE_POS)
#define STIG_INST_CRC_ENABLE_CLEAR                (~STIG_INST_CRC_ENABLE_MASK)
#define STIG_INST_CRC_ENABLE_RESET                0x0

/* Field: STIG_INST_CRC_VARIANT_ENABLE */
#define STIG_INST_CRC_VARIANT_ENABLE_POS          22
#define STIG_INST_CRC_VARIANT_ENABLE_WIDTH        1
#define STIG_INST_CRC_VARIANT_ENABLE_MASK         (0x1 << STIG_INST_CRC_VARIANT_ENABLE_POS)
#define STIG_INST_CRC_VARIANT_ENABLE_SET(x)       (((x) & 0x1) << STIG_INST_CRC_VARIANT_ENABLE_POS)
#define STIG_INST_CRC_VARIANT_ENABLE_CLEAR        (~STIG_INST_CRC_VARIANT_ENABLE_MASK)
#define STIG_INST_CRC_VARIANT_ENABLE_RESET        0x0

/* Field: STIG_INST_LINK */
#define STIG_INST_LINK_POS                        28
#define STIG_INST_LINK_WIDTH                      1
#define STIG_INST_LINK_MASK                       (0x1 << STIG_INST_LINK_POS)
#define STIG_INST_LINK_SET(x)                     (((x) & 0x1) << STIG_INST_LINK_POS)
#define STIG_INST_LINK_CLEAR                      (~STIG_INST_LINK_MASK)
#define STIG_INST_LINK_RESET                      0x0

/* Field: STIG_INST_TCMS_EN */
#define STIG_INST_TCMS_EN_POS                     29
#define STIG_INST_TCMS_EN_WIDTH                   1
#define STIG_INST_TCMS_EN_MASK                    (0x1 << STIG_INST_TCMS_EN_POS)
#define STIG_INST_TCMS_EN_SET(x)                  (((x) & 0x1) << STIG_INST_TCMS_EN_POS)
#define STIG_INST_TCMS_EN_CLEAR                   (~STIG_INST_TCMS_EN_MASK)
#define STIG_INST_TCMS_EN_RESET                   0x0

//phy_dqs_timing_reg 0x2004
#define LPBK_DQS_SET_POS     20
#define INTERNAL_LPBK_DQS   0b011
#define DQS_FROM_DEVICE     0b000

//phy_gate_lpbk_ctrl_reg  0x2008
#define RD_DEL_SEL_POS   19
#define RD_DELAY         4

#define XSPI_CLOCK_MODE_0            0
#define XSPI_CLOCK_MODE_3            1

/* CMD_REG1 (Offset 0x0000) */
#define STIG_INST_TYPE_POS           0    /* Instruction type */
#define STIG_INST_DATA0_POS          8    /* Data byte 0 */
#define STIG_INST_DATA1_POS         16    /* Data byte 1 */
#define STIG_INST_ADDR0_POS         24    /* Address byte 0 */

/* CMD_REG2 (Offset 0x0004) */
#define STIG_INST_ADDR1_POS          0    /* Address byte 1 */
#define STIG_INST_ADDR2_POS          8    /* Address byte 2 */
#define STIG_INST_ADDR3_POS         16    /* Address byte 3 */
#define STIG_INST_ADDR4_POS         24    /* Address byte 4 */

/* CMD_REG3 (Offset 0x0008) */
#define STIG_INST_ADDR5_POS          0    /* Address byte 5 */
#define STIG_INST_CMD_EXT_POS        8    /* Extended command */
#define STIG_INST_CMD_POS           16    /* Command opcode */
#define STIG_INST_DAT_NUM_POS       24    /* Number of data bytes */
#define STIG_INST_ADDR_NUM_POS      28    /* Number of address bytes */

/* CMD_REG4 (Offset 0x000C) */
#define STIG_INST_ADDR_IOS_POS               0    /* Address IO lines */
#define STIG_INST_ADDR_EDGE_POS              3    /* Address edge type */
#define STIG_INST_CMD_EXT_EN_POS             4    /* Enable extended command */
#define STIG_INST_CMD_IOS_POS                8    /* Command IO lines */
#define STIG_INST_CMD_EDGE_POS              11    /* Command edge type */
#define STIG_INST_BK_NUM_POS                12    /* Bank number */
#define STIG_INST_ADDR_SHIFT_POS            19    /* Address shift */
#define STIG_INST_XIP_ENABLE_POS            20    /* XIP mode enable */
#define STIG_INST_CRC_ENABLE_POS            21    /* CRC enable */
#define STIG_INST_CRC_VARIANT_ENABLE_POS    22    /* CRC variant enable */
#define STIG_INST_LINK_POS                  28    /* Link next instruction */
#define STIG_INST_TCMS_EN_POS               29    /* TCMS enable */

/* Glue Data STIG Instruction bit positions */
#define GLUE_DATA_STIG_CRC_CHUNK_SIZE_POS       24  /* CRC chunk size */
#define GLUE_DATA_STIG_CRC_INV_POS              23  /* Invert CRC */
#define GLUE_DATA_STIG_CRC_OE_POS               22  /* CRC output enable */
#define GLUE_DATA_STIG_CRC_EN_POS               21  /* CRC enable */
#define GLUE_DATA_STIG_CRC_UAL_CHUNK_EN_POS     20  /* UAL chunking enable */
#define GLUE_DATA_STIG_CRC_UAL_CHUNK_CHK_POS    19  /* UAL chunk check */
#define GLUE_DATA_STIG_DATA_SWAP_POS            16  /* Byte swap enable */
#define GLUE_DATA_STIG_BK_NUM_POS               12  /* Bank number */
#define GLUE_DATA_STIG_DATA_EDGE_POS            11  /* Data edge type */
#define GLUE_DATA_STIG_DATA_IOS_POS              8  /* Data IO lines */
#define GLUE_DATA_STIG_DIR_POS                   4  /* 0=read, 1=write */
#define GLUE_DATA_STIG_READ                      0
#define GLUE_DATA_STIG_WRITE                     1
#define GLUE_DATA_STIG_DATA_PER_ADDR_POS         28  /* Data per address */
#define GLUE_DATA_STIG_DUMMY_NUM_POS             20  /* Dummy cycles */
#define GLUE_DATA_STIG_HF_READ_BOUND_POS         19  /* High-frequency read bound */
#define GLUE_DATA_STIG_DATA_NUM_H16_POS           0  /* Data num high (in 16-bit glue reg) */
#define GLUE_DATA_STIG_DATA_NUM_L16_POS          16  /* Data num low (in 16-bit glue reg) */
#define GLUE_DATA_STIG_STATUS_SRC_POS            24  /* Status source */
#define GLUE_DATA_STIG_INST_TYPE_POS              0  /* Instruction type */

/* CMD_STATUS register (Offset 0x0044) */
#define CMD_STATUS_DATA_FROM_DEV_POS            16
#define CMD_STATUS_DATA_FROM_DEV_MSK     0xFFFF0000
#define CMD_ERROR_POS                            0
#define CMD_ERROR                                 1

/* CTRL_STATUS register (Offset 0x0100) */
#define XSPI_CTRL_STATUS_INIT_COMP_POS          16  /* Controller init complete */
#define XSPI_CTRL_STATUS_CTRL_BUSY_POS           7  /* Controller busy flag */
#define XSPI_CTRL_STATUS_CTRL_BUSY_MSK       0x80
#define XSPI_CTRL_STATUS_GCMD_ENG_BUSY_POS       3  /* GCMD engine busy (direct mode) */
#define XSPI_CTRL_STATUS_GCMD_ENG_BUSY_MSK    0x08

/* INTR_STATUS register (Offset 0x0110) */
#define XSPI_INTR_STATUS_DIR_DEV_ERR_POS          28  /* Direct access device error */
#define XSPI_INTR_STATUS_DIR_DEV_ERR_MASK         0x10000000

#define XSPI_INTR_STATUS_DIR_ECC_CORR_ERR_POS     27  /* ECC corrected error */
#define XSPI_INTR_STATUS_DIR_ECC_CORR_ERR_MASK    0x08000000

#define XSPI_INTR_STATUS_DIR_CMD_ERR_POS          26  /* Command format error */
#define XSPI_INTR_STATUS_DIR_CMD_ERR_MASK         0x04000000

#define XSPI_INTR_STATUS_DIR_DQS_ERR_POS          25  /* DQS error */
#define XSPI_INTR_STATUS_DIR_DQS_ERR_MASK         0x02000000

#define XSPI_INTR_STATUS_DIR_CRC_ERR_POS          24  /* CRC check failed */
#define XSPI_INTR_STATUS_DIR_CRC_ERR_MASK         0x01000000

#define XSPI_INTR_STATUS_STIG_DONE_POS            23  /* STIG operation completed */
#define XSPI_INTR_STATUS_STIG_DONE_MASK           (1U << XSPI_INTR_STATUS_STIG_DONE_POS)

#define XSPI_INTR_STATUS_SDMA_ERR_POS             22  /* SDMA error */
#define XSPI_INTR_STATUS_SDMA_ERR_MASK            (1U << XSPI_INTR_STATUS_SDMA_ERR_POS)

#define XSPI_INTR_STATUS_SDMA_TRIG_POS            21  /* SDMA trigger */
#define XSPI_INTR_STATUS_SDMA_TRIG_MASK           (1U << XSPI_INTR_STATUS_SDMA_TRIG_POS)

#define XSPI_INTR_STATUS_CMD_IGNORED_POS          20  /* Command ignored */
#define XSPI_INTR_STATUS_CMD_IGNORED_MASK         (1U << XSPI_INTR_STATUS_CMD_IGNORED_POS)

#define XSPI_INTR_STATUS_CTRL_IDLE_POS            16  /* Controller idle */
#define XSPI_INTR_STATUS_CTRL_IDLE_MASK           (1U << XSPI_INTR_STATUS_CTRL_IDLE_POS)


/* CTRL_CONFIG register (Offset 0x0230) */
#define XSPI_CTRL_CONFIG_WORK_MODE_POS            5   /* Controller work mode */


/* Register sdma_size */
#define XSPI_CTRL_sdma_size_OFFSET                                                  0x240
#define XSPI_CTRL_sdma_size_SIZE                                                    32
#define XSPI_CTRL_sdma_size_RESET                                                   0x0

/* Fields for register sdma_size */

/* Field sdma_size definitions */
#define XSPI_CTRL_sdma_size__sdma_size_POS                                          0
#define XSPI_CTRL_sdma_size__sdma_size_WIDTH                                        32
#define XSPI_CTRL_sdma_size__sdma_size_MASK                                         (0xffffffff << XSPI_CTRL_sdma_size__sdma_size_POS)
#define XSPI_CTRL_sdma_size__sdma_size_SET(x)                                       (((x) & 0xffffffff ) << XSPI_CTRL_sdma_size__sdma_size_POS)
#define XSPI_CTRL_sdma_size__sdma_size_CLEAR                                        (~XSPI_CTRL_sdma_size__sdma_size_MASK)





/* Register sdma_trd_info */
#define XSPI_CTRL_sdma_trd_info_OFFSET                                              0x244
#define XSPI_CTRL_sdma_trd_info_SIZE                                                32
#define XSPI_CTRL_sdma_trd_info_RESET                                               0x0

/* Fields for register sdma_trd_info */

/* Field sdma_dir definitions */
#define XSPI_CTRL_sdma_trd_info__sdma_dir_POS                                       8
#define XSPI_CTRL_sdma_trd_info__sdma_dir_WIDTH                                     1
#define XSPI_CTRL_sdma_trd_info__sdma_dir_MASK                                      (0x1 << XSPI_CTRL_sdma_trd_info__sdma_dir_POS)
#define XSPI_CTRL_sdma_trd_info__sdma_dir_SET(x)                                    (((x) & 0x1 ) << XSPI_CTRL_sdma_trd_info__sdma_dir_POS)
#define XSPI_CTRL_sdma_trd_info__sdma_dir_CLEAR                                     (~XSPI_CTRL_sdma_trd_info__sdma_dir_MASK)


/* Register xip_mode_cfg */
#define XSPI_CTRL_xip_mode_cfg_OFFSET                                               0x388
#define XSPI_CTRL_xip_mode_cfg_SIZE                                                 32
#define XSPI_CTRL_xip_mode_cfg_RESET                                                0xFF0000

/* Fields for register xip_mode_cfg */

/* Field xip_en definitions */
#define XSPI_CTRL_xip_mode_cfg__xip_en_POS                                          0
#define XSPI_CTRL_xip_mode_cfg__xip_en_WIDTH                                        8
#define XSPI_CTRL_xip_mode_cfg__xip_en_MASK                                         (0xff << XSPI_CTRL_xip_mode_cfg__xip_en_POS)
#define XSPI_CTRL_xip_mode_cfg__xip_en_SET(x)                                       (((x) & 0xff ) << XSPI_CTRL_xip_mode_cfg__xip_en_POS)
#define XSPI_CTRL_xip_mode_cfg__xip_en_CLEAR                                        (~XSPI_CTRL_xip_mode_cfg__xip_en_MASK)

/* Field xip_en_mb_val definitions */
#define XSPI_CTRL_xip_mode_cfg__xip_en_mb_val_POS                                   8
#define XSPI_CTRL_xip_mode_cfg__xip_en_mb_val_WIDTH                                 8
#define XSPI_CTRL_xip_mode_cfg__xip_en_mb_val_MASK                                  (0xff << XSPI_CTRL_xip_mode_cfg__xip_en_mb_val_POS)
#define XSPI_CTRL_xip_mode_cfg__xip_en_mb_val_SET(x)                                (((x) & 0xff ) << XSPI_CTRL_xip_mode_cfg__xip_en_mb_val_POS)
#define XSPI_CTRL_xip_mode_cfg__xip_en_mb_val_CLEAR                                 (~XSPI_CTRL_xip_mode_cfg__xip_en_mb_val_MASK)

/* Field xip_dis_mb_val definitions */
#define XSPI_CTRL_xip_mode_cfg__xip_dis_mb_val_POS                                  16
#define XSPI_CTRL_xip_mode_cfg__xip_dis_mb_val_WIDTH                                8
#define XSPI_CTRL_xip_mode_cfg__xip_dis_mb_val_MASK                                 (0xff << XSPI_CTRL_xip_mode_cfg__xip_dis_mb_val_POS)
#define XSPI_CTRL_xip_mode_cfg__xip_dis_mb_val_SET(x)                               (((x) & 0xff ) << XSPI_CTRL_xip_mode_cfg__xip_dis_mb_val_POS)
#define XSPI_CTRL_xip_mode_cfg__xip_dis_mb_val_CLEAR                                (~XSPI_CTRL_xip_mode_cfg__xip_dis_mb_val_MASK)



/* XIP_MODE_CFG register (Offset 0x0388) */
#define XIP_EN_MSK                                0xFF       /* XIP enable bitmask */
#define XIP_EN_MB_VAL_POS                         8          /* Match byte value for enabling XIP */
#define XIP_DIS_MB_VAL_POS                        16         /* Match byte value for disabling XIP */


/* GLOBAL_SEQ_CFG register (Offset 0x0390) */
#define GLOBAL_SEQ_CFG_SEQ_TYPE_POS               23         /* Sequence type position */
#define GLOBAL_SEQ_CFG_SEQ_TYPE_MSK               0x01800000 /* Sequence type mask */


/* DIRECT_ACCESS_CFG register (Offset 0x0398) */
#define MODE_BIT_XIP_EN_POS                 8    /* XIP enable bit position */
#define MODE_BIT_XIP_DIS_POS                9    /* XIP disable bit position */
#define DIRECT_ACCESS_CFG_RMP_ADDR_EN_POS  12    /* Remap address enable bit */

#define RMP_ADDR_EN                         1    /* Remap enable: 1 = enabled */
#define RMP_ADDR_DISABLE                    0    /* Remap disable: 0 = disabled */

/* PROG_SEQ_CFG_0 register (Offset 0x0420) */
#define PROG_SEQ_P1_DUMMY_CNT_POS           24    /* Dummy cycle count position */
#define PROG_SEQ_P1_DUMMY_CNT_BITS          0x3F
#define PROG_SEQ_P1_DUMMY_CNT_MSK          (PROG_SEQ_P1_DUMMY_CNT_BITS << PROG_SEQ_P1_DUMMY_CNT_POS)

#define PROG_SEQ_P1_DATA_EDGE_POS           23    /* Data edge (0=STR, 1=DTR) */
#define PROG_SEQ_P1_DATA_EDGE_BITS          0x1

#define PROG_SEQ_P1_DATA_IOS_POS            20    /* Data IO lines (00=1S, 01=2S, 10=4S, 11=8S) */
#define PROG_SEQ_P1_DATA_IOS_BITS           0x3

#define PROG_SEQ_P1_ADDR_EDGE_POS           19    /* Address edge */
#define PROG_SEQ_P1_ADDR_EDGE_BITS          0x1

#define PROG_SEQ_P1_ADDR_IOS_POS            16    /* Address IO lines */
#define PROG_SEQ_P1_ADDR_IOS_BITS           0x3

#define PROG_SEQ_P1_ADDR_CNT_POS            12    /* Address byte count */
#define PROG_SEQ_P1_ADDR_CNT_BITS           0x7

#define PROG_SEQ_P1_CMD_EDGE_POS            11    /* Command edge */
#define PROG_SEQ_P1_CMD_EDGE_BITS           0x1

#define PROG_SEQ_P1_CMD_IOS_POS              8    /* Command IO lines */
#define PROG_SEQ_P1_CMD_IOS_BITS            0x3

#define PROG_SEQ_P1_CMD_VAL_POS              0    /* Command opcode */
#define PROG_SEQ_P1_CMD_VAL_BITS            0xFF

//read_seq_cfg_0   0x0430
#define READ_SEQ_P1_DUMMY_CNT_POS   (24)
#define READ_SEQ_P1_DUMMY_CNT_BITS   (0X3F)
#define READ_SEQ_P1_DUMMY_CNT_MSK     (READ_SEQ_P1_DUMMY_CNT_BITS << READ_SEQ_P1_DUMMY_CNT_POS)
#define READ_SEQ_P1_DUMMY_CNT_DISABLE   0

#define READ_SEQ_P1_DATA_EDGE_POS   (23)
#define READ_SEQ_P1_DATA_EDGE_BITS   (0X1)

#define READ_SEQ_P1_DATA_IOS_POS   20
#define READ_SEQ_P1_DATA_IOS_BITS  0b11


#define READ_SEQ_P1_ADDR_EDGE_POS   19
#define READ_SEQ_P1_ADDR_EDGE_BITS  0b1

#define READ_SEQ_P1_ADDR_IOS_POS   16
#define READ_SEQ_P1_ADDR_IOS_BITS   0b11

#define READ_SEQ_P1_ADDR_CNT_POS   12
#define READ_SEQ_P1_ADDR_CNT_BITS   0b111

#define READ_SEQ_P1_CMD_EDGE_POS   11
#define READ_SEQ_P1_CMD_EDGE_BITS   0b1

#define READ_SEQ_P1_CMD_IOS_POS   8
#define READ_SEQ_P1_CMD_IOS_BITS   0b11

#define READ_SEQ_P1_CMD_VAL_POS   0
#define READ_SEQ_P1_CMD_VAL_BITS   0xFF


/* Register read_seq_cfg_1 */
#define XSPI_CTRL_read_seq_cfg_1_OFFSET                                             0x434
#define XSPI_CTRL_read_seq_cfg_1_SIZE                                               32
#define XSPI_CTRL_read_seq_cfg_1_RESET                                              0xfc00

/* Fields for register read_seq_cfg_1 */

/* Field read_seq_p1_cmd_ext_en definitions */
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_en_POS                        0
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_en_WIDTH                      1
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_en_MASK                       (0x1 << XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_en_POS)
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_en_SET(x)                     (((x) & 0x1 ) << XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_en_POS)
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_en_CLEAR                      (~XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_en_MASK)

/* Field read_seq_p1_cmd_ext_val definitions */
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_val_POS                       8
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_val_WIDTH                     8
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_val_MASK                      (0xff << XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_val_POS)
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_val_SET(x)                    (((x) & 0xff ) << XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_val_POS)
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_val_CLEAR                     (~XSPI_CTRL_read_seq_cfg_1__read_seq_p1_cmd_ext_val_MASK)

/* Field read_seq_p1_mb_dummy_cnt definitions */
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_dummy_cnt_POS                      24
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_dummy_cnt_WIDTH                    6
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_dummy_cnt_MASK                     (0x3f << XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_dummy_cnt_POS)
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_dummy_cnt_SET(x)                   (((x) & 0x3f ) << XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_dummy_cnt_POS)
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_dummy_cnt_CLEAR                    (~XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_dummy_cnt_MASK)

/* Field read_seq_p1_mb_en definitions */
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_en_POS                             31
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_en_WIDTH                           1
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_en_MASK                            (0x1 << XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_en_POS)
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_en_SET(x)                          (((x) & 0x1 ) << XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_en_POS)
#define XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_en_CLEAR                           (~XSPI_CTRL_read_seq_cfg_1__read_seq_p1_mb_en_MASK)


/* Register read_seq_cfg_2 */
#define XSPI_CTRL_read_seq_cfg_2_OFFSET                                             0x438
#define XSPI_CTRL_read_seq_cfg_2_SIZE                                               32
#define XSPI_CTRL_read_seq_cfg_2_RESET                                              0xf0a

/* Fields for register read_seq_cfg_2 */

/* Field read_seq_p2_mask_cmd_mod definitions */
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_mask_cmd_mod_POS                      2
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_mask_cmd_mod_WIDTH                    1
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_mask_cmd_mod_MASK                     (0x1 << XSPI_CTRL_read_seq_cfg_2__read_seq_p2_mask_cmd_mod_POS)
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_mask_cmd_mod_SET(x)                   (((x) & 0x1 ) << XSPI_CTRL_read_seq_cfg_2__read_seq_p2_mask_cmd_mod_POS)
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_mask_cmd_mod_CLEAR                    (~XSPI_CTRL_read_seq_cfg_2__read_seq_p2_mask_cmd_mod_MASK)

/* Field read_seq_p2_hf_bound_en definitions */
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_hf_bound_en_POS                       3
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_hf_bound_en_WIDTH                     1
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_hf_bound_en_MASK                      (0x1 << XSPI_CTRL_read_seq_cfg_2__read_seq_p2_hf_bound_en_POS)
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_hf_bound_en_SET(x)                    (((x) & 0x1 ) << XSPI_CTRL_read_seq_cfg_2__read_seq_p2_hf_bound_en_POS)
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_hf_bound_en_CLEAR                     (~XSPI_CTRL_read_seq_cfg_2__read_seq_p2_hf_bound_en_MASK)

/* Field read_seq_p2_latency_cnt definitions */
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_latency_cnt_POS                       8
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_latency_cnt_WIDTH                     6
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_latency_cnt_MASK                      (0x3f << XSPI_CTRL_read_seq_cfg_2__read_seq_p2_latency_cnt_POS)
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_latency_cnt_SET(x)                    (((x) & 0x3f ) << XSPI_CTRL_read_seq_cfg_2__read_seq_p2_latency_cnt_POS)
#define XSPI_CTRL_read_seq_cfg_2__read_seq_p2_latency_cnt_CLEAR                     (~XSPI_CTRL_read_seq_cfg_2__read_seq_p2_latency_cnt_MASK)


/* Register we_seq_cfg_0 */
#define XSPI_CTRL_we_seq_cfg_0_OFFSET                                               0x440
#define XSPI_CTRL_we_seq_cfg_0_SIZE                                                 32
#define XSPI_CTRL_we_seq_cfg_0_RESET                                                0x1f90006

/* Fields for register we_seq_cfg_0 */

/* Field we_seq_p1_cmd_val definitions */
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_val_POS                               0
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_val_WIDTH                             8
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_val_MASK                              (0xff << XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_val_POS)
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_val_SET(x)                            (((x) & 0xff ) << XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_val_POS)
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_val_CLEAR                             (~XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_val_MASK)

/* Field we_seq_p1_cmd_ios definitions */
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ios_POS                               8
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ios_WIDTH                             2
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ios_MASK                              (0x3 << XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ios_POS)
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ios_SET(x)                            (((x) & 0x3 ) << XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ios_POS)
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ios_CLEAR                             (~XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_ios_MASK)

/* Field we_seq_p1_cmd_edge definitions */
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_edge_POS                              11
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_edge_WIDTH                            1
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_edge_MASK                             (0x1 << XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_edge_POS)
#define XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_edge_SET(x)                           (((x) & 0x1 ) << XSPI_CTRL_we_seq_cfg_0__we_seq_p1_cmd_edge_POS)



/* WE_SEQ_CFG_0 register (Offset 0x0440) */
#define WE_SEQ_P1_EN_POS                    24    /* Sequence enable */
#define WE_SEQ_P1_EN_BITS                   1

#define WE_SEQ_P1_CMD_EXT_VAL_POS           16    /* Extended command value */
#define WE_SEQ_P1_CMD_EXT_EN_POS            15    /* Extended command enable */

#define WE_SEQ_P1_CMD_EDGE_POS              11    /* Command edge (0=STR, 1=DTR) */
#define WE_SEQ_P1_CMD_EDGE_BITS             1

#define WE_SEQ_P1_CMD_IOS_POS                8    /* Command IO lines */
#define WE_SEQ_P1_CMD_IOS_BITS              0x3

#define WE_SEQ_P1_CMD_VAL_POS                0    /* Command opcode */
#define WE_SEQ_P1_CMD_VAL_BITS              0xFF


/* STAT_SEQ_CFG_0 register (Offset 0x0450) */
#define STAT_SEQ_P1_DATA_EDGE_POS           22    /* Data edge */
#define STAT_SEQ_P1_DATA_EDGE_BITS           0x1

#define STAT_SEQ_P1_DATA_IOS_POS            20    /* Data IO lines */
#define STAT_SEQ_P1_DATA_IOS_BITS           0x3

#define STAT_SEQ_P1_ADDR_EDGE_POS           12    /* Address edge */
#define STAT_SEQ_P1_ADDR_EDGE_BITS          0x1

#define STAT_SEQ_P1_ADDR_IOS_POS            10    /* Address IO lines */
#define STAT_SEQ_P1_ADDR_IOS_BITS           0x3

#define STAT_SEQ_P1_ADDR_CNT_POS             8    /* Address byte count */
#define STAT_SEQ_P1_ADDR_CNT_BITS           0x3

#define STAT_SEQ_P1_CMD_EXT_EN_POS           5    /* Extended command enable */
#define STAT_SEQ_P1_CMD_EDGE_POS             4    /* Command edge */
#define STAT_SEQ_P1_CMD_IOS_POS              0    /* Command IO lines */
#define STAT_SEQ_P1_CMD_IOS_BITS            0x3


/* STAT_SEQ_CFG_1 register (Offset 0x0454) */
#define STAT_SEQ_P1_PROG_FAIL_ADDR_EN_POS   22    /* Enable address phase for program fail polling */
#define STAT_SEQ_P1_PROG_FAIL_DUMMY_CNT_POS 16    /* Dummy cycles for program fail polling */
#define STAT_SEQ_P1_DEV_RDY_ADDR_EN_POS      6    /* Enable address phase for device ready polling */
#define STAT_SEQ_P1_DEV_RDY_DUMMY_CNT_POS    0    /* Dummy cycles for device ready polling */


/* STAT_SEQ_CFG_2 register (Offset 0x0458) */
#define STAT_SEQ_P1_PROG_FAIL_CMD_VAL_POS   24    /* Command value for program fail polling */
#define STAT_SEQ_P1_DEV_RDY_CMD_VAL_POS      0    /* Command value for device ready polling */

/* Controller work mode enum */
enum xspi_work_mode {
    DIRECT = 0,
    STIG   = 1
};

/*!
 * @brief single/double data rate configuration (sampling on which clock edge)
 */
enum data_rate {
    SDR = 0,
    DDR = 1
};

/*!
 * @brief number of I/O lines
 */
enum io_lines {
    IO1 = 0,
    IO2 = 1,
    IO4 = 2,
    IO8 = 3
};

//cmd/data/addr edge/io mode
#define  STR1   0b0000    //SDR-1bit
#define  STR2   0b0001    //SDR-2bit
#define  STR4   0b0010    //SDR-4bit
#define  STR8   0b0011    //SDR-8bit

#define  DTR1   0b1000    //DDR-1bit
#define  DTR2   0b1001    //DDR-2bit
#define  DTR4   0b1010    //DDR-4bit
#define  DTR8   0b1011    //DDR-8bit

#define XIP_en_mb_val_GD 0x20   //(M5-4)=(1,0)
#define XIP_dis_mb_val_GD 0x00  //(M5-4)!=(1,0)

#define XIP_en_mb_val_MX 0xA5
#define XIP_dis_mb_val_MX 0x00

/*TODO Check Values Maintained per FLASH type*/
#define XIP_en_mb_val    0x20
#define XIP_dis_mb_val   0x00

typedef struct
{
    uint8_t stig_cmd;
    uint8_t ext_cmd;
    uint8_t ext_cmd_en;
    uint8_t cmd_mode;     //[1bit edge, 1bit reserved,2bits io]
    uint8_t addr_bytes;   //0 or 3bytes or 4bytes
    uint8_t addr_mode;   //[1bit edge, 1bit reserved,2bits io]
    uint8_t data_mode;   //[1bit edge, 1bit reserved,2bits io]
    uint8_t dummy_count;
    uint8_t swap;
    uint8_t mode_bytes;
    uint8_t mode[2];
} xspi_cmd_cfg_t;

/**
 * @brief Composite structure for XSPI status sequence configuration registers.
 *
 * Maps all `stat_seq_cfg_*` registers used for status polling in DIRECT mode.
 */

/** @brief stat_seq_cfg_0 register */
typedef union {
    struct {
        uint32_t cmd_ios       : 2;
        uint32_t cmd_edge      : 1;
        uint32_t cmd_ext_en    : 1;
        uint32_t addr_cnt      : 2;
        uint32_t addr_ios      : 2;
        uint32_t addr_edge     : 1;
        uint32_t data_ios      : 2;
        uint32_t data_edge     : 1;
        uint32_t reserved      : 18;
    };
    uint32_t value;
} stat_seq_cfg_0_u;

/** @brief stat_seq_cfg_1 register */
typedef union {
    struct {
        uint32_t dev_rdy_dummy_cnt   : 6;
        uint32_t dev_rdy_addr_en     : 1;
        uint32_t prog_fail_dummy_cnt : 6;
        uint32_t prog_fail_addr_en   : 1;
        uint32_t reserved            : 18;
    };
    uint32_t value;
} stat_seq_cfg_1_u;

/** @brief stat_seq_cfg_2 register */
typedef union {
    struct {
        uint32_t dev_rdy_cmd_val     : 8;
        uint32_t reserved            : 16;
        uint32_t prog_fail_cmd_val   : 8;
    };
    uint32_t value;
} stat_seq_cfg_2_u;

/** @brief stat_seq_cfg_3 register */
typedef union {
    struct {
        uint32_t dev_rdy_cmd_ext_val   : 8;
        uint32_t reserved              : 16;
        uint32_t prog_fail_cmd_ext_val : 8;
    };
    uint32_t value;
} stat_seq_cfg_3_u;

/** @brief stat_seq_cfg_4 register */
typedef union {
    struct {
        uint32_t reserved        : 2;
        uint32_t mask_cmd_mod    : 1;
        uint32_t reserved1       : 5;
        uint32_t latency_cnt     : 6;
        uint32_t reserved2       : 18;
    };
    uint32_t value;
} stat_seq_cfg_4_u;

/** @brief stat_seq_cfg_5 register */
typedef union {
    struct {
        uint32_t dev_rdy_idx     : 4;
        uint32_t dev_rdy_val     : 1;
        uint32_t dev_rdy_en      : 1;
        uint32_t reserved        : 17;
        uint32_t prog_fail_idx   : 4;
        uint32_t prog_fail_val   : 1;
        uint32_t reserved1       : 1;
        uint32_t prog_fail_en    : 1;
        uint32_t reserved2       : 2;
    };
    uint32_t value;
} stat_seq_cfg_5_u;

/** @brief stat_seq_cfg_7 register */
typedef union {
    struct {
        uint32_t dev_rdy_addr;
    };
    uint32_t value;
} stat_seq_cfg_7_u;

/** @brief stat_seq_cfg_8 register */
typedef union {
    struct {
        uint32_t prog_fail_addr;
    };
    uint32_t value;
} stat_seq_cfg_8_u;

/** @brief stat_seq_cfg_10 register */
typedef union {
    struct {
        uint32_t ecc_fail_mask   : 8;  /**< Mask for ECC status bits */
        uint32_t ecc_fail_val    : 8;  /**< Value for uncorrectable ECC error */
        uint32_t ecc_corr_val    : 8;  /**< Value for correctable ECC error */
        uint32_t reserved        : 7;
        uint32_t ecc_fail_en     : 1;  /**< Enable ECC polling */
    };
    uint32_t value;
} stat_seq_cfg_10_u;

typedef struct {
    stat_seq_cfg_0_u cfg_0;      /**< Offset 0x0450 */
    stat_seq_cfg_1_u cfg_1;      /**< Offset 0x0454 */
    stat_seq_cfg_2_u cfg_2;      /**< Offset 0x0458 */
    stat_seq_cfg_3_u cfg_3;      /**< Offset 0x045C */
    stat_seq_cfg_4_u cfg_4;      /**< Offset 0x0460 */
    stat_seq_cfg_5_u cfg_5;      /**< Offset 0x0464 */
    uint32_t    reserved_6;      /**< Offset 0x0468 */
    stat_seq_cfg_7_u cfg_7;      /**< Offset 0x046C */
    stat_seq_cfg_8_u cfg_8;      /**< Offset 0x0470 */
    uint32_t    reserved_9;      /**< Offset 0x0474 */
    stat_seq_cfg_10_u cfg_10;
} xspi_status_seq_params_t;

typedef struct {
    uint8_t dummy_cnt;
    uint8_t data_edge;
    uint8_t data_ios;
    uint8_t addr_edge;
    uint8_t addr_ios;
    uint8_t addr_cnt;
    uint8_t cmd_edge;
    uint8_t cmd_ios;
    uint8_t cmd_val;
    uint8_t cmd_ext_val;
    uint8_t cmd_ext_en;
    uint8_t latency_cnt;
    uint8_t mask_cmd_mod;
} xspi_prog_seq_params_t;

typedef struct {
    uint8_t dummy_cnt;
    uint8_t data_edge;
    uint8_t data_ios;
    uint8_t addr_edge;
    uint8_t addr_ios;
    uint8_t addr_cnt;
    uint8_t cmd_edge;
    uint8_t cmd_ios;
    uint8_t cmd_val;
    uint8_t cmd_ext_val;
    uint8_t cmd_ext_en;
    uint8_t mb_en;
    uint8_t mb_dummy_cnt;
    uint8_t latency_cnt;
    uint8_t hf_bound_en;
    uint8_t mask_cmd_mod;
} xspi_read_seq_params_t;


/**
 * @brief User-friendly XSPI STIG instruction configuration.
 *
 * Fields are grouped and ordered according to XSPI CMD_REG0 to CMD_REG3 layout.
 * The address bytes are grouped in an array [6] for easier handling.
 */
typedef struct {
    /* ---------------- CMD_REG1 ---------------- */
    uint8_t instr_type;
    uint8_t data[2];         /**< Bits [15:8], [23:16] - Inline data/mode bytes */
                             /**< data[0] â†’ DATA0, data[1] â†’ DATA1 */

    /* ---------------- Address Bytes (CMD_REG1â€“2) ---------------- */
    uint8_t addr[6];         /**< ADDR0 to ADDR5: addr[0] in CMD_REG0 [31:24],
                                  addr[1â€“4] in CMD_REG1, addr[5] in CMD_REG2 */

    /* ---------------- CMD_REG3 ---------------- */
    uint8_t cmd_ext_val;     /**< Bits [15:8]  - Extended command byte */
    uint8_t cmd_val;         /**< Bits [23:16] - Main opcode */
    uint8_t mode_bytes;      /**< Bits [25:24] - Number of inline data/mode bytes (0â€“2) */
    uint8_t addr_bytes;      /**< Bits [30:28] - Number of address bytes (0â€“6) */

    /* ---------------- CMD_REG4 ---------------- */
    uint8_t addr_ios;        /**< Bits [2:0]   - Address IO lines */
    uint8_t addr_edge;       /**< Bit  [3]     - SDR/DDR for address */
    uint8_t cmd_ext_en;      /**< Bit  [4]     - Enable CMD_EXT */
    uint8_t cmd_ios;         /**< Bits [9:8]   - Command IO lines */
    uint8_t cmd_edge;        /**< Bit  [11]    - SDR/DDR for command */
    uint8_t bank_num;        /**< Bits [13:11] - Chip select */
    uint8_t opcode_ext_en;   /**< Bit  [15]    - Dual-byte opcode (legacy extension) */
    uint8_t addr_io_mode;    /**< Bits [17:16] - Redundant alias for addr_ios */
    uint8_t addr_edge_mode;  /**< Bit  [18]    - Redundant alias for addr_edge */
    uint8_t addr_shift;      /**< Bit  [19]    - Address byte shift for Octal DDR */
    uint8_t xip_en;          /**< Bit  [20]    - XIP mode enable (skip opcode) */
    uint8_t crc_en;          /**< Bit  [21]    - CRC enable */
    uint8_t crc_variant_en;  /**< Bit  [22]    - Use alternate CRC coverage */
    uint8_t dummy_cycles;    /**< Bits [29:24] - Dummy cycles after address */
    uint8_t instr_link;      /**< Bit  [28]    - Glue this instruction with the next */
    uint8_t tcms_en;         /**< Bit  [29]    - Enable tCMS refresh pause */
} xspi_stig_cmd_prog_config_t;

typedef struct {
    uint32_t instr_type           : 7;   // [6:0]
    uint32_t status_source        : 1;   // [24]
    uint32_t data_no_of_bytes;          // [79:48]
    uint32_t hf_read_bound_en     : 1;   // [83]
    uint32_t no_of_dummy          : 6;   // [89:84]
    uint32_t data_per_addr        : 1;   // [92]
    uint32_t dir                  : 1;   // [100]
    uint32_t data_no_of_ios       : 2;   // [105:104]
    uint32_t data_edge_mode       : 1;   // [107]
    uint32_t bank_num             : 3;   // [110:108]
    uint32_t data_swap            : 1;   // [112]
    uint32_t crc_ual_chunk_chk    : 1;   // [115]
    uint32_t crc_ual_chunk_en     : 1;   // [116]
    uint32_t crc_en               : 1;   // [117]
    uint32_t crc_oe               : 1;   // [118]
    uint32_t crc_inv              : 1;   // [119]
    uint32_t crc_chunk_size       : 3;   // [122:120]
} xspi_stig_glue_cfg_t;

enum xspi_sdma_dir {
        XSPI_SDMA_DIR_READ,
        XSPI_SDMA_DIR_WRITE,
};

#ifdef __cplusplus
}
#endif

#endif /* _XSPI_REG_H_ */
