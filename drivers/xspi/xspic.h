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
 * @file    xspic.h
 *
 * @brief    This file contains internal definitions, variable and function declarations
 *              of the xSPI controller, used by xSPI flash driver
 *
 * @details
 */

#ifndef _XSPIC_H
#define _XSPIC_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include "clk.h"
#include "Driver_Flash.h"
#include "xspi_registers.h"

/*******************************************************************************
*                             Macro Definitions
*******************************************************************************/

#ifndef BIT
#define BIT(nr)                 (1UL << (nr))
#endif
#ifndef BIT64
#define BIT64(nr)               (1ULL << (nr))
#endif

#ifndef BITS_PER_LONG
#if defined(__x86_64__) || defined(_M_X64) || defined(__aarch64__)
#define BITS_PER_LONG 64
#else
#define BITS_PER_LONG 32
#endif
#endif
#define FIELD_GET(mask, reg) (((reg) & (mask)) >> __builtin_ctz(mask))
#define GENMASK(h, l) \
    (((~0UL) - (1UL << (l)) + 1) & (~0UL >> (BITS_PER_LONG - 1 - (h))))

#define CDNS_XSPI_MAGIC_NUM             GENMASK(31, 16)
#define CDNS_XSPI_CTRL_REV              GENMASK(7, 0)

#define CDNS_XSPI_MAGIC_NUM_VALUE       0x6523
#define CDNS_XSPI_MAX_BANKS             8

#define CDNS_XSPI_NUM_BANKS             GENMASK(25, 24)
#define CDNS_XSPI_DMA_DATA_WIDTH        BIT(21)
#define CDNS_XSPI_NUM_THREADS           GENMASK(3, 0)

#define NOP_DELAY(iterations) \
    do { \
        for (volatile uint32_t i = 0; i < (iterations); i++) { \
            __NOP(); \
        } \
    } while (0)


#define XSPIC_TIMEOUT_MS                (10 * 100)

#define TIMER_TICK_TO_MS(tick,clock_freq)       ((tick * 1000) / clock_freq)
#define TIMER_MS_TO_TICK(ms,clock_freq)         ((ms) * ((clock_freq) / 1000))

/* JEDEC manufacturer IDs used for flash-specific defaults. */
#define JEDEC_ID_MACRONIX           0xC2
#define JEDEC_ID_WINBOND            0xEF
#define JEDEC_ID_GIGADEVICE         0xC8

/*******************************************************************************
*                                Enumerated Types
*******************************************************************************/

/**
 * \brief XSPI flash device profile types.
 *
 * This enumeration identifies the flash device configuration profiles
 * supported by the XSPI controller. Each profile defines timing,
 * protocol, and sequence requirements for the connected flash device.
 */
typedef enum profiles {
    PROFILE_1 = 0,      /**< Standard SPI / XSPI device profile */
    PROFILE_2_HF,       /**< High-frequency optimized profile */
    PROFILE_2_HR,       /**< High-reliability / high-resistance profile */
    PROFILE_NAND = 3,   /**< NAND-type XSPI memory profile */
} xspi_device_type;

/**
 * \brief XSPI driver status and error codes.
 *
 * This enumeration defines the return status values used by the XSPI
 * driver APIs. These codes indicate successful operation or specific
 * failure conditions such as invalid parameters, timeouts, or hardware
 * errors.
 */
typedef enum {
    XSPI_DRIVER_OK = 0,                     /**< Operation completed successfully */
    XSPI_DRIVER_ERROR_FAIL = -1,            /**< General failure during operation */
    XSPI_DRIVER_ERROR_NOT_INITIALIZED = -2, /**< Driver or hardware not initialized */
    XSPI_DRIVER_ERROR_BUSY = -3,            /**< Controller is busy and cannot accept new commands */
    XSPI_DRIVER_ERROR_TIMEOUT = -4,         /**< Timeout waiting for hardware completion */
    XSPI_DRIVER_ERROR_SECTOR_RO = -5,       /**< Attempted write on a read-only sector */
    XSPI_DRIVER_ERROR_INVALID_PARAM = -6,   /**< Invalid input parameter */
    XSPI_DRIVER_ERROR_UNSUPPORTED = -7,     /**< Operation not supported by hardware */
    XSPI_DRIVER_ERROR_UNKNOWN = -8,         /**< Unknown or unexpected failure */
    XSPI_DRIVER_ERROR_NO_FLASH = -9,        /**< No flash device detected or accessible */
} xspi_status_en;

/**
 * \brief Flash memory addressing length.
 *
 * This enumeration specifies the number of address bytes used when
 * sending flash commands such as read, write, or erase operations.
 */
typedef enum {
    BYTE_3 = 0,   /**< 3-byte (24-bit) addressing */
    BYTE_4        /**< 4-byte (32-bit) addressing */
} byte_addressing;

/*******************************************************************************
*                              Type definitions
*******************************************************************************/

/**
 * \brief XSPI PHY timing and calibration parameters.
 *
 * This structure contains register values used to configure the XSPI
 * physical layer. These parameters define timing alignment, delay-line
 * behavior, and DLL control needed for reliable high-speed operation.
 */
typedef struct
{
    uint32_t dq_timing_reg_val;        /**< DQ timing configuration value */
    uint32_t dqs_timing_reg_val;       /**< DQS timing configuration value */
    uint32_t gate_lpbk_ctrl_reg_val;   /**< Gate and loopback control value */
    uint32_t dll_master_ctrl_reg_val;  /**< DLL master control settings */
    uint32_t dll_slave_ctrl_reg_val;   /**< DLL slave control settings */
    uint32_t phy_ctrl_reg_val;         /**< General PHY control configuration */
    uint32_t dll_phy_ctrl_reg_val;     /**< Combined DLL/PHY control value */
} st_phy_parameters;

/**
 * \brief XSPI device capability and adjustment attributes.
 *
 * Contains device-specific configuration parameters such as supported
 * bus widths, dummy cycles, QE/OE bit locations, PHY calibration sets,
 * command opcodes, and frequency limits for PLL-on and PLL-off modes.
 */
typedef struct
{
    uint32_t Magic_Number;                         /**< Structure identification value */
    uint32_t Pll_Off_Max_QSPI_Frequency_in_MHz;    /**< Max frequency when PLL is off */
    uint32_t Pll_On_Max_QSPI_Frequency_in_MHz;     /**< Max frequency when PLL is on */
    uint32_t Support_4_bit;                        /**< Support for Quad (4-bit) mode */
    uint32_t QuadRead_Num_Dummy_Cycles;            /**< Dummy cycles for quad-read */

    uint32_t RD_SR1_CMD;                           /**< Read Status Register-1 command */
    uint32_t RD_SR2_CMD;                           /**< Read Status Register-2 command */
    uint32_t WR_SR_CMD;                            /**< Write Status Register command */

    uint32_t SR_QE_BIT;                            /**< QE bit position in status register */
    uint32_t Enable_QE_CMD;                        /**< Command to enable quad mode */
    uint32_t Disable_QE_CMD;                       /**< Command to disable quad mode */

    uint32_t Pll_Off_PHY_Parameters_valid;         /**< PLL-off PHY parameters valid flag */
    st_phy_parameters PLL_Off_Phy_parameters;       /**< PHY parameters for PLL-off mode */

    uint32_t Pll_On_PHY_Parameters_valid;          /**< PLL-on PHY parameters valid flag */
    st_phy_parameters PLL_On_Phy_parameters;        /**< PHY parameters for PLL-on mode */

    uint32_t Delay_after_switch_to_DIRECT_MODE;    /**< Delay required after entering direct mode */
    uint32_t FlashImageOffset;                     /**< Flash image start offset */
    uint32_t FlashNumOfSectors;                    /**< Total number of flash sectors */

    uint32_t Support_8_bit;                        /**< Support for Octal (8-bit) mode */
    uint32_t OctaRead_Num_Dummy_Cycles;            /**< Dummy cycles for octal-read */

    uint32_t SR_OE_BIT;                            /**< OE bit position in status register */
    uint32_t Enable_OE_CMD;                        /**< Command to enable octal mode */
    uint32_t Disable_OE_CMD;                       /**< Command to disable octal mode */

    uint32_t DataRate;                             /**< Supported data rate (SDR/DDR) */
} st_adjustment_attr;

/**
 * \brief Entry of the "FAST" flash adjustment attributes database, keyed by JEDEC ID.
 */
typedef struct
{
    uint32_t jedec_id;          /**< Manufacturer ID (low byte) and device ID */
    uint32_t max_freq;          /**< Max xSPI clock in MHz for 4X I/O read */
    uint32_t support_4_bit;     /**< Quad (4-bit) I/O support */
    uint32_t num_dummy_cycles;  /**< Dummy cycles for 4X I/O read */
    uint32_t rd_sr1_cmd;        /**< Read Status Register-1 command */
    uint32_t rd_sr2_cmd;        /**< Read Status Register-2 command */
    uint32_t wr_sr_cmd;         /**< Write Status Register command */
    uint32_t sr_qe_bit;         /**< QE bit position in status register */
} st_fast_adjustment_attr;

/**
 * \brief XSPI driver runtime context.
 *
 * Maintains all runtime information required by the XSPI driver, including
 * register bases, callback data, timing parameters, IO configuration, opcode
 * settings, and driver state used during XSPI operations.
 */
typedef struct xspi_ctx {
    uint32_t base_address;                /**< XSPI controller base address */
    uint32_t phy_address;                 /**< PHY register base address */
    uint32_t global_base;                 /**< Global configuration base address */
    uint32_t mem_base;                    /**< Direct-mapped memory base address */
    uint32_t irqn;                        /**< XSPI interrupt number */

    void (*event_cb_func)(void *);        /**< User callback function */
    void *user_data;                      /**< Callback user context */

    uint32_t *clk_ids;                    /**< Clock IDs required by XSPI */
    uint32_t clk_cnt;                     /**< Number of clock IDs */

    uint32_t irq_mask;                    /**< Enabled interrupt mask */
    uint32_t timeout_100ms_in_ticks;      /**< Timeout in 100-ms tick units */

    uint32_t rdsr_cmd;                    /**< Read-status-register command */
    uint32_t wrsr_cmd;                    /**< Write-status-register command */
    uint32_t wren_cmd;                    /**< Write-enable command */

    uint8_t device_type;                  /**< Flash device type/profile */
    uint8_t stig_mode;                    /**< 0 = direct mode, 1 = STIG mode */

    enum io_lines current_io;             /**< Active IO width (1/2/4/8-bit) */
    enum data_rate current_edge;          /**< Transfer rate (SDR/DDR) */

    uint8_t dummy_count;                  /**< Dummy cycles for read commands */
    uint8_t addr_byte;                    /**< Number of address bytes (3/4) */

    uint8_t qpi;                          /**< QPI mode enable flag */
    uint8_t bank_num;                     /**< Active bank number */
    uint8_t xspi_debug;                   /**< Debug mode flag */
} xspi_ctx_t;

/*******************************************************************************
*                             Function Prototypes
*******************************************************************************/

/**
 * @brief initialize xSPI controller
 *
 * This function will initialize the xSPI controller
 *
 * @params ptr to num_of_sectors variable
 *             use_flash_attr=false: initialise xspi controller using default of xspic driver
 * @return    success/failure code and number of sectors in flash
 */
xspi_status_en xspic_init(uint32_t instance_id, uint8_t bank_sel, xspi_device_type type);

/**
 * @brief Set read dummy cycle count in xSPI controller context.
 * @param instance_id xSPI instance identifier.
 * @param dummy_count Number of dummy cycles.
 * @return XSPI_DRIVER_OK on success, error code otherwise.
 */
xspi_status_en xspic_set_dummy_count(uint32_t instance_id, uint8_t dummy_count);

/**
 * @brief xspic_engine_busy
 *         check gcmd_eng_busy bit in xspi ctrl_status register
 *         When operating in DIRECT work mode, this bit
 *         will be set high when the DIRECT CMD Generator
 *         is busy. Note that no new request on the AXI
 *         slave interface will be accepted while this is high..
 *         When operating in STIG work mode, this bit will
 *         be set while the STIG engine is busy
 * @return XSPI_DRIVER_OK if engine is idle within 100ms
 *            XSPI_DRIVER_ERROR_FAIL if engine is still busy within 100ms
 */
xspi_status_en xspic_engine_busy(uint32_t instance_id);

/**
 * @brief xspic_wait_for_engine_idle
 *         wait XSPIC_TIMEOUT_MS (100ms) for xspi controller engine to get idle
 *         using xspic_engine_busy() function (gcmd_eng_busy bit in xspi ctrl_status register)
 * @return XSPI_DRIVER_OK if engine is idle within 100ms
 *            XSPI_DRIVER_ERROR_FAIL if engine is still busy within 100ms
 */
xspi_status_en xspic_wait_for_engine_idle(uint32_t instance_id);

/**
 * @brief xspic_set_ctrl_work_mode
 *
 * @params xSPI controller work mode DIRECT/STIG
 */
xspi_status_en xspic_set_ctrl_work_mode(uint32_t instance_id, bool set, enum xspi_work_mode ctrl_work_mode);

/**
 * @brief xspic_direct_read
 *          configure xSPI controller for DIRECT mode READ operation
 * @params instance_id
 * @params transfer_addr  address in flash to write the data
 * @params transfer_size  number of bytes to write
 * @params buff           pointer to a buffer containing the data to be programmed to Flash.
 */
void xspic_direct_read(uint32_t instance_id, uint32_t transfer_addr, uint32_t transfer_size, char* buff);

/**
* @brief xspic_direct_write
*          configure xSPI controller for DIRECT mode WRITE operation
* @params instance_id
* @params transfer_addr  address in flash to write the data
* @params transfer_size  number of bytes to write
* @params buff           pointer to a buffer containing the data to be programmed to Flash.
 */
void xspic_direct_write(uint32_t instance_id, uint32_t transfer_addr, uint32_t transfer_size, const char* buff);

/**
 * @brief xspic_direct_prog_PP_cfg
 *        Configure the program (PP) command for direct mode.
 * @param instance_id  Identifier for the xSPI instance.
 * @param cfg         Pointer to the command configuration structure.
 */
void xspic_direct_prog_PP_cfg(uint32_t instance_id, xspi_cmd_cfg_t *cfg);

/**
 * @brief xspic_direct_stat_cfg
 *        Configure the status command for direct mode.
 * @param instance_id  Identifier for the xSPI instance.
 */
void xspic_direct_set_stat_cfg(uint32_t instance_id, xspi_cmd_cfg_t *cfg, xspi_status_seq_params_t *seq_cfg);

void xspic_direct_get_default_stat_cfg(uint32_t instance_id, xspi_status_seq_params_t *seq_cfg);


/**
 * @brief xspic_direct_read_cfg
 *        Configure the read command for direct mode.
 * @param instance_id  Identifier for the xSPI instance.
 * @param cfg         Pointer to the command configuration structure.
 */
void xspic_direct_read_cfg(uint32_t instance_id, xspi_cmd_cfg_t *cfg);

/**
 * @brief xspic_direct_wel_cfg
 *            define WRITE ENABLE command for flash programming
 * @params none
 */
void xspic_direct_wel_cfg(uint32_t instance_id);

/**
 * @brief xspic_direct_wel_disable
 *            remove WRITE ENABLE command for flash programming
 * @params none
 */
void xspic_direct_wel_disable(uint32_t instance_id);

/**
 * @brief xspic_direct_enter_xip
 *          configure flash to work in "continuous READ mode" (enhanced READ)
 * @params none
 * @return XSPI_DRIVER_OK if succeeded to switch to XIP mode
 *            XSPI_DRIVER_ERROR_FAIL if failed to switch to XIP mode
 */
xspi_status_en xspic_direct_enter_xip(uint32_t instance_id);

/**
 * @brief xspic_direct_exit_xip
 *          configure flash to exit "continuous READ mode" (enhanced READ)
 * @params none
 * @return XSPI_DRIVER_OK if succeeded to exit XIP mode
 *            XSPI_DRIVER_ERROR_FAIL if failed to exit XIP mode
 */
xspi_status_en xspic_direct_exit_xip(uint32_t instance_id);

/**
 * @brief xspic_stig_cmd_read
 *        Read data from flash in STIG mode.
 * @param instance_id  Identifier for the xSPI instance.
 * @param cmd         Pointer to the command configuration structure.
 * @param xfer_addr   Address in flash to read the data.
 * @param size        Number of bytes to read.
 * @param data        Pointer to a buffer to store the read data.
 * @return           Success/error code.
 */
xspi_status_en xspic_stig_cmd_read(uint32_t instance_id, xspi_cmd_cfg_t* cmd, uint32_t xfer_addr, uint32_t size, uint32_t *data);

/**
 * @brief xspic_stig_cmd_write
 *        Write data to flash in STIG mode.
 * @param instance_id  Identifier for the xSPI instance.
 * @param cmd         Pointer to the command configuration structure.
 * @param addr        Address in flash to write the data.
 * @param size        Number of bytes to write.
 * @param data        Pointer to a buffer containing the data to be programmed to Flash.
 * @return           Success/error code.
 */
xspi_status_en xspic_stig_cmd_write(uint32_t instance_id, xspi_cmd_cfg_t* cmd, uint32_t addr, uint32_t size, const void* data);
/**
 * @brief xspic_stig_cmd_erase
 *
 * @params offset: any offtes inside the erased block
 */
xspi_status_en xspic_stig_cmd_erase(uint32_t instance_id, xspi_cmd_cfg_t *cmd, uint32_t offset);

/**
 * @brief    xspic_stig_cmd_write_data
 *             program data to flash in STIG mode
 * @param    addr  offset in flash to write the data
 *          data  Pointer to a buffer containing the data to be programmed to Flash.
 *            cnt   Number of bytes to write
 * @return    Success/error code
 */
xspi_status_en xspic_stig_cmd_write_data(uint32_t instance_id, xspi_cmd_cfg_t *cmd, uint32_t addr, const void *data, uint32_t size);

/**
 * @brief    xspic_stig_cmd_read_data
 *             read data from flash in STIG mode
 * @param    addr  offset in flash to read the data
 *          size  Number of bytes to read
 *            buff_rd  Pointer to a buffer to store the read data
 * @return    Success/error code
 */
xspi_status_en xspic_stig_cmd_read_data(uint32_t instance_id, xspi_cmd_cfg_t *cmd, uint32_t addr, uint32_t size, uint32_t * buff_rd);

/**
 * @brief xspic_stig_cmd_set_ios
 *        This function sets the IO lines and data rate for the xSPI flash.
 * @params instance_id
  */
xspi_status_en xspic_stig_cmd_set_ios(uint32_t instance_id, enum io_lines io_bits, enum data_rate edge);

/*
 * @brief xspic_stig_cmd_wel
 *        This function sends the WRITE ENABLE command to the flash device in STIG mode.
 * @params instance_id  Identifier for the xSPI instance.
 * @params timeout_ms   Timeout in milliseconds for the command to complete.
 * @return              Success/error code.
  */
xspi_status_en xspic_stig_cmd_wel(uint32_t instance_id, uint32_t timeout_ms);

/**
 * @brief xspi_direct_read
 *          configure xSPI controller for DIRECT mode READ/WRITE operation
 * @params instance_id
  */
xspi_status_en xspic_init_direct(uint32_t instance_id);

/**
 * @brief    xspic_config_quad_enable
 *            Configures quad based on flash attributes
 * @param    instance_id instance
 * @param    attr  pointer to flash attributes
 * @return    Success/error code
 */
xspi_status_en xspic_config_quad_enable(uint32_t instance_id, st_adjustment_attr *attr);
/*!
 * @brief xspic_wait_for_idle
 *
 * @params instance_id
 */
xspi_status_en xspic_wait_for_idle(uint32_t instance_id);

/*!
 * @brief xSPI phy initialization
 *
 * This function will initialize the xSPI xSPI PHY
 *
 * @params ptr to num_of_sectors variable
 *             use_flash_attr=false: initialise xspi controller using default of xspic driver
 * @return    success/failure code and number of sectors in flash
 */
xspi_status_en xspic_phy_init(uint32_t instance_id);

/**
 * @brief xspic_phy_init_overwrite
 *         overwrite xSPI PHY initialization
 * @param instance_id
 * @param params Optional PHY parameters to program before DLL reset release.
 * @return
 */
xspi_status_en xspic_phy_init_overwrite(uint32_t instance_id, const st_phy_parameters *params);

/**
 * @brief xspic_wait_for_wel Wait for the Write Enable Latch (WEL) bit to be set in the status register.
 *
 * This function sends a WEL command and waits for the WEL bit to be set within a specified timeout.
 *
 * @param instance_id  Identifier for the xSPI instance.
 * @param wel_opcode   The opcode for the Write Enable command.
 * @param timeout_ms   Timeout in milliseconds to wait for WEL bit to be set.
 * @return             Success/error code.
 */
xspi_status_en xspic_wait_for_wel(uint32_t instance_id, uint8_t wel_opcode, uint32_t timeout_ms);

/**
 * @brief xspi_get_io_mode
 *        Get the current IO mode of the xSPI controller.
 * @param instance_id  Identifier for the xSPI instance.
 */
enum io_lines xspi_get_io_mode(uint32_t instance_id);

/**
 * @brief xspi_get_data_rate
 *        Get the current data rate of the xSPI controller.
 * @param instance_id  Identifier for the xSPI instance.
 */
enum data_rate xspi_get_data_rate(uint32_t instance_id);

/**
 * @brief xspi_set_chip_select
 *      Set the bank select option of the xSPI controller
 * @param instance_id Identifier for the xSPI instance.
 * @param bank_sel chip_select
 */
void xspi_set_chip_select(uint32_t instance_id, uint8_t bank_sel);

/**
 * @brief Configure the PHY settings of the xSPI controller.
 *
 * This API initializes the xSPI PHY and applies any required overwrite
 * configuration for the specified controller instance.
 *
 * @param instance_id  Identifier of the xSPI controller instance.
 * @param params       Optional PHY parameter set to apply.
 *
 * @return xspi_status_en
 *         - XSPI_DRIVER_OK on success
 *         - Error code on failure (propagated from xspic_phy_init() or
 *           xspic_phy_init_overwrite()).
 */
xspi_status_en xspic_configure_phy_settings(uint32_t instance_id, const st_phy_parameters *params);

#ifdef __cplusplus
}
#endif

#endif // _XSPIC_H
