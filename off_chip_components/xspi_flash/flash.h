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
 * @file    xspi_flash.h
 *
 * @brief    This file contains internal definitions, variable and function declarations
 *              of the xSPI flash driver
 *
 * @details
 */

#ifndef __FLASH_INTERNAL_H_
#define __FLASH_INTERNAL_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "xspic.h"

/*******************************************************************************
*                                Enumerated Types
*******************************************************************************/

typedef enum {
    FLASH_INSTANCE_0 = 0,
    FLASH_INSTANCE_1,
    FLASH_INSTANCE_COUNT
} flash_instance_en;

typedef enum {
    FLASH_DRIVER_OK = 0,
    FLASH_DRIVER_ERROR_FAIL = -1,
    FLASH_DRIVER_ERROR_NOT_INITIALIZED = -2,
    FLASH_DRIVER_ERROR_BUSY = -3,
    FLASH_DRIVER_ERROR_TIMEOUT = -4,
    FLASH_DRIVER_ERROR_SECTOR_RO = -5,
    FLASH_DRIVER_ERROR_INVALID_PARAM = -6,
    FLASH_DRIVER_ERROR_UNSUPPORTED = -7,
    FLASH_DRIVER_ERROR_UNKNOWN = -8,
    FLASH_DRIVER_ERROR_NO_FLASH = -9,
    FLASH_DRIVER_ERROR_ERASE_FAILED = -10,
} flash_status_en;

typedef enum flash_type {
    SPI_NOR = 0,
    SPI_NAND = 3,
} flash_type_en;

typedef enum {
    FLASH_IO1 = 0,
    FLASH_IO2 = 1,
    FLASH_IO4 = 2,
    FLASH_IO8 = 3,
} flash_ios_en;

typedef enum {
    FLASH_SDR = 0, // Single Data Rate
    FLASH_DDR = 1, // Double Data Rate
} flash_data_rate_en;

/*******************************************************************************
*                              Type definitions
*******************************************************************************/

struct nand_randomizer {
    int enabled;
    int32_t (*randomizer_init)(uint32_t block_size, uint32_t page_size, uint32_t oob_size);
    uint32_t (*randomize_page)(uint32_t page_addr, const uint8_t *p_data_src, const uint8_t *p_oob_src, uint8_t *p_data_dst,  uint8_t *p_oob_dst);
};

typedef struct {
    uint32_t page_size;        /* 2048 */
    uint32_t oob_size;         /* 64 */
    uint32_t pages_per_block;  /* 64 */
    uint32_t block_size;       /* page_size * pages_per_block */
    uint32_t xspi_pll_freq;    /* XSPI clock target when PLL is ON */
} geometry_t;

typedef struct {
    uint32_t xspi_instance;         /* Hardware instance number */
    uint8_t bank_sel;               /* Bank selection for flash */
    flash_type_en flash_type;       /* Type of flash (SPI_NOR or SPI_NAND) */
    xspi_device_type device_type;   /* Device type for XSPI configuration */
    xspi_cmd_cfg_t rd_cmd;          /* Direct read command configuration */
    xspi_cmd_cfg_t wr_cmd;          /* Direct write command configuration */
    enum xspi_work_mode work_mode;  /* Current work mode (DIRECT or STIG) */
    bool flash_attr_valid;          /* Flash attribute block was loaded successfully */
    st_adjustment_attr flash_attr;  /* Cached flash adjustment attributes */
    uint32_t initialized;
    uint32_t busy;
    enum data_rate default_dtr;
    enum io_lines default_io;
    byte_addressing addr;
    uint8_t *temp_buf;
    size_t temp_buf_size;
    struct nand_randomizer nand_rand; /* NAND randomizer */
    geometry_t geo;
} flash_ctx_t;

typedef struct {
    void *api;
    void *ctx;
    uint32_t device_id;
} flash_device_t;

typedef flash_status_en (*flash_api_configure_direct_mode)(flash_device_t* device);
typedef flash_status_en (*flash_api_set_bus_mode)(flash_device_t* device, flash_ios_en width, flash_data_rate_en rate);
typedef flash_status_en (*flash_api_read_data)(flash_device_t* device, uint32_t addr, void *p_data, uint32_t size);
typedef flash_status_en (*flash_api_program_data)(flash_device_t* device, uint32_t addr, void *p_data, uint32_t size);
typedef flash_status_en (*flash_api_erase_data)(flash_device_t* device, uint32_t addr, uint32_t size);
typedef flash_status_en (*flash_api_get_id)(flash_device_t* device, uint8_t *p_flash_id, int32_t *p_flash_id_len);

typedef struct  {
    flash_api_configure_direct_mode configure_direct_mode;
    flash_api_set_bus_mode set_bus_mode;
    flash_api_read_data read_data;
    flash_api_program_data program_data;
    flash_api_erase_data erase;
    flash_api_get_id get_id;
} flash_driver_api_t;

/*******************************************************************************
*                             Macro Definitions
*******************************************************************************/

#define NOR_OP_WRSR        0x01

/*! @brief opcode for write disable */
#define NOR_OP_WRDI        0x04
/*! @brief opcode for read status register */
#define NOR_OP_RDSR        0x05
/*! @brief opcode for write enable */
#define NOR_OP_WREN        0x06


/*! @brief opcode for sector erase, or 0xD7 */
#define NOR_OP_SE      0x20
/*! @brief opcode for read SFDP */
#define NOR_OP_RDSFDP      0x5A
/*! @brief opcode for chip erase */
#define NOR_OP_CE      0x60
/*! @brief opcode for reset enable */
#define NOR_OP_RSTEN       0x66
/*! @brief opcode for reset */
#define NOR_OP_RST     0x99
/*! @brief opcode for read JEDEC id */
#define NOR_OP_RDID        0x9F
/*! @brief opcode for enable 4-byte address mode */
#define NOR_OP_EN4B        0xB7
/*! @brief opcode for die erase */
#define NOR_OP_DIE_ERASE   0xC4
/*! @brief opcode for exit 4-byte address mode */
#define NOR_OP_EX4B        0xE9

/*! @brief opcode for read */
#define NOR_OP_RD      0x03  //1-1-1
/*! @brief opcode for fast read */
#define NOR_OP_RD_FAST     0x0B   //1-1-dummy-1



/*! @brief opcode for fast read, DTR (3/4 byte address) */
#define NOR_OP_RD_1_1_1_DTR    0x0E

/*! @brief opcode for fast read (dual I/O) */
#define NOR_OP_RD_1_1_2    0x3B    //1-1-dummy-2

/*! @brief opcode for fast read (dual I/O) */
#define NOR_OP_RD_1_2_2    0xBB
/*! @brief opcode for fast read (dual I/O), DTR (3/4 byte address) */
#define NOR_OP_RD_1_2_2_DTR    0xBE

/*! @brief opcode for fast read (quad I/O) */
#define NOR_OP_RD_1_1_4    0x6B

/*! @brief opcode for fast read (quad I/O) */
#define NOR_OP_RD_1_4_4    0xEB
/*! @brief opcode for fast read (quad I/O), DTR (3/4 byte address) */
#define NOR_OP_RD_1_4_4_DTR    0xEE
/*! @brief opcode for fast read (octa I/O) */
#define NOR_OP_RD_1_8_8    0xCB
/*! @brief opcode for fast read (octa I/O), DTR (3 4-byte address) */
#define NOR_OP_RD_1_8_8_DTR    0xFD

/*! @brief opcode for read, 4-byte address */
#define NOR_OP_RD_4B       0x13    //1-1-1

/*! @brief opcode for fast read, 4-byte address */
#define NOR_OP_RD_1_1_1_4B 0x0C
/*! @brief opcode for fast read (dual I/O), 4-byte address */
#define NOR_OP_RD_1_1_2_4B 0x3C
/*! @brief opcode for fast read (dual I/O), 4-byte address */
#define NOR_OP_RD_1_2_2_4B 0xBC
/*! @brief opcode for fast read (quad I/O), 4-byte address */
#define NOR_OP_RD_1_1_4_4B 0x6C
/*! @brief opcode for fast read (quad I/O), 4-byte address */
#define NOR_OP_RD_1_4_4_4B 0xEC
/*! @brief opcode for fast read (octa I/O), 4-byte address */
#define NOR_OP_RD_1_1_8_4B 0x7C
/*! @brief opcode for fast read (octa I/O), 4-byte address */
#define NOR_OP_RD_1_8_8_4B 0xCC

/*! @brief opcode for page program (1bit I/O) */
#define NOR_OP_PP_1_1_1    0x2


/*! @brief opcode for page program (quad I/O) */
#define NOR_OP_PP_1_1_4    0x32

/*! @brief opcode for page program (quad I/O) 1bit CMD, 4bit ADDR, 4bit DATA*/
#define NOR_OP_PP_1_4_4    0x38

/*! @brief opcode for page program (octa I/O) */
#define NOR_OP_PP_1_1_8    0x82
/*! @brief opcode for page program (octa I/O) */
#define NOR_OP_PP_1_8_8    0xC2

/*! @brief opcode for page program, 4-byte address */
#define NOR_OP_PP_1_1_1_4B 0x12
/*! @brief opcode for page program (quad I/O), 4-byte address */
#define NOR_OP_PP_1_1_4_4B 0x34
/*! @brief opcode for page program (quad I/O), 4-byte address */
#define NOR_OP_PP_1_4_4_4B 0x3E
/*! @brief opcode for page program (octa I/O), 4-byte address */
#define NOR_OP_PP_1_1_8_4B 0x84
/*! @brief opcode for page program (octa I/O), 4-byte address */
#define NOR_OP_PP_1_8_8_4B 0x8E

#define NOR_OP_ERASE_SECTOR    0x20   //1sector=4KB,0x1000
/*! @brief opcode for erase 32kB sector */
#define NOR_OP_ERASE_32_BLK    0x52
/*! @brief opcode for erase 64kB sector */
#define NOR_OP_ERASE_64_BLK    0xD8

#define FLASH_REG_RD_SELECT(reg)      0
#define FLASH_REG_WR_SELECT(reg)      0

/* NAND Status Register (0xC0) bits */
#define NAND_STATUS_OIP        (1U << 0)  /* Operation In Progress */
#define NAND_STATUS_WEL        (1U << 1)  /* Write Enable Latch */
#define NAND_STATUS_E_FAIL     (1U << 2)  /* Erase Fail */
#define NAND_STATUS_P_FAIL     (1U << 3)  /* Program Fail */

/* ECC status bits [5:4] */
#define NAND_STATUS_ECC_SHIFT  4
#define NAND_STATUS_ECC_MASK   (0x3U << NAND_STATUS_ECC_SHIFT)

#define NAND_STATUS_ECC_OK_0   0x0  /* 00b: no errors */
#define NAND_STATUS_ECC_OK_1   0x1  /* 01b: 1–4 corrected */
#define NAND_STATUS_ECC_ERR    0x2  /* 10b: uncorrectable */
#define NAND_STATUS_ECC_OK_2   0x3  /* 11b: 5–8 corrected */

/*******************************************************************************
*                             Function Prototypes
*******************************************************************************/

/**
 * \brief Read JEDEC ID from flash device.
 * \param instance_id Flash/XSPI Instance ID
 * \param bank_sel chip select option
 * \param jedec_id Pointer to receive JEDEC ID value
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_read_jedec_id(uint32_t instance_id,  uint8_t bank_sel, uint32_t *jedec_id);

/**
 * \brief Initialize the flash interface including XSPI controller, PHY, and flash device.
 * \param instance_id Flash/XSPI Instance ID
 * \return flash_status_t Status code indicating success or the reason for failure.
 */
flash_status_en flash_init(flash_instance_en instance, uint8_t bank_sel, flash_type_en flash_type);

/**
 * \brief Configure I/O bus width and data transfer rate for flash operations.
 * \param instance_id Flash/XSPI Instance ID
 * \param width I/O bus width configuration
 * \param rate Data transfer rate configuration
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_set_bus_mode(uint32_t instance_id, flash_ios_en width, flash_data_rate_en rate);

/**
 * \brief Read data from flash memory.
 * \param instance_id Flash/XSPI Instance ID
 * \param addr Flash memory address to read from
 * \param buf Pointer to buffer to store read data
 * \param len Number of bytes to read
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_read(uint32_t instance_id, uint32_t addr, void *buf, size_t len);

/**
 * \brief Write data to flash memory.
 * \param instance_id Flash/XSPI Instance ID
 * \param addr Flash memory address to write to
 * \param data Pointer to data buffer to write
 * \param len Number of bytes to write
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_write(uint32_t instance_id, uint32_t addr, const void *data, size_t len);

/**
 * \brief Erase one flash sector.
 * \param instance_id Flash/XSPI Instance ID
 * \param addr Flash memory address within the sector to erase
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_erase(uint32_t instance_id, uint32_t addr, uint32_t len);

/**
 * \brief Configure XSPI controller for direct memory access mode.
 * \param instance_id Flash/XSPI Instance ID
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_configure_direct_mode(uint32_t instance_id);

/**
 * \brief Read flash status register.
 * \param instance_id Flash/XSPI Instance ID
 * \param status Pointer to receive status register value
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_read_status(uint32_t instance_id, uint32_t *status);

/**
 * \brief Enable write operations on flash device.
 * \param instance_id Flash/XSPI Instance ID
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_write_enable(uint32_t instance_id);

flash_status_en flash_erase_block(uint32_t instance_id);

flash_status_en flash_check_if_initialized(uint32_t instance_id);

flash_status_en flash_lock(uint32_t instance_id);

flash_status_en flash_unlock(uint32_t instance_id);

flash_status_en flash_enter_xip(uint32_t instance_id);

flash_status_en flash_exit_xip(uint32_t instance_id);

flash_status_en flash_nand_read(uint32_t instance_id, uint32_t addr, void *buf, size_t len);

flash_status_en flash_nand_write(uint32_t instance_id, uint32_t addr, const void *buf, size_t len);

flash_status_en flash_nand_erase_block(uint32_t instance, uint32_t start_block, uint32_t size);

flash_status_en nand_program_load(uint32_t instance_id, const uint8_t *data, size_t len);

flash_status_en nand_program_execute(uint32_t instance_id, uint32_t page_addr);

flash_status_en nand_read_protection_bits(uint32_t instance_id);

flash_status_en nand_clear_protection_bits(uint32_t instance_id);

flash_status_en nand_read_page(uint32_t instance_id, uint32_t page_num, uint8_t *data_buf, uint8_t *oob_buf);

flash_status_en nand_read_multipage(uint32_t instance_id, uint32_t start_page_num, uint8_t *data_buf,
                                    uint32_t page_count, bool is_oob);

bool flash_is_bad_block(uint32_t instance, uint32_t block_id);

flash_device_t *get_flash_device(flash_instance_en id);

#ifdef __cplusplus
}
#endif

#endif    // _FLASH_INTERNAL
