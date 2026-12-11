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
 * @file    emmc.h
 *
 * @brief   This file contains definitions, variable and function
 * declarations of the emmc driver
 *
 * @details
 */

#ifndef _EMMC_H_
#define _EMMC_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "sdmmc.h"
#include "stdint.h"

#ifndef UNUSED
#define UNUSED(x) (void)(x)
#endif

#define VELOCE_TRIG(id)
#define TRIG_DMA 0x00250000

#define EMMC_PHY_BASE 0x300
#define EMMC_VENDOR1_BASE 0x500
/* PHY register */
#define EMMC_PHY_CNFG 0x0
#define EMMC_PHY_CMDPAD_CNFG 0x4
#define EMMC_PHY_DATPAD_CNFG 0x6
#define EMMC_PHY_CLKPAD_CNFG 0x8
#define EMMC_PHY_STBPAD_CNFG 0xA
#define EMMC_PHY_RSTNPAD_CNFG 0xC
#define EMMC_PHY_PADTEST_OUT 0x10
#define EMMC_PHY_PRBS_CNFG 0x18

#define EMMC_PHY_COMMDL_CNFG 0x1C
#define EMMC_PHY_SDCLKDL_CNFG 0x1D
#define EMMC_PHY_SDCLKDL_DC 0x1E

#define EMMC_PHY_SMPLDL_CNFG 0x20
#define EMMC_PHY_ATDL_CNFG 0x21

#define EMMC_PHY_DLL_CTRL 0x24
#define EMMC_PHY_DLL_CNFG1 0x25
#define EMMC_PHY_DLL_CNFG2 0x26

#define EMMC_PHY_DLLDL_CNFG 0x28
#define EMMC_PHY_DLL_OFFSET 0x29
#define EMMC_PHY_DLLMST_TSTDC 0x2A

#define EMMC_PHY_DLLLBT_CNFG 0x2C
#define EMMC_PHY_DLL_STATUS 0x2E

#define EMMC_PHY_DLLDBG_MLKDC 0x30
#define EMMC_PHY_DLLDBG_SLKDC 0x32

#define EMMC_PHY_REG(offset) (EMMC_PHY_BASE + offset)

#define EMMC_MODE_HS400_ENHANCED 0x5
#define EMMC_MODE_HS400 0x4
#define EMMC_MODE_HS200 0x3
#define EMMC_MODE_HSDDR 0x2
#define EMMC_MODE_HSSDR 0x1
#define EMMC_MODE_LEGACY 0x0

#define EMMC_HOSTMODE_HS400 0x7
#define EMMC_HOSTMODE_HS200 0x3
#define EMMC_HOSTMODE_HSDDR 0x4
#define EMMC_HOSTMODE_HSSDR 0x1
#define EMMC_HOSTMODE_LEGACY 0x0

#define EMMC_DEVICEMODE_HS400 0x3
#define EMMC_DEVICEMODE_HS200 0x2
#define EMMC_DEVICEMODE_HS 0x1
#define EMMC_DEVICEMODE_LEGACY 0x0

#define EMMC_DEVICEBW_DDR8B 0x6
#define EMMC_DEVICEBW_DDR4B 0x5
#define EMMC_DEVICEBW_SDR8B 0x2
#define EMMC_DEVICEBW_SDR4B 0x1
#define EMMC_DEVICEBW_SDR1B 0x0

enum {
    WRITE_READ = 0, /* write then read mode */
    WRITE_ONCE = 1  /* write one time, and multiple-read */
};


/* Vendor1 register */
#define EMMC_CTRL_R 0x2C
#define EMMC_BOOT_CTRL_R 0x2E
#define EMMC_AT_CTRL_R 0x40
#define EMMC_AT_STAT_R 0x44

#define EMMC_VENDOR1_REG(offset) (EMMC_VENDOR1_BASE + offset)

typedef struct sd_emmc_config {
    uint8_t current_speed_mode; /* 0-legacy, 1-HS-SDR, 2-HS-DDR, 3-HS200,
                                   4-HS400 */
    uint8_t target_speed_mode;
    uint8_t dma_mode; /* 0-PIO,  1-SDMA,  2-ADMA2, 3-ADMA3, 4-ADMA3_MULTI, */
                      /* 0x11-SDMA_VER4 */
    uint8_t bus_vol;  /* 0-3.3V, 1-1.8V. */

    uint8_t intr_flag;
    uint8_t intr_err;
    uint8_t hs_timing; /* 0-legacy 1-highspeed,2-HS200, 3-HS400, */
    uint8_t bus_width; /* EMMC_DEVICEBW_SDR8B */

    uint32_t device_sector_count;
    uint32_t manufactureid;
    uint32_t serialnum;
    uint32_t wp_info; /* byte[3]=CSD[13],byte[2]=CSD[12],byte[1]=EXT_CSD[173],byte[0]=EXT_CSD[171]
                       */

    uint8_t tx_delay_sweep_flag;
    uint8_t adma_rd_flag;
    uint8_t adma_wr_flag;
    uint8_t randomtest_mode; /* 1-WRITE_ONCE, 0-WRITE_READ */

    uint8_t errinfo;
    uint8_t skip_init_flag;
    uint8_t mi_mode;     /* 1:write one time, multi-read. 0:write-read */
    uint8_t mi_skip_cmp; /* 1-check MI, 0-skip check MI */

    unsigned int mi_loc;
    unsigned int mi_rd_buff;
    unsigned int mi_wr_buff;
    unsigned int mi_test_size;
    unsigned int mi_test_loop;

    uint8_t cmdtype; /* 0-setupCMD(cmd13, cmd23...), 1-transfer data CMD(cmd17,
                      */
                     /* cmd18, cmd24, cmd25) */
    uint8_t nextcmdtype; /* 0-setupCMD(cmd13, cmd23...), 1-transfer data */
                         /* CMD(cmd17, cmd18, cmd24, cmd25) */
    uint8_t reserve2;
    uint8_t reserve3;

} sd_emmc_config;

extern sd_emmc_config g_emmc_config;

#define MMC_CMD0_PRE_IDLE_ARGUMENT 0xF0F0F0F0
#define MMC_CMD0_IDLE_ARGUMENT 0x00000000

/* EXT_CSD */
#define ERASE_GROUP_DEF 175
#define BOOT_BUS_WIDTH_MMC_EXT_CSD_OFFSET 177
#define PARTITION_CONFIG_MMC_EXT_CSD_OFFSET 179
#define BUS_WIDTH_MMC_EXT_CSD_OFFSET 183
#define HS_TIMING_MMC_EXT_CSD_OFFSET 185
#define EXT_CSD_ACCESS_CMD_SET 0
#define EXT_CSD_ACCESS_SET_BITS 1
#define EXT_CSD_ACCESS_CLEAR_BITS 2
#define EXT_CSD_ACCESS_WRITE_BYTE 3
#define PARTITION_ACCESS_BITS 0x7

/* MMC CMD 6 Related */
typedef struct {
    unsigned int CmdSet : 3;
    unsigned int Reserved0 : 5;
    unsigned int Value : 8;
    unsigned int Index : 8;
    unsigned int Access : 2;
    unsigned int Reserved1 : 6;
} mmc_cmd6_layout;

typedef union {
    uint_t mmc_cmd_6_bits;
    mmc_cmd6_layout MMC_CMD6_Layout;
} mmc_cmd6_overlay;

typedef struct {
    unsigned int device_timing : 4; /* EMMC_DEVICEMODE_LEGACY,EMMC_DEVICEMODE_HS,EMMC_DEVICEMODE_HS200,EMMC_DEVICEMODE_HS400
                                     */
    unsigned int device_buswidth : 4; /* EMMC_DEVICEBW_SDR8B,EMMC_DEVICEBW_DDR8B */
    unsigned int uhs_mode : 3; /* EMMC_HOSTMODE_LEGACY,EMMC_HOSTMODE_HSSDR,EMMC_HOSTMODE_HSDDR,EMMC_HOSTMODE_HS200,EMMC_HOSTMODE_HS400
                                */
} emmc_mode_t, *p_emmc_mode_t;

/* CID: card identification(128 bits = 16 bytes) */
typedef struct /* check whether there is any word alligment issue. */
{
    unsigned int rsvd0 : 1;           /* SD: 12 bit code, MMC: 8 bit code. */
    unsigned int crc7 : 7;            /* SD: 12 bit code, MMC: 8 bit code. */
    unsigned int manufactureDate : 8; /* SD: 12 bit code, MMC: 8 bit code. */
    unsigned int serialNumber : 32;
    unsigned int revision : 8;
    unsigned char pname[6]; /* SD: 5 byte string, MMC: 6 byte string */
    unsigned int OEM : 8;
    unsigned int rsvd1 : 8;
    unsigned int manufactureID : 8;
} emmc_cid;


/*******************************************************************************
*                              Error Definitions
*******************************************************************************/

/** \brief eMMC driver error codes enumeration */
typedef enum {
    /* General Errors                           0x00 - 0x1F */
    NO_ERROR                      = 0x0,   /**< Operation successful */
    PARAMETER_ERROR               = 0x1,   /**< Invalid parameter */
    NOT_FOUND_ERROR               = 0x2,   /**< Resource not found */
    TIMEOUT_ERROR                 = 0x3,   /**< Operation timeout */
    INVALID_COMMAND_ERROR         = 0x4,   /**< Invalid command */
    INVALID_PARAMETER_ERROR       = 0x5,   /**< Invalid parameter value */
    INVALID_RESPONSE_ERROR        = 0x6,   /**< Invalid response */
    INVALID_VOLTAGE_ERROR         = 0x7,   /**< Invalid voltage */
    INVALID_CLOCK_ERROR           = 0x8,   /**< Invalid clock setting */
    INVALID_SIZE_ERROR            = 0x9,   /**< Invalid size */
    GENERAL_ERROR                 = 0x2,   /**< General error (alias) */
    WRITE_ERROR                   = 0x3,   /**< Write operation error */
    READ_ERROR                    = 0x4,   /**< Read operation error */
    NOT_SUPPORTED_ERROR           = 0x5,   /**< Operation not supported */
    INVALID_PLATFORM_CONFIG_ERROR = 0x6,   /**< Invalid platform config */
    PLATFORM_BUSY                 = 0x7,   /**< Platform busy */
    PLATFORM_READY                = 0x8,   /**< Platform ready */

    /* Flash Related Errors                     0x20 - 0x3F */
    ERASE_ERROR                   = 0x20,  /**< Erase operation failed */
    PROGRAM_ERROR                 = 0x21,  /**< Program operation failed */
    INVALID_BOOT_TYPE_ERROR       = 0x22,  /**< Invalid boot type */
    PROTECTION_REG_PROGRAM_ERROR  = 0x23,  /**< Protection register program error */
    NO_OTP_FOUND                  = 0x24,  /**< No OTP found */
    BBT_READ_ERROR                = 0x25,  /**< Bad block table read error */
    MDOC_INIT_FAILED              = 0x26,  /**< MDOC initialization failed */
    ONE_NAND_INIT_FAILED          = 0x27,  /**< OneNAND initialization failed */
    MDOC_FORMAT_FAILED            = 0x28,  /**< MDOC format failed */
    BBT_EXHAUSTED_ERROR           = 0x29,  /**< Bad block table exhausted */
    FLASH_DRIVER_INIT_ERROR       = 0x30,  /**< Flash driver init error */
    FLASH_FUNC_NOT_DEFINED        = 0x31,  /**< Flash function not defined */
    OTP_ERROR                     = 0x32,  /**< OTP error */
    INVALID_ADDRESS_RANGE_ERROR   = 0x33,  /**< Invalid address range */
    FLASH_LOCK_ERROR              = 0x34,  /**< Flash lock error */
    READ_DISTURB_ERROR            = 0x35,  /**< Read disturb error */
    CARD_STATUS_ERROR             = 0x36,  /**< Card status error */
    DATA_LEVEL_ERROR              = 0x37,  /**< Data level error */
    SIGNAL_ERROR_1P8              = 0x38,  /**< 1.8V signal error */
    INVALID_BUS_WIDTH             = 0x39,  /**< Invalid bus width */
    TUNING_ERROR                  = 0x3A,  /**< Tuning error */

    /* Timeout and SDIO Errors */
    TIME_OUT_ERROR                = 0x96,  /**< Timeout error */
    SDIO_CARD_RESPONSE_R5_ERROR   = 0x99,  /**< SDIO card R5 response error */

    /* SDMMC Specific Errors                    0xD0-0xE4 */
    SDMMC_SWITCH_ERROR            = 0xD0,  /**< SDMMC switch error */
    SDMMC_ERASE_RESET_ERROR       = 0xD1,  /**< SDMMC erase reset error */
    SDMMC_CIDCSD_OVERWRITE_ERROR  = 0xD2,  /**< SDMMC CID/CSD overwrite error */
    SDMMC_OVERRUN_ERROR           = 0xD3,  /**< SDMMC overrun error */
    SDMMC_UNDERUN_ERROR           = 0xD4,  /**< SDMMC underrun error */
    SDMMC_GENERAL_ERROR           = 0xD5,  /**< SDMMC general error */
    SDMMC_CC_ERROR                = 0xD6,  /**< SDMMC CC error */
    SDMMC_ECC_ERROR               = 0xD7,  /**< SDMMC ECC error */
    SDMMC_ILL_CMD_ERROR           = 0xD8,  /**< SDMMC illegal command error */
    SDMMC_COM_CRC_ERROR           = 0xD9,  /**< SDMMC command CRC error */
    SDMMC_LOCK_ULOCK_ERRROR       = 0xDA,  /**< SDMMC lock/unlock error */
    SDMMC_LOCK_ERROR              = 0xDB,  /**< SDMMC lock error */
    SDMMC_WP_ERROR                = 0xDC,  /**< SDMMC write protect error */
    SDMMC_ERASE_PARAM_ERROR       = 0xDD,  /**< SDMMC erase parameter error */
    SDMMC_ERASE_SEQ_ERROR         = 0xDE,  /**< SDMMC erase sequence error */
    SDMMC_BLK_LEN_ERROR           = 0xDF,  /**< SDMMC block length error */
    SDMMC_ADDR_MISALIGN_ERROR     = 0xE0,  /**< SDMMC address misalign error */
    SDMMC_ADDR_RANGE_ERROR        = 0xE1,  /**< SDMMC address range error */
    SDMMC_DEVICE_NOT_READY_ERROR  = 0xE2,  /**< SDMMC device not ready error */
    SDMMC_INITIALIZATION_ERROR    = 0xE3,  /**< SDMMC initialization error */
    SDMMC_DEVICE_VOLTAGE_NOT_SUPPORTED = 0xE4  /**< SDMMC device voltage not supported */
} emmc_error_code_t;

#if 1
/*******************************************************************************
* Function Name: emmc_check_device_ready
****************************************************************************//**
*
* Check whether the eMMC device is ready for the next operation.
*
* \param intr_flag
*        Mode of checking device readiness:
*        - 0 : Polling mode
*        - 1 : ISR (Interrupt Service Routine) mode
*
* \return unsigned int
*
*
*******************************************************************************/
unsigned int emmc_check_device_ready(uint8_t intr_flag);

/*******************************************************************************
* Function Name: emmc_read_blk
****************************************************************************//**
*
* Read data blocks from the eMMC device into a local buffer.
*
* \param flash_offset
*        Starting offset (address) in eMMC from where the read begins.
*
* \param local_buffer
*        Pointer to the local buffer where the read data will be stored.
*
* \param size
*        Number of bytes to read from the eMMC.
*
* \param ACMD12
*        Auto CMD12 flag:
*        - 0 : Disabled (no automatic CMD12)
*        - 1 : Enabled (automatic CMD12 issued after multi-block transfer)
*
* \param intr_flag
*        Mode of operation:
*        - 0 : Polling mode
*        - 1 : ISR (Interrupt Service Routine) mode
*
* \param mi_mode
*        Multi-Interface mode flag (specific to controller usage).
*
* \param adma_rd_flag
*        ADMA read flag:
*        - 0 : Use standard transfer
*        - 1 : Use ADMA for read transfer
*
* \param adma_wr_flag
*        ADMA write flag (not normally used for read but included for configuration).
*
* \return uint_t
*         - 0 : Success (read completed successfully)
*         - Non-zero : Error code indicating failure
*
*******************************************************************************/

uint_t emmc_read_blk(long long flash_offset,
                     unsigned char *local_buffer,
                     long long size,
                     int ACMD12,
                     uint8_t intr_flag,
                     uint8_t mi_mode,
                     uint8_t adma_rd_flag,
                     uint8_t adma_wr_flag);

/*******************************************************************************
* Function Name: emmc_write_blk
****************************************************************************//**
*
* Write data blocks from a local buffer to the eMMC device.
*
* \param FlashOffset
*        Starting offset (address) in eMMC where the write begins.
*
* \param LocalBuffer
*        Pointer to the local buffer containing the data to be written.
*
* \param Size
*        Number of bytes to write into the eMMC.
*
* \param ACMD12
*        Auto CMD12 flag:
*        - 0 : Disabled (no automatic CMD12)
*        - 1 : Enabled (automatic CMD12 issued after multi-block transfer)
*
* \param intr_flag
*        Mode of operation:
*        - 0 : Polling mode
*        - 1 : ISR (Interrupt Service Routine) mode
*
* \param mi_mode
*        Multi-Interface mode flag (specific to controller usage).
*
* \param adma_rd_flag
*        ADMA read flag (not normally used in write operations, kept for configuration).
*
* \param adma_wr_flag
*        ADMA write flag:
*        - 0 : Use standard transfer
*        - 1 : Use ADMA for write transfer
*
* \return unsigned int
*         - 0 : Success (write completed successfully)
*         - Non-zero : Error code indicating failure
*
*******************************************************************************/
unsigned int emmc_write_blk(long long FlashOffset,
                            const unsigned char *LocalBuffer,
                            long long Size,
                            int ACMD12,
                            uint8_t intr_flag,
                            uint8_t mi_mode,
                            uint8_t adma_rd_flag,
                            uint8_t adma_wr_flag);

/*******************************************************************************
* Function Name: emmc_isr_handler
****************************************************************************//**
*
* Interrupt Service Routine (ISR) handler for the eMMC controller.
* This function processes eMMC-related interrupts, such as transfer completion,
* error conditions, and command responses.
*
* The handler clears the corresponding interrupt status flags and performs
* any necessary actions to maintain proper eMMC operation.
*
*******************************************************************************/
int emmc_isr_bg(void *param);

/* emmc func */

/*******************************************************************************
* Function Name: emmc_setup_prop
****************************************************************************//**
*
* Initialize the eMMC register context with the specified base address.
* This function sets up controller-specific properties and prepares
* the driver to access eMMC registers for subsequent operations.
*
* \param base_address
*        Base address of the eMMC controller registers.
*
* \note This function must be called before performing any eMMC operations.
*
* \return void
*         No return value.
*
*******************************************************************************/
void emmc_setup_prop(uint32_t base_address);

/*******************************************************************************
* Function Name: emmc_get_properties
****************************************************************************//**
*
* Retrieve the current eMMC controller properties.
* This function returns a pointer to the structure containing
* configuration details, capabilities, and register context of the
* eMMC controller.
*
* \return p_sdmmc_properties_t
*         Pointer to the eMMC properties structure.
*
* \note The properties are initialized during emmc_setup_prop() and
*       should be accessed only after proper initialization.
*
*******************************************************************************/
p_sdmmc_properties_t emmc_get_properties(void);

/*******************************************************************************
* Function Name: emmc_hc_init
****************************************************************************//**
*
* Initialize the eMMC host controller.
* This function sets up the host controller registers, configures
* bus voltage, and prepares the controller for communication
* with the eMMC device.
*
* \param base_address
*        Base address of the eMMC controller registers.
*
* \param bus_vol
*        Bus voltage to be configured for the host controller
*        (e.g., 1.8V, 3.0V, or 3.3V depending on hardware support).
*
* \return uint_t
*         Status code indicating success or failure of initialization.
*
* \note This function should be called before issuing any eMMC
*       commands or data transfer operations.
*
*******************************************************************************/
uint_t emmc_hc_init(uint32_t base_address, uint_t bus_vol);

/*******************************************************************************
* Function Name: emmc_change_clock
****************************************************************************//**
*
* Change the operating clock of the eMMC host controller.
* This function enables or disables the controller clock and configures
* it to the requested frequency.
*
* \param p_context
*        Pointer to the eMMC controller context structure.
*
* \param enable
*        Clock control flag.
*        - 0: Disable clock
*        - 1: Enable clock
*
* \param rate
*        Desired clock rate.
*
* \param base_address
*        Base address of the eMMC controller registers.
*
* \return uint_t
*         Status code indicating success or failure of the clock change.
*
* \note This function should be called after controller initialization
*       and before issuing data transfer commands.
*
*******************************************************************************/
uint_t emmc_change_clock(p_mm4_sdmmc_context_t p_context,
                         uint_t enable, uint_t rate, uint32_t base_address);

/*******************************************************************************
* Function Name: emmc_wrp_init
****************************************************************************//**
*
* Initialize the global eMMC wrapper context structure.
* This function sets up the host controller parameters such as DMA mode,
* bus width, interrupt mode, and other configuration options required for
* subsequent eMMC operations.
*
* \param dma_mode
*        DMA mode selection.
*        - 0: Non-DMA (PIO mode)
*        - 1: ADMA2/SDMA mode (depending on controller support)
*
* \param bus_width
*        Data bus width for eMMC transfers.
*        - 1: 1-bit
*        - 4: 4-bit
*        - 8: 8-bit
*
* \param tx_delay_sweep_flag
*        Transmit delay sweep control.
*        - 0: Disable tuning sweep
*        - 1: Enable tuning sweep
*
* \param intr_flag
*        Interrupt usage flag.
*        - 0: Polling mode
*        - 1: ISR mode
*
* \param base_address
*        Base address of the eMMC host controller registers.
*
* \param mi_mode
*        Multi-interface (MI) mode flag.
*        Used for platforms with multiple eMMC/SD interfaces.
*
* \param adma_rd_flag
*        ADMA read enable flag.
*        - 0: Disable ADMA for read
*        - 1: Enable ADMA for read
*
* \param adma_wr_flag
*        ADMA write enable flag.
*        - 0: Disable ADMA for write
*        - 1: Enable ADMA for write
*
* \return uint_t
*         Status code indicating success or failure of initialization.
*
* \note This function must be called before any block read/write
*       or partition switch operation.
*
*******************************************************************************/
uint_t emmc_wrp_init(uint_t dma_mode, uint8_t bus_width, uint8_t tx_delay_sweep_flag,
                     uint8_t intr_flag, uint32_t base_address, uint8_t mi_mode,
                     uint8_t adma_rd_flag, uint8_t adma_wr_flag);

/*******************************************************************************
* Function Name: emmc_get_cid
****************************************************************************//**
*
* Retrieve the **Card Identification (CID) register** from the eMMC device
* and update the eMMC properties structure with the CID information.
*
* \param pSDMMCP
*        Pointer to the eMMC properties structure where the CID data
*        will be stored.
*
* \return void
*
* \note The CID register contains manufacturer ID, product name,
*       serial number, and production date details.
*
*******************************************************************************/
void emmc_get_cid(p_sdmmc_properties_t pSDMMCP);
unsigned int emmc_hc_cap(void);
void emmc_setup_adma(int adma_dir, int blocks, unsigned int buffer);
void emmc_setup_admaaddr(unsigned int adma_tx, unsigned int adma_rx);
void emmc_setup_adma_3_addr(unsigned int adma3_intgr_descp,
                            unsigned int adma3_desc_pair);

void emmc_device_mode(p_sdmmc_properties_t pSDMMCP, uint8_t hs_timing,
                      uint32_t base_address, uint8_t intr_flag);
unsigned int emmc_set_bus_width(p_sdmmc_properties_t pSDMMCP, int width, uint8_t intr_flag);
int emmc_switch_mode(uint8_t mode, uint32_t base_address, uint8_t intr_flag);

uint_t emmc_read(unsigned int start_blk, unsigned int blk, unsigned char *puchReadBuff,
                 uint8_t intr_flag, uint8_t mi_mode, uint8_t adma_rd_flag, uint8_t adma_wr_flag);
uint_t emmc_write(unsigned int start_blk,
                  unsigned int blk,
                  const unsigned char *puchWriteBuff,
                  uint8_t intr_flag,
                  uint8_t mi_mode,
                  uint8_t adma_rd_flag,
                  uint8_t adma_wr_flag);
uint_t emmc_read_ext_csd(uint_t *p_buffer, uint8_t intr_flag, uint8_t mi_mode,
                         uint8_t adma_rd_flag, uint8_t adma_wr_flag);

uint32_t emmc_get_sector_count();

int emmc_wait_for_card_detect(void);

void emmc_reset_host(void);

int emmc_mi_read(unsigned int start_blk,
                 unsigned int blk,
                 unsigned char *puchReadBuff);
unsigned int emmc_mi_check_status();
int emmc_mi_write(unsigned int start_blk,
                  unsigned int blk,
                  unsigned char *puchWriteBuff);

unsigned int emmc_send_setup_command(p_sdmmc_properties_t pSDMMCP,
                                     unsigned int Cmd,
                                     unsigned int CmdType,
                                     unsigned int Argument,
                                     unsigned int ResType,
                                     uint8_t intr_flag);

unsigned int emmc_interpret_response(p_sdmmc_properties_t pSDMMCP,
                                     unsigned int ResponseType,
                                     unsigned int ResponseTimeOut);

unsigned int emmc_send_cmd_6(p_sdmmc_properties_t pSDMMCP,
                             unsigned int cmd6_arg,
                             uint8_t intr_flag);
unsigned int emmc_check_card_status(p_sdmmc_properties_t pSDMMCP,
                                    unsigned int R1_Resp_Match,
                                    unsigned int Mask, uint8_t intr_flag);

unsigned int emmc_erase(long long FlashOffset, long long Size, uint8_t intr_flag);
unsigned int emmc_get_extcsd(void);
unsigned int emmc_set_extcsd(unsigned int reg, uint8_t value);
int emmc_rpmb(int flag);
uint_t emmc_switch_partition(uint_t partition_number, uint8_t intr_flag);
uint_t emmc_switch_boot_partition(uint_t partition_number, uint32_t ack, uint8_t intr_flag);
int emmc_clock_config(unsigned int enable, unsigned int rate, uint32_t base_address);
#endif

#ifdef __cplusplus
}
#endif

#endif /* end of _EMMC_H */
