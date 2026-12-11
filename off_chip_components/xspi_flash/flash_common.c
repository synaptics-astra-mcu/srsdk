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
 * @file flash_common.c
 *
 * @brief This file contains the implementation of the flash related functions.
 *
 * @details This file provides the implementation for any generic interface for flash functionality.
 */

#include <stdlib.h>
#include <string.h>
#include "FreeRTOS.h"
#include "semphr.h"
#include "syna_device.h"
#include "flash.h"
#include "xspi_registers.h"
#include "xspic.h"
#include "f35uqb002g.h"
#if CONFIG_MODULE_FLASH_TYPE_ISSI25WX256
#include "issi25wx256.h"
#elif CONFIG_MODULE_FLASH_TYPE_W25Q128JW
#include "w25q128jw.h"
#elif CONFIG_MODULE_FLASH_TYPE_GD25LE128
#include "gd25le128.h"
#endif

#include "logger.h"

#define FLASH_ATTR_READ_CMD             0x03
#define FLASH_ATTR_FALLBACK_PLL_OFF_MHZ (XSPIC_INIT_PLL_OFF_CLK_FREQ / 1000000U)

#ifdef XSPI_NAND_PLL_FREQ_DEFAULT
#define XSPI_PLL_FREQ_VALUE XSPI_NAND_PLL_FREQ_DEFAULT
#else
#define XSPI_PLL_FREQ_VALUE XSPIC_INIT_PLL_ON_CLK_FREQ
#endif

uint32_t get_nand_skip_blks(void);
void soc_set_default_flash_attributes(st_adjustment_attr *attr, uint8_t mfg_id);

#if CONFIG_MODULE_NAND_RANDOMIZER_ENABLED
#include "nand_randomizer.h"
#else

/**
 * \brief Check whether a NAND block address should use randomization.
 * \param addr                 NAND data address used to determine the target block
 * \param skip_randomized_blks Number of initial randomized blocks to skip
 * \return bool Always returns false in the weak default implementation.
 */
__attribute__((weak)) bool is_nand_block_randomized(uint32_t addr, uint32_t skip_randomized_blks)
{
    (void)addr;
    (void)skip_randomized_blks;
    return false;
}

__attribute__((weak)) uint32_t get_nand_skip_blks(void)
{
    return 0;
}
#endif

static SemaphoreHandle_t xspi_flash_lock_sem;

/**
 * Based on U-Boot spinand_readid_method
 */
typedef enum {
    NAND_READID_OPCODE = 0,
    NAND_READID_OPCODE_ADDR,
    NAND_READID_OPCODE_DUMMY,
    NAND_READID_METHOD_MAX
} nand_readid_method_t;

/**
 * JEDEC ID to NAND geometry lookup table entry
 */
typedef struct {
    uint32_t jedec_id;
    geometry_t geo;
} nand_geometry_entry_t;

/**
 * Supported NAND device geometries by JEDEC ID
 */
static const nand_geometry_entry_t nand_geometry_table[] = {
    /* 4Gb SPI-NAND */
    /* F35UQB004G (Foresee 4Gb SPI NAND): 4K page, 256K block, 128 OOB */
    { 0xCD4343, { .page_size = 4096, .oob_size = 128, .pages_per_block = 64, .block_size = 256 * 1024, .xspi_pll_freq = XSPI_PLL_FREQ_VALUE } },
     /* W25N04LW (Foresee 4Gb SPI NAND): 4K page, 256K block, 128 OOB */
    { 0xEFB223, { .page_size = 4096, .oob_size = 128, .pages_per_block = 64, .block_size = 256 * 1024, .xspi_pll_freq = XSPI_PLL_FREQ_VALUE } },
    /* MX35UF4GE4AD (Macronix 4Gb SPI NAND): 4K page, 256K block, 256 OOB */
    { 0xC2B703, { .page_size = 4096, .oob_size = 256, .pages_per_block = 64, .block_size = 256 * 1024, .xspi_pll_freq = XSPI_PLL_FREQ_VALUE } },

    /* 2Gb SPI-NAND */
    /* F35UQB002G (Foresee 2Gb SPI NAND): 2K page, 128K block, 128 OOB */
    { 0xCD4242, { .page_size = 2048, .oob_size = 64, .pages_per_block = 64, .block_size = 128 * 1024, .xspi_pll_freq = XSPI_PLL_FREQ_VALUE } },
    /* XCSP2xXPK-IT (2Gb) */
    { 0x6CA10C, { .page_size = 2048, .oob_size = 64, .pages_per_block = 64, .block_size = 128 * 1024, .xspi_pll_freq = XSPI_PLL_FREQ_VALUE } },
    /* W25N02KW 2Gb */
    { 0xEFBA22, { .page_size = 2048, .oob_size = 128, .pages_per_block = 64, .block_size = 128 * 1024, .xspi_pll_freq = XSPI_PLL_FREQ_VALUE } },
    /* MX35UF2GE4AD 2Gb */
    { 0xC2A603, { .page_size = 2048, .oob_size = 128, .pages_per_block = 64, .block_size = 128 * 1024, .xspi_pll_freq = XSPI_PLL_FREQ_VALUE } },
};

/**
 * Look up NAND geometry from JEDEC ID.
 *
 */
static bool nand_geometry_lookup(uint32_t jedec_id, geometry_t *geo)
{
    size_t i;
    size_t table_size = sizeof(nand_geometry_table) / sizeof(nand_geometry_table[0]);

    for (i = 0; i < table_size; i++) {
        if (nand_geometry_table[i].jedec_id == jedec_id) {
            *geo = nand_geometry_table[i].geo;
            return true;
        }
    }
    return false;
}

static bool nand_jedec_id_known(uint32_t jedec_id)
{
    size_t i;
    size_t table_size = sizeof(nand_geometry_table) / sizeof(nand_geometry_table[0]);

    for (i = 0; i < table_size; i++) {
        if (nand_geometry_table[i].jedec_id == jedec_id) {
            return true;
        }
    }
    return false;
}

static const char *nand_readid_method_name(nand_readid_method_t method)
{
    switch (method) {
    case NAND_READID_OPCODE:      return "OPCODE";
    case NAND_READID_OPCODE_ADDR: return "OPCODE_ADDR";
    case NAND_READID_OPCODE_DUMMY:return "OPCODE_DUMMY";
    default:                      return "UNKNOWN";
    }
}

static flash_status_en flash_read_jedec_id_nand(uint32_t instance_id, uint8_t bank_sel, uint32_t *jedec_id)
{
    uint8_t id_bytes[4] = {0};
    xspi_cmd_cfg_t cmd;
    int ret;
    nand_readid_method_t method;
    flash_status_en last_err = FLASH_DRIVER_ERROR_FAIL;
    bool saw_valid_unknown_jedec = false;
    uint32_t unknown_jedec_id = 0;

    xspi_set_chip_select(instance_id, bank_sel);

    const struct {
        nand_readid_method_t method;
        uint8_t addr_bytes;
        uint8_t dummy_count;
    } variants[NAND_READID_METHOD_MAX] = {
        { NAND_READID_OPCODE,      0, 0 },
        { NAND_READID_OPCODE_ADDR, 1, 0 },
        { NAND_READID_OPCODE_DUMMY,0, 1 },
    };

    LOG_DEBUG(LOG_MOD_FLASH, "NAND READ_ID: trying %d variants\n", (int)NAND_READID_METHOD_MAX);

    for (method = NAND_READID_OPCODE; method < NAND_READID_METHOD_MAX; method++) {
        memset(id_bytes, 0, sizeof(id_bytes));

        cmd = (xspi_cmd_cfg_t){
            .stig_cmd    = 0x9F,
            .cmd_mode    = STR1,
            .addr_mode   = STR1,
            .data_mode   = STR1,
            .addr_bytes  = variants[method].addr_bytes,
            .dummy_count = variants[method].dummy_count,
        };

        LOG_DEBUG(LOG_MOD_FLASH,
                 "NAND READ_ID[%d/%d] method=%s: stig_cmd=0x%02X addr_bytes=%u dummy_count=%u\n",
                 (int)method + 1, (int)NAND_READID_METHOD_MAX,
                 nand_readid_method_name(method),
                 cmd.stig_cmd, cmd.addr_bytes, cmd.dummy_count);

        ret = xspic_stig_cmd_read(instance_id, &cmd, 0, 4, (uint32_t *)id_bytes);
        if (ret != XSPI_DRIVER_OK) {
            LOG_WARNING(LOG_MOD_FLASH,
                        "NAND READ_ID method=%s: xspic_stig_cmd_read failed ret=%d\n",
                        nand_readid_method_name(method), ret);
            last_err = FLASH_DRIVER_ERROR_FAIL;
            continue;
        }

        *jedec_id = ((uint32_t)id_bytes[0] << 16) |
                     ((uint32_t)id_bytes[1] << 8)  |
                     (uint32_t)id_bytes[2];

        LOG_DEBUG(LOG_MOD_FLASH,
                 "NAND READ_ID method=%s: raw=[0x%02X 0x%02X 0x%02X 0x%02X] JEDEC=0x%06X\n",
                 nand_readid_method_name(method),
                 id_bytes[0], id_bytes[1], id_bytes[2], id_bytes[3], *jedec_id);

        if (id_bytes[0] == 0x00 || id_bytes[0] == 0xFF) {
            LOG_DEBUG(LOG_MOD_FLASH,
                        "NAND READ_ID method=%s: mfr=0x%02X invalid, try next\n",
                        nand_readid_method_name(method), id_bytes[0]);
            last_err = FLASH_DRIVER_ERROR_FAIL;
            continue;
        }

        if (nand_jedec_id_known(*jedec_id)) {
            LOG_DEBUG(LOG_MOD_FLASH,
                     "NAND READ_ID method=%s: JEDEC=0x%06X matched in table\n",
                     nand_readid_method_name(method), *jedec_id);
            return FLASH_DRIVER_OK;
        }

        LOG_DEBUG(LOG_MOD_FLASH,
                    "NAND READ_ID method=%s: JEDEC=0x%06X not in geometry table, try next variant\n",
                    nand_readid_method_name(method), *jedec_id);
        saw_valid_unknown_jedec = true;
        unknown_jedec_id = *jedec_id;
        last_err = FLASH_DRIVER_ERROR_FAIL;
    }

    if (saw_valid_unknown_jedec) {
        *jedec_id = unknown_jedec_id;
        LOG_WARNING(LOG_MOD_FLASH,
                    "NAND READ_ID: using unknown JEDEC=0x%06X with default NAND geometry\n",
                    *jedec_id);
        return FLASH_DRIVER_OK;
    }

    LOG_ERROR(LOG_MOD_FLASH, "NAND READ_ID: all %d variants failed\n", (int)NAND_READID_METHOD_MAX);
    return last_err;
}

/* List Flash devices, XSPI Instance x Chip select */
#define FLASH_CTX(v_id,  _io_lines, _data_rate, _addr, _flash_type, _work_mode, _nand_rand_ctx) \
    static flash_ctx_t ctx_##v_id = {                                               \
        .flash_type = _flash_type,                                                  \
        .device_type = _flash_type == SPI_NOR ? PROFILE_1 : PROFILE_NAND,           \
        .work_mode = _work_mode,                                                    \
        .initialized = 0,                                                           \
        .default_io = _io_lines,                                                     \
        .default_dtr = _data_rate,                                                  \
        .addr = _addr,                                                             \
        .nand_rand = _nand_rand_ctx,                                               \
        .geo = {                                                                   \
            .page_size = (_flash_type == SPI_NAND) ? 2048U : 0U,                  \
            .oob_size = (_flash_type == SPI_NAND) ? 64U : 0U,                     \
            .pages_per_block = (_flash_type == SPI_NAND) ? 64U : 0U,              \
            .block_size = (_flash_type == SPI_NAND) ? (128U * 1024U) : 0U,        \
            .xspi_pll_freq = (_flash_type == SPI_NAND) ? XSPI_PLL_FREQ_VALUE : 0U \
        }                                                             \
    };                                                  \
static flash_device_t flash_device_##v_id = {                                  \
    .ctx = &ctx_##v_id,                                                        \
};
SOC_FLASH_LIST
#undef FLASH_CTX

flash_device_t * const flash_devices_map[] = {
#define FLASH_CTX(v_id, _io_lines, _data_rate, _addr, _flash_type, _work_mode, _nand_rand_ctx) &flash_device_##v_id,
SOC_FLASH_LIST
#undef FLASH_CTX
};

/**
 * \brief Get the flash device descriptor for a given instance.
 * \param id Flash instance identifier
 * \return flash_device_t* Pointer to the device descriptor, or NULL if the instance is invalid.
 */
flash_device_t *get_flash_device(flash_instance_en id)
{
    if (id >= FLASH_INSTANCE_COUNT) {
        return NULL;
    }
    return flash_devices_map[id];
}

/**
 * \brief Retrieve the device and context pointers for a flash instance.
 * \param instance_id Flash/XSPI Instance ID
 * \param device_out  Optional pointer to receive the flash device object
 * \param ctx_out     Optional pointer to receive the flash context object
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
static flash_status_en flash_get_device_ctx(uint32_t instance_id,
                                            flash_device_t **device_out,
                                            flash_ctx_t **ctx_out)
{
    flash_device_t *device = get_flash_device((flash_instance_en)instance_id);
    flash_ctx_t *ctx = NULL;

    if ((device == NULL) || (device->ctx == NULL)) {
        LOG_ERROR(LOG_MOD_FLASH, "Invalid flash instance %u\n", instance_id);
        return FLASH_DRIVER_ERROR_NOT_INITIALIZED;
    }

    ctx = (flash_ctx_t *)device->ctx;
    if (device_out != NULL) {
        *device_out = device;
    }
    if (ctx_out != NULL) {
        *ctx_out = ctx;
    }
    return FLASH_DRIVER_OK;
}

/**
 * \brief Acquire exclusive access to a flash context.
 * \param ctx Pointer to the flash context to lock
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
static flash_status_en flash_acquire_lock(flash_ctx_t *ctx)
{
    if ((ctx == NULL) || (xspi_flash_lock_sem == NULL)) {
        return FLASH_DRIVER_ERROR_NOT_INITIALIZED;
    }

    if (xSemaphoreTake(xspi_flash_lock_sem, portMAX_DELAY) != pdTRUE) {
        return FLASH_DRIVER_ERROR_UNKNOWN;
    }

    if (ctx->busy != 0U) {
        xSemaphoreGive(xspi_flash_lock_sem);
        return FLASH_DRIVER_ERROR_BUSY;
    }

    if (xspic_engine_busy(ctx->xspi_instance)) {
        xSemaphoreGive(xspi_flash_lock_sem);
        return FLASH_DRIVER_ERROR_BUSY;
    }

    ctx->busy = 1U;
    return FLASH_DRIVER_OK;
}

/**
 * \brief Release exclusive access to a flash context.
 * \param ctx Pointer to the flash context to unlock
 */
static void flash_release_lock(flash_ctx_t *ctx)
{
    if (ctx != NULL) {
        ctx->busy = 0U;
    }
    if (xspi_flash_lock_sem != NULL) {
        xSemaphoreGive(xspi_flash_lock_sem);
    }
}

/**
 * \brief Ensure the temporary NAND page buffer is large enough.
 * \param ctx Pointer to the flash context
 * \param required Required buffer size in bytes
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
static flash_status_en nand_prepare_page_buffer(flash_ctx_t *ctx, size_t required)
{
    uint8_t *scratch;

    if (ctx == NULL) {
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }

    if (ctx->temp_buf_size >= required) {
        return FLASH_DRIVER_OK;
    }

    scratch = malloc(required);
    if (scratch == NULL) {
        LOG_ERROR(LOG_MOD_FLASH, "Failed to allocate NAND scratch buffer (%u bytes)\n", (unsigned int)required);
        return FLASH_DRIVER_ERROR_NOT_INITIALIZED;
    }

    free(ctx->temp_buf);
    ctx->temp_buf = scratch;
    ctx->temp_buf_size = required;
    return FLASH_DRIVER_OK;
}

/**
 * \brief Configure three-byte or four-byte address mode for supported flash devices.
 * \param instance_id Flash/XSPI Instance ID
 */
static void flash_configure_byte_addressing(uint32_t instance_id)
{
    flash_device_t *device = NULL;
    flash_ctx_t *ctx = NULL;
    if (flash_get_device_ctx(instance_id, &device, &ctx) != FLASH_DRIVER_OK) {
        return;
    }

    switch (device->device_id) {
        case 0x1880EF :
            break;
        case 0x1A5B9D :
            if(ctx->addr == BYTE_4) {
                xspi_cmd_cfg_t cmd_4b = {0xb7, 0xb7, 0, STR1, 0, STR1, STR1, 0,0, 0, {0, 0}} ;
                xspic_stig_cmd_write(instance_id, &cmd_4b, 0, 0, NULL);
            }
            else {
                xspi_cmd_cfg_t cmd_3b = {0xe9, 0xe9, 0, STR1, 0, STR1, STR1, 0,0, 0, {0, 0}} ;
                xspic_stig_cmd_write(instance_id, &cmd_3b, 0, 0, NULL);
            }
            break;
        default:
            break;
    }
}

/**
 * \brief Insert a small blocking delay using NOP instructions.
 * \param us Delay duration in microseconds
 */
static void flash_nop_delay(uint32_t us)
{
    uint32_t system_core_clk;
    clk_get_rate(SOC_BASE_CLK, &system_core_clk);

    int32_t delay_cycles = us * (system_core_clk / (1000 * 1000)); // Approximate number of cycles for 1us
    for(volatile uint32_t i = 0; i < delay_cycles; i++) {
        __NOP();
    }
}

/**
 * \brief Check whether a flash instance has been initialized.
 * \param instance_id Flash/XSPI Instance ID
 * \return flash_status_en Status code indicating whether initialization is complete.
 */
flash_status_en flash_check_if_initialized(uint32_t instance_id)
{
    flash_ctx_t *ctx = NULL;
    flash_status_en status = flash_get_device_ctx(instance_id, NULL, &ctx);

    if (status != FLASH_DRIVER_OK) {
        return FLASH_DRIVER_ERROR_NOT_INITIALIZED;
    }

    return (ctx->initialized == 1U) ? FLASH_DRIVER_OK : FLASH_DRIVER_ERROR_NOT_INITIALIZED;
}

/**
 * \brief Lock a flash instance for exclusive access.
 * \param instance_id Flash/XSPI Instance ID
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_lock(uint32_t instance_id)
{
    flash_ctx_t *ctx = NULL;
    flash_status_en status = flash_get_device_ctx(instance_id, NULL, &ctx);

    if (status != FLASH_DRIVER_OK) {
        return status;
    }

    return flash_acquire_lock(ctx);
}

/**
 * \brief Unlock a previously locked flash instance.
 * \param instance_id Flash/XSPI Instance ID
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_unlock(uint32_t instance_id)
{
    flash_ctx_t *ctx = NULL;
    flash_status_en status = flash_get_device_ctx(instance_id, NULL, &ctx);

    if (status != FLASH_DRIVER_OK) {
        return status;
    }

    flash_release_lock(ctx);
    return FLASH_DRIVER_OK;
}

/**
 * \brief Read JEDEC ID from flash device.
 * \param instance_id Flash/XSPI Instance ID
 * \param jedec_id Pointer to receive JEDEC ID value
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_read_jedec_id(uint32_t instance_id, uint8_t bank_sel, uint32_t *jedec_id)
{
    uint8_t *dev_id = (uint8_t *)jedec_id;
    uint32_t rd_len = 12;
    int32_t flash_id_idx;
    int32_t ret_code = FLASH_DRIVER_OK;
    uint8_t flash_id[12] = {0};
    flash_ctx_t *ctx = NULL;
    flash_status_en status = flash_get_device_ctx(instance_id, NULL, &ctx);

    if ((status != FLASH_DRIVER_OK) || (jedec_id == NULL)) {
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }

    if (ctx->flash_type == SPI_NAND) {
        return flash_read_jedec_id_nand(instance_id, bank_sel, jedec_id);
    }

    /* NOR: original logic */
    xspi_cmd_cfg_t cmd = {
        .stig_cmd = 0x9F,
        .cmd_mode = STR1,
        .addr_mode = STR1,
        .data_mode = STR1,
        .addr_bytes = 0,
        .dummy_count = ctx->device_type == SPI_NOR ? 0 : 8
    };

    xspi_set_chip_select(instance_id, bank_sel);
    ret_code = xspic_stig_cmd_read(instance_id, &cmd, 0, rd_len, (uint32_t *)&flash_id);
    if (ret_code != XSPI_DRIVER_OK) {
        return ret_code;
    }

    for (flash_id_idx = 0; flash_id_idx < (int32_t)rd_len; flash_id_idx++) {
        if (flash_id[flash_id_idx] != 0x7F) {
            break;
        }
    }

    if ((flash_id_idx + 2) >= (int32_t)rd_len) {
        return FLASH_DRIVER_ERROR_FAIL;
    }

    for (int32_t i = 0; i < 3; i++) {
        dev_id[i] = flash_id[flash_id_idx + i];
    }

    LOG_DEBUG(LOG_MOD_FLASH, "JEDEC ID: 0x%X\n", *jedec_id);
    *jedec_id = *jedec_id & 0x00FFFFFF;
    return FLASH_DRIVER_OK;
}

/**
 * \brief Detect the flash device on a chip select and store its JEDEC ID.
 * \param instance_id Flash/XSPI Instance ID
 * \param cs Chip-select or bank-select value
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
static flash_status_en flash_assign_device(uint32_t instance_id, uint8_t cs)
{
    uint32_t jedec_id = 0;

    if(flash_read_jedec_id(instance_id, cs, &jedec_id) != FLASH_DRIVER_OK)
        return FLASH_DRIVER_ERROR_FAIL;

    LOG_INFO(LOG_MOD_FLASH, "Assigned JEDEC ID: 0x%X\n", jedec_id);

    flash_devices_map[instance_id]->device_id = jedec_id;

    if (jedec_id == 0 || jedec_id == 0xFFFFFF || jedec_id == 0x7F7F7F) {
        return FLASH_DRIVER_ERROR_NO_FLASH;
    }

    return FLASH_DRIVER_OK;
}

static flash_status_en flash_read_attributes(uint32_t instance_id,
                                             st_adjustment_attr *attr,
                                             bool *loaded_from_flash)
{
    xspi_cmd_cfg_t cmd = {
        .stig_cmd = FLASH_ATTR_READ_CMD,
        .cmd_mode = STR1,
        .addr_mode = STR1,
        .data_mode = STR1,
        .addr_bytes = 3,
        .dummy_count = 0
    };
    xspi_status_en status;

    *loaded_from_flash = false;
    memset(attr, 0, sizeof(*attr));

    status = xspic_stig_cmd_read(instance_id, &cmd, 0, sizeof(*attr), (uint32_t *)attr);
    if (status != XSPI_DRIVER_OK) {
        return FLASH_DRIVER_ERROR_FAIL;
    }

    LOG_DEBUG(LOG_MOD_XSPI,
             "XSPI attr magic read=0x%08X expected=0x%08X\n",
             attr->Magic_Number,
             MAGIC_OPCODE_ID);

    *loaded_from_flash = (attr->Magic_Number == MAGIC_OPCODE_ID);
    return FLASH_DRIVER_OK;
}

#if CONFIG_MODULE_FLASH_ATTRIB_DB_ENABLED

#define FLASH_ATTR_BLOCK_WORDS      64U     /* One flash page, covers the whole attribute block */
#define FLASH_ATTR_SLOW_FREQ_MHZ    34U

/* Words before FlashImageOffset are common to the app struct and the on-flash block layout. */
_Static_assert(offsetof(st_adjustment_attr, FlashImageOffset) == (28U * sizeof(uint32_t)),
               "st_adjustment_attr prefix must match the flash attribute block");

static const st_fast_adjustment_attr adj_attr_db[] = {
 //jedec_id  //max_freq  //supp_4_bit //dummy_cycles //rd_sr1_cmd //rd_sr2_cmd //wr_sr_cmd //sr_qe_bit
{0x001860C8, 0x00000064, 0x00000001,  0x00000006, 	 0x00000005,  0x00000035,  0x00000001, 0x00000009}, // GigaDevice, 	(GD25LQ128D), 							128M-bit, Max Serial Clock Frequency of xSPI 4X I/O Read (EBH) 104MHz, nearest xSPI clk 100MHz
{0x001760C8, 0x00000064, 0x00000001,  0x00000006, 	 0x00000005,  0x00000035,  0x00000001, 0x00000009}, // GigaDevice, 	(GD25LQ64C), 							64M-bit,  Max Serial Clock Frequency of xSPI 4X I/O Read (EBH) 104MHz, nearest xSPI clk 100MHz
{0x003825C2, 0x00000064, 0x00000001,  0x00000006, 	 0x00000005,  0x00000000,  0x00000001, 0x00000006}, // Macronix,	(MX25U12832F),							128M-bit, Max Serial Clock Frequency of xSPI 4X I/O Read (EBH) 104MHz, nearest xSPI clk 104MHz
{0x001860EF, 0x00000064, 0x00000001,  0x00000006, 	 0x00000005,  0x00000035,  0x00000001, 0x00000009}, // Windbond,	(W25Q128FW + W25Q128JW + W25Q12PW), 	128M-bit, Max Serial Clock Frequency of xSPI 4X I/O Read (EBH) 104MHz, nearest xSPI clk 100MHz
{0x00184120, 0x00000086, 0x00000001,  0x00000006, 	 0x00000005,  0x00000035,  0x00000001, 0x00000009}, // XMC,			(XM25QU128CWIQT08S), 					128M-bit, Max Serial Clock Frequency of xSPI 4X I/O Read (EBH) 133MHz, nearest xSPI clk 134MHz
{0x00186585, 0x00000064, 0x00000001,  0x00000006, 	 0x00000005,  0x00000035,  0x00000001, 0x00000009}, // PUYA,		(PY25Q128LA), 							128M-bit, Max Serial Clock Frequency of xSPI 4X I/O Read (EBH) 133MHz, nearest xSPI clk 134MHz
{0x0018781C, 0x00000064, 0x00000001,  0x00000006, 	 0x00000005,  0x00000035,  0x00000001, 0x00000009}  // EON,          (EN25SX128A),							128M-bit, Max Serial Clock Frequency of xSPI 4X I/O Read (EBH) 133MHz, nearest xSPI clk 134MHz
};

static uint32_t fast_adjustment_attr_get_max_elements(void)
{

	return (sizeof(adj_attr_db) / sizeof(st_fast_adjustment_attr));
}


static void flash_cmd_from_lut(const uint32_t *row, xspi_cmd_cfg_t *cmd)
{
    cmd->stig_cmd = row[0];
    cmd->cmd_mode = row[1];
    cmd->addr_mode = row[2];
    cmd->data_mode = row[3];
    cmd->addr_bytes = row[4];
    cmd->dummy_count = row[5];
}

static void flash_set_fast_phy_params(st_phy_parameters *phy, uint32_t freq_mhz)
{
    switch (freq_mhz) {
        case 34:
            phy->dll_master_ctrl_reg_val = 0x001400FF;
            phy->dll_slave_ctrl_reg_val = 0x00003300;
            phy->dll_phy_ctrl_reg_val = 0x00000707;
            break;
        case 67:
            phy->dll_master_ctrl_reg_val = 0x0014008E;
            phy->dll_slave_ctrl_reg_val = 0x00003322;
            phy->dll_phy_ctrl_reg_val = 0x00000707;
            break;
        case 100:
            phy->dll_master_ctrl_reg_val = 0x0014005F;
            phy->dll_slave_ctrl_reg_val = 0x00003366;
            phy->dll_phy_ctrl_reg_val = 0x00000707;
            break;
        case 134:
            phy->dll_master_ctrl_reg_val = 0x00140047;
            phy->dll_slave_ctrl_reg_val = 0x00003338;
            phy->dll_phy_ctrl_reg_val = 0x00200707;
            break;
        default:
            break;
    }
}

/**
 * \brief Switch SLOW attributes to the FAST settings of the JEDEC database and rewrite flash block A.
 * \details Block B (0x1000) is never touched. The magic word is programmed last so an
 *          interrupted update leaves block A invalid instead of half-written.
 * \param ctx      Flash context
 * \param jedec_id JEDEC ID of the detected flash
 * \param attr     Attributes read from flash; updated in place when switched to FAST
 * \param upgraded Set to true when the attributes were switched to FAST
 * \return flash_status_en FLASH_DRIVER_OK when nothing had to change or the rewrite succeeded.
 */
static flash_status_en flash_upgrade_attributes(flash_ctx_t *ctx, uint32_t jedec_id,
                                                st_adjustment_attr *attr, bool *upgraded)
{
    const st_fast_adjustment_attr *fast = NULL;
    uint32_t raw[FLASH_ATTR_BLOCK_WORDS];
    uint32_t max_elements = fast_adjustment_attr_get_max_elements();
    enum io_lines ios = xspi_get_io_mode(ctx->xspi_instance);
    enum data_rate dtr = xspi_get_data_rate(ctx->xspi_instance);
    xspi_cmd_cfg_t cmd_read = {
        .stig_cmd = FLASH_ATTR_READ_CMD,
        .cmd_mode = STR1,
        .addr_mode = STR1,
        .data_mode = STR1,
        .addr_bytes = 3,
        .dummy_count = 0
    };
    xspi_cmd_cfg_t cmd_erase = {};
    xspi_cmd_cfg_t cmd_prog = {};

    *upgraded = false;

    for (uint32_t i = 0; i < max_elements; i++) {
        if (adj_attr_db[i].jedec_id == jedec_id) {
            fast = &adj_attr_db[i];
            break;
        }
    }
    if (fast == NULL) {
        LOG_WARNING(LOG_MOD_XSPI, "JEDEC 0x%06X is not in the fast attribute database\n", jedec_id);
        return FLASH_DRIVER_OK;
    }

    if ((attr->Pll_On_Max_QSPI_Frequency_in_MHz != FLASH_ATTR_SLOW_FREQ_MHZ) && (attr->Support_4_bit != 0U)) {
        return FLASH_DRIVER_OK;
    }

    attr->Pll_On_Max_QSPI_Frequency_in_MHz = fast->max_freq;
    attr->Support_4_bit = fast->support_4_bit;
    attr->QuadRead_Num_Dummy_Cycles = fast->num_dummy_cycles;
    attr->RD_SR1_CMD = fast->rd_sr1_cmd;
    attr->RD_SR2_CMD = fast->rd_sr2_cmd;
    attr->WR_SR_CMD = fast->wr_sr_cmd;
    attr->SR_QE_BIT = fast->sr_qe_bit;
    flash_set_fast_phy_params(&attr->PLL_On_Phy_parameters, fast->max_freq);
    *upgraded = true;

    /* Patch the words shared with the attribute struct, keep the rest of the block as programmed. */
    if (xspic_stig_cmd_read(ctx->xspi_instance, &cmd_read, 0, sizeof(raw), raw) != XSPI_DRIVER_OK) {
        return FLASH_DRIVER_ERROR_FAIL;
    }
    memcpy(&raw[1], (const uint8_t *)attr + sizeof(uint32_t),
           offsetof(st_adjustment_attr, FlashImageOffset) - sizeof(uint32_t));

    flash_cmd_from_lut(flash_xspic_nor_lut[flash_lut_select(ios, dtr, ERASE_SECTOR_STR1)], &cmd_erase);
    flash_cmd_from_lut(flash_xspic_nor_lut[flash_lut_select(ios, dtr, PAGE_PROGRAM_STR1)], &cmd_prog);

    LOG_INFO(LOG_MOD_XSPI, "Rewriting flash attributes to FAST (%u MHz, jedec=0x%06X)\n",
             fast->max_freq, jedec_id);

    if (xspic_stig_cmd_erase(ctx->xspi_instance, &cmd_erase, 0) != XSPI_DRIVER_OK) {
        return FLASH_DRIVER_ERROR_ERASE_FAILED;
    }
    if (xspic_wait_for_engine_idle(ctx->xspi_instance) != XSPI_DRIVER_OK) {
        return FLASH_DRIVER_ERROR_BUSY;
    }
    if (xspic_stig_cmd_write_data(ctx->xspi_instance, &cmd_prog, sizeof(uint32_t),
                                  &raw[1], sizeof(raw) - sizeof(uint32_t)) != XSPI_DRIVER_OK) {
        return FLASH_DRIVER_ERROR_FAIL;
    }
    if (xspic_stig_cmd_write_data(ctx->xspi_instance, &cmd_prog, 0, &raw[0], sizeof(uint32_t)) != XSPI_DRIVER_OK) {
        return FLASH_DRIVER_ERROR_FAIL;
    }

    return xspic_wait_for_engine_idle(ctx->xspi_instance) == XSPI_DRIVER_OK ? FLASH_DRIVER_OK
                                                                          : FLASH_DRIVER_ERROR_BUSY;
}

#endif /* CONFIG_MODULE_FLASH_ATTRIB_DB_ENABLED */

static flash_status_en flash_apply_nand_xspi_frequency(uint32_t instance_id, uint32_t jedec_id, const geometry_t *geo)
{
    uint32_t requested_frequency = XSPI_PLL_FREQ_VALUE;
    uint32_t configured_xspi_frequency = 0;
    uint32_t cpu_clk_freq = 0;
    xspi_status_en xspi_status;

    if (geo == NULL) {
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }

    if (clk_get_rate(CPU_CLK, &cpu_clk_freq) == XSPI_DRIVER_OK && (cpu_clk_freq == XSPIC_INPUT_CLK_PLL_OFF)) {
        LOG_DEBUG(LOG_MOD_XSPI,
                  "XSPI%u NAND JEDEC=0x%06X: PLL OFF, retaining init XSPI clock\n",
                  instance_id,
                  jedec_id);
        return FLASH_DRIVER_OK;
    }

    if (geo->xspi_pll_freq != 0U) {
        requested_frequency = geo->xspi_pll_freq;
    }

    xspi_status = clk_set_rate(XSPI_RUNTIME_CLK_ID, requested_frequency, &configured_xspi_frequency);
    if (xspi_status != XSPI_DRIVER_OK) {
        LOG_WARNING(LOG_MOD_XSPI,
                    "XSPI%u NAND JEDEC=0x%06X: clk_set_rate request=%u Hz failed, keeping current clock\n",
                    instance_id,
                    jedec_id,
                    requested_frequency);
        return FLASH_DRIVER_OK;
    }

    LOG_DEBUG(LOG_MOD_XSPI,
              "XSPI%u NAND JEDEC=0x%06X: frequency request=%u Hz actual=%u Hz\n",
              instance_id,
              jedec_id,
              requested_frequency,
              configured_xspi_frequency);

    return FLASH_DRIVER_OK;
}

static flash_status_en flash_apply_attribute(uint32_t instance_id, uint8_t bank_sel)
{
    flash_ctx_t *ctx = NULL;
    st_adjustment_attr attr;
    const st_phy_parameters *selected_phy_params = NULL;
    bool attr_from_flash = false;
    bool pll_off = false;
    uint32_t cpu_clk_freq = 0;
    uint32_t requested_frequency = 0;
    uint32_t xspi_core_clk_freq = 0;
    uint32_t configured_xspi_frequency = 0;
    uint32_t jedec_id = 0;
    uint8_t jedec_mfg = 0;
    const char *attr_source = "flash";
    xspi_status_en xspi_status;

    if (flash_get_device_ctx(instance_id, NULL, &ctx) != FLASH_DRIVER_OK) {
        return FLASH_DRIVER_ERROR_NOT_INITIALIZED;
    }

    /* Flash attributes at offset 0 and QE/dummy overrides are NOR-specific. */
    if (ctx->device_type == SPI_NAND) {
        return FLASH_DRIVER_OK;
    }

    if (clk_get_rate(CPU_CLK, &cpu_clk_freq) == XSPI_DRIVER_OK) {
        pll_off = (cpu_clk_freq == XSPIC_INPUT_CLK_PLL_OFF);
    }

    if (flash_read_jedec_id(instance_id, bank_sel, &jedec_id) == FLASH_DRIVER_OK) {
        jedec_mfg = (uint8_t)(jedec_id & 0xFFU);
    } else {
        LOG_ERROR(LOG_MOD_XSPI, "XSPI JEDEC read failed, using fallback frequency policy\n");
    }

    if (flash_read_attributes(instance_id, &attr, &attr_from_flash) != FLASH_DRIVER_OK || !attr_from_flash) {
        soc_set_default_flash_attributes(&attr, jedec_mfg);
        attr_source = "fw-default";
        attr_from_flash = false;
    } else {
        attr_source = "flash-attr";
#if CONFIG_MODULE_FLASH_ATTRIB_DB_ENABLED
        if (!pll_off) {
            bool upgraded = false;
            flash_status_en upgrade_sts = flash_upgrade_attributes(ctx, jedec_id, &attr, &upgraded);

            if (upgrade_sts != FLASH_DRIVER_OK) {
                LOG_ERROR(LOG_MOD_XSPI, "Flash attribute rewrite failed, sts=%d\n", upgrade_sts);
            }
            if (upgraded) {
                attr_source = "flash-attr-fast";
            }
        }
#endif
    }

    ctx->flash_attr = attr;
    ctx->flash_attr_valid = true;

    requested_frequency = pll_off ? attr.Pll_Off_Max_QSPI_Frequency_in_MHz : attr.Pll_On_Max_QSPI_Frequency_in_MHz;
    if (requested_frequency == 0) {
        requested_frequency = pll_off ? FLASH_ATTR_FALLBACK_PLL_OFF_MHZ : 75U;
        attr_source = "fw-fallback";
    }

    if (clk_get_rate(XSPI_RUNTIME_CLK_ID, &xspi_core_clk_freq) != XSPI_DRIVER_OK) {
        xspi_core_clk_freq = 0;
    }

    configured_xspi_frequency = xspi_core_clk_freq;
    xspi_status = clk_set_rate(XSPI_RUNTIME_CLK_ID, requested_frequency * 1000000U, &configured_xspi_frequency);
    if (xspi_status != XSPI_DRIVER_OK) {
        LOG_WARNING(LOG_MOD_XSPI,
                    "XSPI clk_set_rate request=%u MHz failed, keeping current clock\n",
                    requested_frequency);
        configured_xspi_frequency = xspi_core_clk_freq;
    }

    LOG_DEBUG(LOG_MOD_XSPI,
             "XSPI attr_source=%s pll_off=%u req=%u MHz actual=%u MHz (jedec=0x%06X)\n",
             attr_source,
             pll_off ? 1U : 0U,
             requested_frequency,
             configured_xspi_frequency / 1000000U,
             jedec_id);

    if (pll_off && attr.Pll_Off_PHY_Parameters_valid) {
        selected_phy_params = &attr.PLL_Off_Phy_parameters;
    } else if ((!pll_off) && attr.Pll_On_PHY_Parameters_valid) {
        selected_phy_params = &attr.PLL_On_Phy_parameters;
    }

    if ((xspi_status = xspic_phy_init_overwrite(instance_id, selected_phy_params)) != XSPI_DRIVER_OK) {
        return FLASH_DRIVER_ERROR_FAIL;
    }

    return FLASH_DRIVER_OK;
}

/**
 * \brief Initialize a flash instance and detect the connected device.
 * \param instance Flash instance identifier
 * \param bank_sel Chip-select or bank-select value
 * \param flash_type Flash type to initialize
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_init(flash_instance_en instance, uint8_t bank_sel, flash_type_en flash_type)
{
    int32_t ret_sts = FLASH_DRIVER_OK;
    flash_device_t *device = get_flash_device(instance);
    flash_ctx_t *ctx = NULL;

    if ((device == NULL) || (device->ctx == NULL)) {
        return FLASH_DRIVER_ERROR_NOT_INITIALIZED;
    }

    ctx = (flash_ctx_t *)device->ctx;
    if (ctx->initialized == 1U)
        return ret_sts;

    if (xspi_flash_lock_sem == NULL) {
        xspi_flash_lock_sem = xSemaphoreCreateMutex();
    }
    if (NULL == xspi_flash_lock_sem)
        return FLASH_DRIVER_ERROR_NOT_INITIALIZED;

    /* Initialize XSPI device */
    if((ret_sts = xspic_init(instance, bank_sel, flash_type)) != XSPI_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "xspic_init failed, sts=%d\n", ret_sts);
        return ret_sts;
    }

    ctx->flash_type = flash_type;
    ctx->device_type = (flash_type == SPI_NAND) ? PROFILE_NAND : PROFILE_1;

    ret_sts = flash_apply_attribute(instance, bank_sel);
    if (ret_sts != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "flash_apply_attribute failed, sts=%d\n", ret_sts);
        return ret_sts;
    }

    if (flash_assign_device(instance, bank_sel) != FLASH_DRIVER_OK)
        return FLASH_DRIVER_ERROR_NO_FLASH;

    ctx = device->ctx;
    ctx->initialized = 1;
    ctx->busy = 0U;
    ctx->bank_sel = bank_sel;
    ctx->xspi_instance = instance;

    /* Auto-detect NAND geometry from JEDEC ID at runtime */
    if (flash_type == SPI_NAND) {
        geometry_t detected_geo;
        if (nand_geometry_lookup(device->device_id, &detected_geo)) {
            LOG_DEBUG(LOG_MOD_FLASH, "NAND JEDEC=0x%06X: page=%u block=%u oob=%u xspi_pll=%uHz\n",
                     device->device_id, detected_geo.page_size,
                     detected_geo.block_size, detected_geo.oob_size, detected_geo.xspi_pll_freq);
            ctx->geo = detected_geo;
        } else {
            LOG_WARNING(LOG_MOD_FLASH, "NAND JEDEC=0x%06X not in table, using default (page=%u block=%u xspi_pll=%uHz)\n",
                     device->device_id, ctx->geo.page_size, ctx->geo.block_size, ctx->geo.xspi_pll_freq);
        }

        ret_sts = flash_apply_nand_xspi_frequency(instance, device->device_id, &ctx->geo);
        if (ret_sts != FLASH_DRIVER_OK) {
            LOG_ERROR(LOG_MOD_FLASH, "Failed to apply NAND XSPI frequency, sts=%d\n", ret_sts);
            return ret_sts;
        }
    }

    ret_sts = flash_set_bus_mode(instance, ctx->default_io, ctx->default_dtr);
    if (ret_sts != FLASH_DRIVER_OK)
        return ret_sts;

    /* Enable NAND Randomizer */
    if (flash_type == SPI_NAND && ctx->nand_rand.enabled) {
        uint32_t rnd_ret = ctx->nand_rand.randomizer_init(ctx->geo.block_size, ctx->geo.page_size, ctx->geo.oob_size);
        if (rnd_ret <= 0) {
            LOG_ERROR(LOG_MOD_FLASH, "Failed to initialize NAND randomizer\n");
            return FLASH_DRIVER_ERROR_NOT_INITIALIZED;
        }
    }

    if (flash_type == SPI_NAND) {
        ret_sts = nand_prepare_page_buffer(ctx, ctx->geo.page_size + ctx->geo.oob_size);
        if (ret_sts != FLASH_DRIVER_OK) {
            return ret_sts;
        }
    }

    return ret_sts;
}

/**
 * \brief Configure I/O bus width and data transfer rate for flash operations.
 * \param instance_id Flash/XSPI Instance ID
 * \param width I/O bus width configuration
 * \param rate Data transfer rate configuration
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_set_bus_mode(uint32_t instance_id, flash_ios_en width, flash_data_rate_en rate)
{
    flash_ctx_t *ctx = NULL;
    flash_status_en status = flash_get_device_ctx(instance_id, NULL, &ctx);

    if (status != FLASH_DRIVER_OK) {
        return status;
    }

    return xspic_stig_cmd_set_ios(ctx->xspi_instance, width, rate);
}

/**
 * \brief Read data from flash memory.
 * \param instance_id Flash/XSPI Instance ID
 * \param addr Flash memory address to read from
 * \param buf Pointer to buffer to store read data
 * \param len Number of bytes to read
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_read(uint32_t instance_id, uint32_t addr, void *buf, size_t len)
{
    flash_ctx_t *ctx = NULL;
    flash_status_en status = flash_get_device_ctx(instance_id, NULL, &ctx);

    if ((status != FLASH_DRIVER_OK) || (buf == NULL)) {
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }

    status = flash_acquire_lock(ctx);
    if (status != FLASH_DRIVER_OK) {
        return status;
    }

    xspic_direct_read(ctx->xspi_instance, addr, len, buf);

    flash_release_lock(ctx);
    return FLASH_DRIVER_OK;
}

/**
 * \brief Write data to flash memory.
 * \param instance_id Flash/XSPI Instance ID
 * \param addr Flash memory address to write to
 * \param data Pointer to data buffer to write
 * \param len Number of bytes to write
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_write(uint32_t instance_id, uint32_t addr, const void *data, size_t len)
{
    flash_ctx_t *ctx = NULL;
    flash_status_en status = flash_get_device_ctx(instance_id, NULL, &ctx);
    int32_t ret_sts;

    if ((status != FLASH_DRIVER_OK) || (data == NULL) || (len == 0U)) {
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }

    status = flash_acquire_lock(ctx);
    if (status != FLASH_DRIVER_OK) {
        return status;
    }

    if (ctx->work_mode == DIRECT) {
        xspic_direct_write(ctx->xspi_instance, addr, len, data);
    } else if (ctx->work_mode == STIG) {
        enum io_lines ios = xspi_get_io_mode(ctx->xspi_instance);
        enum data_rate dtr = xspi_get_data_rate(ctx->xspi_instance);
        int32_t write_index = flash_lut_select(ios, dtr, PAGE_PROGRAM_STR1);
        const uint32_t *wr = flash_xspic_nor_lut[write_index];
        xspi_cmd_cfg_t cmd = {
            .stig_cmd    = wr[0],
            .cmd_mode    = wr[1],
            .addr_mode   = wr[2],
            .data_mode   = wr[3],
            .addr_bytes  = wr[4],
            .dummy_count = wr[5]
        };
        uint32_t bytes_written = 0;

        while (bytes_written < len) {
            uint32_t chunk_size = (len - bytes_written > 256U) ? 256U : (uint32_t)(len - bytes_written);

            ret_sts = xspic_stig_cmd_write_data(ctx->xspi_instance,
                                                &cmd,
                                                addr + bytes_written,
                                                (uint8_t *)data + bytes_written,
                                                chunk_size);
            if (ret_sts != XSPI_DRIVER_OK) {
                LOG_ERROR(LOG_MOD_FLASH, "xspic_stig_cmd_write_data failed, sts=%d\n", ret_sts);
                flash_release_lock(ctx);
                return ret_sts;
            }
            bytes_written += chunk_size;
        }

        ret_sts = xspic_wait_for_engine_idle(ctx->xspi_instance);
        if (ret_sts != XSPI_DRIVER_OK) {
            LOG_ERROR(LOG_MOD_FLASH, "xspic_wait_for_engine_idle failed, sts=%d\n", ret_sts);
            flash_release_lock(ctx);
            return FLASH_DRIVER_ERROR_FAIL;
        }
    } else {
        LOG_ERROR(LOG_MOD_FLASH, "Unsupported work mode %d\n", ctx->work_mode);
        flash_release_lock(ctx);
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }

    flash_release_lock(ctx);
    return FLASH_DRIVER_OK;
}

/**
 * \brief Erase one flash sector.
 * \param instance_id Flash/XSPI Instance ID
 * \param addr Flash memory address within the sector to erase
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_erase(uint32_t instance_id, uint32_t addr, uint32_t len)
{
    flash_ctx_t *ctx = NULL;
    flash_status_en status = flash_get_device_ctx(instance_id, NULL, &ctx);
    uint32_t current_addr = addr;
    int32_t remaining = len;
    flash_status_en rc = FLASH_DRIVER_OK;

    if ((status != FLASH_DRIVER_OK) || (len == 0U)) {
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }

    status = flash_acquire_lock(ctx);
    if (status != FLASH_DRIVER_OK) {
        return status;
    }

    LOG_DEBUG(LOG_MOD_FLASH, "flash_erase: addr=0x%X, len=0x%X\n", addr, len);
    while (remaining > 0) {
        xspi_cmd_cfg_t cmd_erase = {};
        uint32_t erase_size;
        int32_t write_index;
        enum io_lines ios = xspi_get_io_mode(ctx->xspi_instance);
        enum data_rate dtr = xspi_get_data_rate(ctx->xspi_instance);

        if ((current_addr % 0x10000U == 0U) && (remaining >= 0x10000)) {
            write_index = flash_lut_select(ios, dtr, ERASE_BLOCK_64K_STR1);
            erase_size = 0x10000U;
        } else if ((current_addr % 0x8000U == 0U) && (remaining >= 0x8000)) {
            write_index = flash_lut_select(ios, dtr, ERASE_BLOCK_32K_STR1);
            erase_size = 0x8000U;
        } else {
            write_index = flash_lut_select(ios, dtr, ERASE_SECTOR_STR1);
            erase_size = 0x1000U;
        }

        const uint32_t *wr = flash_xspic_nor_lut[write_index];
        cmd_erase.stig_cmd = wr[0];
        cmd_erase.cmd_mode = wr[1];
        cmd_erase.addr_mode = wr[2];
        cmd_erase.data_mode = wr[3];
        cmd_erase.addr_bytes = wr[4];
        cmd_erase.dummy_count = wr[5];

        if (xspic_stig_cmd_erase(ctx->xspi_instance, &cmd_erase, current_addr) != XSPI_DRIVER_OK) {
            rc = FLASH_DRIVER_ERROR_ERASE_FAILED;
            goto cleanup;
        }

        current_addr += erase_size;
        remaining -= (int32_t)erase_size;
    }

    if (xspic_wait_for_engine_idle(ctx->xspi_instance) != XSPI_DRIVER_OK) {
        rc = FLASH_DRIVER_ERROR_BUSY;
        goto cleanup;
    }

cleanup:
    flash_release_lock(ctx);
    return rc;
}

/**
 * \brief Configure XSPI controller for direct memory access mode.
 * \param instance_id Flash/XSPI Instance ID
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_configure_direct_mode(uint32_t instance_id)
{
    flash_device_t *device = NULL;
    flash_ctx_t *ctx = NULL;
    flash_status_en status = flash_get_device_ctx(instance_id, &device, &ctx);
    int32_t ret_sts = FLASH_DRIVER_OK;
    enum io_lines ios;
    enum io_lines read_io;
    enum data_rate dtr;
    xspi_status_seq_params_t seq_cfg;
    int read_index;
    int write_index;
    bool support_4bit = false;
    xspi_cmd_cfg_t stat_cfg = {
        .stig_cmd = NOR_OP_RDSR,
        .cmd_mode = STR1,
        .addr_mode = 0,
        .data_mode = STR1,
        .addr_bytes = 0,
        .dummy_count = 0
    };

    if (status != FLASH_DRIVER_OK) {
        return status;
    }

    ios = xspi_get_io_mode(ctx->xspi_instance);
    dtr = xspi_get_data_rate(ctx->xspi_instance);
    support_4bit = ctx->flash_attr_valid && ctx->flash_attr.Support_4_bit;

    read_io = support_4bit ? IO4 : ios;

    switch (device->device_id) {
        case 0x1880EF:
        case 0x1860C8:
        case 0x1A5B9D:
            break;
        default:
            ios = IO1;
            dtr = SDR;
            flash_set_bus_mode(ctx->xspi_instance, ios, dtr);
            ctx->addr = BYTE_3;
            break;
    }

    flash_configure_byte_addressing(instance_id);

    if (ctx->addr == BYTE_3) {
        read_index = flash_lut_select(read_io, dtr, READ_DATA_STR1);
        write_index = flash_lut_select(ios, dtr, PAGE_PROGRAM_STR1);
    } else {
        read_index = flash_lut_select(read_io, dtr, READ_DATA_4B_STR1);
        write_index = flash_lut_select(ios, dtr, PAGE_PROGRAM_4B_STR1);
    }

    status = xspic_config_quad_enable(ctx->xspi_instance, &ctx->flash_attr);
    if (status != FLASH_DRIVER_OK) {
        return status;
    }

    const uint32_t *rd = flash_xspic_nor_lut[read_index];
    const uint32_t *wr = flash_xspic_nor_lut[write_index];

    xspi_cmd_cfg_t read_cfg = {
        .stig_cmd = rd[0],
        .cmd_mode = rd[1],
        .addr_mode = rd[2],
        .data_mode = rd[3],
        .addr_bytes = rd[4],
        .dummy_count = rd[5]
    };

    xspi_cmd_cfg_t write_cfg = {
        .stig_cmd = wr[0],
        .cmd_mode = wr[1],
        .addr_mode = wr[2],
        .data_mode = wr[3],
        .addr_bytes = wr[4]
    };

    read_cfg.dummy_count = support_4bit ? (uint8_t)ctx->flash_attr.QuadRead_Num_Dummy_Cycles : read_cfg.dummy_count;
    xspic_direct_wel_cfg(ctx->xspi_instance);
    xspic_direct_get_default_stat_cfg(ctx->xspi_instance, &seq_cfg);
    xspic_direct_set_stat_cfg(ctx->xspi_instance, &stat_cfg, &seq_cfg);
    xspic_direct_read_cfg(ctx->xspi_instance, &read_cfg);
    xspic_direct_prog_PP_cfg(ctx->xspi_instance, &write_cfg);
    ret_sts = xspic_init_direct(ctx->xspi_instance);
    if (ret_sts != XSPI_DRIVER_OK) {
        return ret_sts;
    }

    return ret_sts;
}

/**
 * \brief Read flash status register.
 * \param instance_id Flash/XSPI Instance ID
 * \param status Pointer to receive status register value
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_read_status(uint32_t instance_id, uint32_t *status)
{
    return FLASH_DRIVER_ERROR_UNSUPPORTED;
}

/**
 * \brief Enable write operations on flash device.
 * \param instance_id Flash/XSPI Instance ID
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_write_enable(uint32_t instance_id)
{
    return FLASH_DRIVER_ERROR_UNSUPPORTED;
}

/**
 * \brief Enter execute-in-place mode for a flash instance.
 * \param instance_id Flash/XSPI Instance ID
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_enter_xip(uint32_t instance_id)
{
    flash_ctx_t *ctx = NULL;
    flash_status_en status = flash_get_device_ctx(instance_id, NULL, &ctx);

    if (status != FLASH_DRIVER_OK) {
        return status;
    }

    status = flash_acquire_lock(ctx);
    if (status != FLASH_DRIVER_OK) {
        return status;
    }

    if (xspic_direct_enter_xip(ctx->xspi_instance) != XSPI_DRIVER_OK) {
        flash_release_lock(ctx);
        return FLASH_DRIVER_ERROR_FAIL;
    }
    return FLASH_DRIVER_OK;
}

/**
 * \brief Exit execute-in-place mode for a flash instance.
 * \param instance_id Flash/XSPI Instance ID
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_exit_xip(uint32_t instance_id)
{
    flash_ctx_t *ctx = NULL;
    flash_status_en status = flash_get_device_ctx(instance_id, NULL, &ctx);

    if (status != FLASH_DRIVER_OK) {
        return status;
    }

    if (xspic_direct_exit_xip(ctx->xspi_instance) != XSPI_DRIVER_OK) {
        flash_release_lock(ctx);
        return FLASH_DRIVER_ERROR_FAIL;
    }

    flash_release_lock(ctx);
    return FLASH_DRIVER_OK;
}

/**
 * \brief Erase the first 64 KB block of a NOR flash device.
 * \param instance_id Flash/XSPI Instance ID
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_erase_block(uint32_t instance_id)
{
    flash_device_t *device = get_flash_device(instance_id);
    xspi_cmd_cfg_t cmd_erase = {};
    flash_ctx_t *ctx = NULL;
    int32_t write_index;

    if ((device == NULL) || (device->ctx == NULL)) {
        LOG_ERROR(LOG_MOD_FLASH, "Invalid hardware instance %u\n", instance_id);
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }

    ctx = (flash_ctx_t *)device->ctx;
    if (xspic_engine_busy(ctx->xspi_instance)) {
        return FLASH_DRIVER_ERROR_BUSY;
    }
    enum io_lines ios = xspi_get_io_mode(ctx->xspi_instance);
    enum data_rate dtr = xspi_get_data_rate(ctx->xspi_instance);

    write_index = flash_lut_select(ios, dtr, ERASE_BLOCK_64K_STR1);

    const uint32_t *wr = flash_xspic_nor_lut[write_index];
    cmd_erase.stig_cmd   = wr[0];
    cmd_erase.cmd_mode   = wr[1];
    cmd_erase.addr_mode  = wr[2];
    cmd_erase.data_mode  = wr[3];
    cmd_erase.addr_bytes = wr[4];
    cmd_erase.dummy_count = wr[5];

    if(xspic_stig_cmd_erase(ctx->xspi_instance, &cmd_erase, 0) == XSPI_DRIVER_OK) {
        if(xspic_wait_for_engine_idle(ctx->xspi_instance) != XSPI_DRIVER_OK)
            return FLASH_DRIVER_ERROR_BUSY;
    }
    return FLASH_DRIVER_OK;
}

/**
 * \brief Read the NAND status register.
 * \param instance NAND flash instance identifier
 * \return uint32_t Low byte of the NAND status register.
 */
static inline uint32_t nand_read_status(uint32_t instance)
{
    uint32_t status = 0;
    xspi_cmd_cfg_t cmd_get_feat;

    NAND_CMD_FROM_LUT(&cmd_get_feat, NAND_GET_FEATURE);
    xspic_stig_cmd_read(instance, &cmd_get_feat, 0xC0, 1, &status);

    return (status & 0xFFU);
}

/**
 * \brief Wait until NAND becomes ready and return its status byte.
 * \param instance NAND flash instance identifier
 * \param out_status Pointer to receive the final status value
 * \return flash_status_en Status code indicating success or timeout.
 */
static flash_status_en nand_wait_ready_and_get_status(uint32_t instance,
                                                      uint8_t *out_status)
{
    uint32_t timeout = 1000000;

    while (timeout--) {
        uint8_t status = nand_read_status(instance);
        if (!(status & NAND_STATUS_OIP)) {
            *out_status = status;
            return FLASH_DRIVER_OK;
        }
    }
    return FLASH_DRIVER_ERROR_TIMEOUT;
}

/**
 * \brief Check the NAND ECC status bits after a read operation.
 * \param status NAND status register value
 * \return flash_status_en Status code indicating success or ECC failure.
 */
static flash_status_en nand_check_ecc(uint32_t status)
{
    uint8_t ecc = (status >> 4) & 0x03;

    if (ecc == NAND_STATUS_ECC_ERR) {
        LOG_ERROR(LOG_MOD_FLASH,
                  "NAND uncorrectable ECC error (status=0x%02X)\n",
                  status);
        return FLASH_DRIVER_ERROR_FAIL;
    }
    return FLASH_DRIVER_OK;
}

/**
 * \brief Check whether a NAND block is marked as bad.
 * \param instance NAND flash instance identifier
 * \param block_id Block index to inspect
 * \return bool True if the block is bad or cannot be verified, otherwise false.
 */
bool flash_is_bad_block(uint32_t instance, uint32_t block_id)
{
    flash_ctx_t *ctx = NULL;
    geometry_t *geo = NULL;
    uint32_t marker = 0;
    uint8_t nand_status = 0;
    /* Row Address for the first page of the block */
    uint32_t page_addr;
    xspi_cmd_cfg_t cmd_load;
    xspi_cmd_cfg_t cmd_read;

    if (flash_get_device_ctx(instance, NULL, &ctx) != FLASH_DRIVER_OK) {
        return true;
    }

    geo = &ctx->geo;
    page_addr = block_id * geo->pages_per_block;

    /* 1. Load Page 0 of the block into NAND Cache */
    NAND_CMD_FROM_LUT(&cmd_load, NAND_PAGE_READ_TO_CACHE);
    NAND_CMD_FROM_LUT(&cmd_read, NAND_CACHE_READ_STR1);
    /* Check page 0 */
    xspic_stig_cmd_write(instance, &cmd_load, page_addr, 0, NULL);
    if (nand_wait_ready_and_get_status(instance, &nand_status) != FLASH_DRIVER_OK) {
        return true;
    }

    /* Treat ECC error as bad block during marker check. */
    if (nand_check_ecc(nand_status) != FLASH_DRIVER_OK) {
        LOG_INFO(LOG_MOD_FLASH, "Block %u: Page 0 ECC error\n", block_id);
        return true;
    }
    flash_nop_delay(100);
    xspic_stig_cmd_read(instance, &cmd_read, geo->page_size, 1, &marker);
    if (((uint8_t)marker) != 0xFF) {
        LOG_INFO(LOG_MOD_FLASH, "Bad Block at ID %d (Page 0 marker: 0x%02X)\n",
                 block_id, (uint8_t)marker);
        return true;
    }

    /* Check page 1 (second page in block) */
    xspic_stig_cmd_write(instance, &cmd_load, page_addr + 1U, 0, NULL);
    if (nand_wait_ready_and_get_status(instance, &nand_status) != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "NAND wait ready timeout\n");
        return true;
    }

    /* Treat ECC error as bad block during marker check. */
    if (nand_check_ecc(nand_status) != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "Block %u: Page 1 ECC error\n", block_id);
        return true;
    }
    flash_nop_delay(100);
    xspic_stig_cmd_read(instance, &cmd_read, geo->page_size, 1, &marker);
    if (((uint8_t)marker) != 0xFF) {
        LOG_INFO(LOG_MOD_FLASH, "Bad Block at ID %d (Page 1 marker: 0x%02X)\n", block_id, (uint8_t)marker);
        return true;
    }

    return false;
}

/**
 * \brief Read data from SPI NAND flash using page-cache transfers.
 * \param instance_id Flash/XSPI Instance ID
 * \param addr Byte address to read from
 * \param buf Pointer to the destination buffer
 * \param len Number of bytes to read
 * \return flash_status_en Status code indicating success or the reason for failure.
 * \details This function skips bad blocks during read operations and validates
 *          partition boundaries to ensure reads do not exceed available space.
 */
flash_status_en flash_nand_read(uint32_t instance_id, uint32_t addr, void *buf, size_t len)
{
    flash_device_t *device = get_flash_device(instance_id);
    flash_ctx_t *ctx = NULL;
    geometry_t *geo = NULL;
    flash_status_en status = FLASH_DRIVER_OK;
    uint8_t nand_status = 0;

    /* Basic validation */
    if (!device || !device->ctx) {
        LOG_ERROR(LOG_MOD_FLASH,
                  "flash_nand_read: invalid hardware instance=%u device=%p ctx=%p\n",
                  instance_id, device, device ? device->ctx : NULL);
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }

    ctx = device->ctx;
    geo = &ctx->geo;

    /* Debug geometry - prints once per read call */
    LOG_DEBUG(LOG_MOD_FLASH, "Geo: PS=%u OOB=%u PPB=%u BS=%u | Read Addr=0x%X Len=%u\n",
              geo->page_size, geo->oob_size, geo->pages_per_block, geo->block_size, addr, len);

    status = nand_prepare_page_buffer(ctx, geo->page_size + geo->oob_size);
    if (status != FLASH_DRIVER_OK) {
        return status;
    }

    /* PATH B: SPI NAND - Handle Paged Protocol */
    uint8_t *p_buf = (uint8_t *)buf;
    uint32_t logical_remaining = len;
    uint32_t physical_addr = addr;
    LOG_DEBUG(LOG_MOD_FLASH, "NAND Read: Addr=0x%X, Len=%u\n", physical_addr, len);
    while (logical_remaining > 0) {
        xspi_cmd_cfg_t cmd_load;
        xspi_cmd_cfg_t cmd_read;
        uint32_t block_id = physical_addr / geo->block_size;       

        uint32_t page_in_block = (physical_addr % geo->block_size) / geo->page_size;
        int32_t col_addr = physical_addr % geo->page_size;
        
        /* Skip bad blocks before attempting to read */
        uint32_t max_block_check_iterations = 1024;
        uint32_t block_check_count = 0;
        
        while (flash_is_bad_block(instance_id, block_id) && 
               block_check_count < max_block_check_iterations) {
            LOG_INFO(LOG_MOD_FLASH, 
                     "Bad block detected at block ID %u, skipping to next block\n", 
                     block_id);
            block_id++;
            page_in_block = 0;
            col_addr = 0;
            block_check_count++;
        }
        
        /* Check if we exceeded max iterations (indicates too many bad blocks) */
        if (block_check_count >= max_block_check_iterations) {
            LOG_ERROR(LOG_MOD_FLASH, 
                      "Too many consecutive bad blocks, read failed\n");
            return FLASH_DRIVER_ERROR_FAIL;
        }
        
        /* Update physical address to skip over bad blocks */
        physical_addr = block_id * geo->block_size + page_in_block * geo->page_size + col_addr;
        
        /* Validate physical address is within reasonable bounds */
        /* Sanity check: page address should be reasonable relative to current partition reads */
        /* If we've skipped too many blocks, it likely indicates a problem */
        if (block_check_count > 0 && physical_addr < addr) {
            /* Physical address should not decrease after skipping bad blocks */
            LOG_ERROR(LOG_MOD_FLASH, 
                      "Invalid physical address after bad block skip: 0x%X (original: 0x%X)\n", 
                      physical_addr, addr);
            return FLASH_DRIVER_ERROR_FAIL;
        }
        
        /* Ensure we have enough space for at least one page read */
        if ((physical_addr + geo->page_size) > ((uint32_t)-1)) {
            LOG_ERROR(LOG_MOD_FLASH, 
                      "Physical address 0x%X exceeds addressable space\n", 
                      physical_addr);
            return FLASH_DRIVER_ERROR_FAIL;
        }
        
        /* Log when significant bad block skipping occurs */
        if (block_check_count > 1) {
            LOG_INFO(LOG_MOD_FLASH, 
                     "Skipped %u bad blocks, continuing read from block %u\n", 
                     block_check_count, block_id);
        }
        
        /* Only calculate page_addr after physical_addr validation passes */
        uint32_t page_addr = (block_id * geo->pages_per_block) + page_in_block;
        uint32_t seed = page_addr * geo->page_size;
        uint32_t chunk = geo->page_size - col_addr;
        if (chunk > logical_remaining)
            chunk = logical_remaining;

        /* NAND read sequence */
        /* Send Command 0x13 (Page Read to Cache) */
        NAND_CMD_FROM_LUT(&cmd_load, NAND_PAGE_READ_TO_CACHE);
        xspic_stig_cmd_write(ctx->xspi_instance, &cmd_load, page_addr, 0, NULL);

        flash_nop_delay(100);

        /* Wait for Hardware OIP (Busy) and check ECC */
        if (nand_wait_ready_and_get_status(ctx->xspi_instance, &nand_status) != FLASH_DRIVER_OK) {
            LOG_ERROR(LOG_MOD_FLASH, 
                      "NAND wait ready failed at block %u page %u\n", 
                      block_id, page_in_block);
            status = FLASH_DRIVER_ERROR_FAIL;
            break;
        }

        if (nand_check_ecc(nand_status) != FLASH_DRIVER_OK) {
            LOG_ERROR(LOG_MOD_FLASH, 
                      "NAND ECC error at block %u page %u, marking as bad block\n", 
                      block_id, page_in_block);
            status = FLASH_DRIVER_ERROR_FAIL;
            break;
        }

        /* Send Command 0x03 (Read from Cache to RAM) */
        NAND_CMD_FROM_LUT(&cmd_read, NAND_CACHE_READ_STR1);
        taskENTER_CRITICAL();
        xspic_stig_cmd_read(ctx->xspi_instance, &cmd_read, 0, geo->page_size, (uint32_t *)ctx->temp_buf);
        taskEXIT_CRITICAL();
        LOG_DEBUG(LOG_MOD_FLASH, "NAND Read: Addr=0x%X, Block=%u, Page=%u, Col=0x%X, Len=%u logical_remaining %u\n",
                  physical_addr, block_id, page_in_block, col_addr, chunk, logical_remaining);
        if (ctx->nand_rand.enabled && is_nand_block_randomized(seed, get_nand_skip_blks())) {
            ctx->nand_rand.randomize_page(seed, ctx->temp_buf, NULL, ctx->temp_buf, NULL);
        }
        memcpy(p_buf, ctx->temp_buf + col_addr, chunk);
        p_buf             += chunk;
        physical_addr     += chunk;
        logical_remaining -= chunk;
    }

    return status;
}

/**
 * \brief Check whether the last NAND erase operation reported failure.
 * \param status NAND status register value
 * \return flash_status_en Status code indicating success or erase failure.
 */
static flash_status_en nand_check_erase_fail(uint8_t status)
{
    if (status & NAND_STATUS_E_FAIL) {
        LOG_ERROR(LOG_MOD_FLASH,
                  "NAND erase failed (status=0x%02X)\n",
                  status);
        return FLASH_DRIVER_ERROR_FAIL;
    }
    return FLASH_DRIVER_OK;
}

/**
 * \brief Check whether the last NAND program operation reported failure.
 * \param status           NAND status register value
 * \return flash_status_en Status code indicating success or program failure.
 */
static flash_status_en nand_check_program_fail(uint8_t status)
{
    if (status & NAND_STATUS_P_FAIL) {
        LOG_ERROR(LOG_MOD_FLASH,
                  "NAND program failed (status=0x%02X)\n",
                  status);
        return FLASH_DRIVER_ERROR_FAIL;
    }
    return FLASH_DRIVER_OK;
}

/**
 * \brief Check whether the NAND write-enable latch is set.
 * \param status           NAND status register value
 * \return flash_status_en Status code indicating success or missing WEL.
 */
static flash_status_en nand_check_wel(uint8_t status)
{
    if (!(status & NAND_STATUS_WEL)) {
        LOG_ERROR(LOG_MOD_FLASH,
                  "NAND WEL not set (status=0x%02X)\n",
                  status);
        return FLASH_DRIVER_ERROR_FAIL;
    }
    return FLASH_DRIVER_OK;
}

/**
 * \brief Issue NAND write-enable and verify the latch status.
 * \param instance         NAND flash instance identifier
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
static flash_status_en nand_set_wel(uint32_t instance)
{
    xspi_cmd_cfg_t cmd;

    NAND_CMD_FROM_LUT(&cmd, NAND_WRITE_ENABLE);
    if (xspic_stig_cmd_write(instance, &cmd, 0, 0, NULL) != XSPI_DRIVER_OK) {
        return FLASH_DRIVER_ERROR_FAIL;
    }

    return nand_check_wel(nand_read_status(instance));
}

/**
 * \brief Erase one or more NAND blocks starting at a given block index.
 * \param instance         NAND flash instance identifier
 * \param start_block      First block to erase
 * \param size             Total size in bytes to erase.
 *                         If size is not block-aligned, it is rounded up to
 *                         the next full block and that additional block is
 *                         also erased.
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_nand_erase_block(uint32_t instance, uint32_t start_block, uint32_t size)
{
    flash_ctx_t *ctx = NULL;
    geometry_t *geo = NULL;
    uint8_t nand_status = 0;
    xspi_cmd_cfg_t cmd_erase;

    if (flash_get_device_ctx(instance, NULL, &ctx) != FLASH_DRIVER_OK) {
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }
    geo = &ctx->geo;

    if ((size == 0U) || (geo->block_size == 0U) || (geo->pages_per_block == 0U)) {
        LOG_ERROR(LOG_MOD_FLASH, "Invalid erase size\n");
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }

    /* Round up to full blocks so any partial-block size erases one extra block. */
    uint32_t block_count = (size + geo->block_size - 1U) / geo->block_size;
    for (uint32_t i = 0; i < block_count; i++) {
        /* Erase all rounded-up blocks starting from start_block. */
        uint32_t block_id = start_block + i;
        uint32_t page_addr = block_id * geo->pages_per_block;

        if (flash_is_bad_block(instance, block_id)) {
            LOG_ERROR(LOG_MOD_FLASH, "Erase on bad block %u\n", block_id);
            return FLASH_DRIVER_ERROR_FAIL;
        }

        if (nand_set_wel(instance) != FLASH_DRIVER_OK) {
            return FLASH_DRIVER_ERROR_FAIL;
        }

        NAND_CMD_FROM_LUT(&cmd_erase, NAND_BLOCK_ERASE);
        if (xspic_stig_cmd_write(instance, &cmd_erase, page_addr, 0, NULL) != XSPI_DRIVER_OK) {
            return FLASH_DRIVER_ERROR_FAIL;
        }

        if (nand_wait_ready_and_get_status(instance, &nand_status) != FLASH_DRIVER_OK) {
            LOG_ERROR(LOG_MOD_FLASH, "Erase timeout\n");
            return FLASH_DRIVER_ERROR_TIMEOUT;
        }
        if (nand_check_erase_fail(nand_status) != FLASH_DRIVER_OK) {
            return FLASH_DRIVER_ERROR_FAIL;
        }
    }

    return FLASH_DRIVER_OK;
}

/**
 * \brief Load one full NAND page into the program cache.
 * \param instance         NAND flash instance identifier
 * \param data             Pointer to the page data buffer
 * \param len              Number of bytes to load
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en nand_program_load(uint32_t instance,
                                const uint8_t *data,
                                size_t len)
{
    xspi_cmd_cfg_t cmd_load;
    flash_ctx_t *ctx = NULL;
    geometry_t *geo = NULL;
    uint32_t column = 0;

    if ((flash_get_device_ctx(instance, NULL, &ctx) != FLASH_DRIVER_OK) || (data == NULL) || (len == 0U)) {
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }
    geo = &ctx->geo;

    if (len != geo->page_size) {
        LOG_ERROR(LOG_MOD_FLASH, "Program load must be full-page (len=%u page_size=%u)\n", (unsigned int)len, geo->page_size);
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }

    if (nand_set_wel(instance) != FLASH_DRIVER_OK) {
        return FLASH_DRIVER_ERROR_FAIL;
    }

    NAND_CMD_FROM_LUT(&cmd_load, NAND_PROGRAM_LOAD);
    if (xspic_stig_cmd_write(instance, &cmd_load, column, len, (uint8_t *)data) != XSPI_DRIVER_OK) {
        return FLASH_DRIVER_ERROR_FAIL;
    }

    return FLASH_DRIVER_OK;
}

/**
 * \brief Execute a NAND program operation for a cached page.
 * \param instance         NAND flash instance identifier
 * \param page_addr        NAND page address to program
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en nand_program_execute(uint32_t instance,
                                       uint32_t page_addr)
{
    uint8_t nand_status;
    xspi_cmd_cfg_t cmd_exec;

    NAND_CMD_FROM_LUT(&cmd_exec, NAND_PROGRAM_EXECUTE);
    if (xspic_stig_cmd_write(instance, &cmd_exec, page_addr, 0, NULL) != XSPI_DRIVER_OK) {
        return FLASH_DRIVER_ERROR_FAIL;
    }

    if (nand_wait_ready_and_get_status(instance, &nand_status) != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "Program execute timeout (page=%u)\n", page_addr);
        return FLASH_DRIVER_ERROR_TIMEOUT;
    }
    if (nand_check_program_fail(nand_status) != FLASH_DRIVER_OK) {
        LOG_ERROR(LOG_MOD_FLASH, "Program execute failed (page=%u, status=0x%02X)\n", page_addr, nand_status);
        return FLASH_DRIVER_ERROR_FAIL;
    }

    return FLASH_DRIVER_OK;
}

/**
 * \brief Read the NAND protection bits from the feature register.
 * \param instance         NAND flash instance identifier
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en nand_read_protection_bits(uint32_t instance)
{
    uint32_t prot_status = 0;
    xspi_cmd_cfg_t cmd_get_feat;

    NAND_CMD_FROM_LUT(&cmd_get_feat, NAND_GET_FEATURE);
    if (xspic_stig_cmd_read(instance, &cmd_get_feat, 0xA0, 1, &prot_status) != XSPI_DRIVER_OK) {
        return FLASH_DRIVER_ERROR_FAIL;
    }

    LOG_INFO(LOG_MOD_FLASH, "NAND PROT STATUS: 0x%02X\n", (uint8_t)prot_status);
    return FLASH_DRIVER_OK;
}

/**
 * \brief Clear the NAND protection bits in the feature register.
 * \param instance         NAND flash instance identifier
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en nand_clear_protection_bits(uint32_t instance)
{
    xspi_cmd_cfg_t cmd;
    uint8_t sr1 = 0x00;

    if (nand_set_wel(instance) != FLASH_DRIVER_OK) {
        return FLASH_DRIVER_ERROR_FAIL;
    }

    NAND_CMD_FROM_LUT(&cmd, NAND_SET_FEATURE);

    if (xspic_stig_cmd_write(instance, &cmd, 0xA0, 1, &sr1) != XSPI_DRIVER_OK) {
        return FLASH_DRIVER_ERROR_FAIL;
    }

    return FLASH_DRIVER_OK;
}

/**
 * \brief Read one NAND page including its OOB area.
 * \param instance_id      Flash/XSPI Instance ID
 * \param page_num         NAND page number to read
 * \param data_buf         Pointer to the page data buffer
 * \param oob_buf          Pointer to the OOB data buffer
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en nand_read_page(uint32_t instance_id, uint32_t page_num, uint8_t *data_buf,
                               uint8_t *oob_buf)
{
    flash_ctx_t *ctx = NULL;
    geometry_t *geo = NULL;
    flash_status_en status;
    uint32_t page_addr;
    uint32_t seed;
    uint8_t nand_status = 0;
    uint8_t *page_oob;
    xspi_cmd_cfg_t cmd_load;
    xspi_cmd_cfg_t cmd_read;

    if ((data_buf == NULL) || (oob_buf == NULL)) {
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }

    status = flash_get_device_ctx(instance_id, NULL, &ctx);
    if (status != FLASH_DRIVER_OK) {
        return status;
    }
    geo = &ctx->geo;

    status = nand_prepare_page_buffer(ctx, geo->page_size + geo->oob_size);
    if (status != FLASH_DRIVER_OK) {
        return status;
    }

    page_addr = page_num;
    seed = page_addr * geo->page_size;
    page_oob = ctx->temp_buf + geo->page_size;

    status = flash_nand_read(instance_id, seed, data_buf, geo->page_size);
    if (status != FLASH_DRIVER_OK) {
        return status;
    }

    NAND_CMD_FROM_LUT(&cmd_load, NAND_PAGE_READ_TO_CACHE);
    if (xspic_stig_cmd_write(ctx->xspi_instance, &cmd_load, page_addr, 0, NULL) != XSPI_DRIVER_OK) {
        return FLASH_DRIVER_ERROR_FAIL;
    }

    flash_nop_delay(100);

    status = nand_wait_ready_and_get_status(ctx->xspi_instance, &nand_status);
    if (status != FLASH_DRIVER_OK) {
        return status;
    }
    status = nand_check_ecc(nand_status);
    if (status != FLASH_DRIVER_OK) {
        return status;
    }

    NAND_CMD_FROM_LUT(&cmd_read, NAND_CACHE_READ_STR1);
    if (xspic_stig_cmd_read(ctx->xspi_instance,
                            &cmd_read,
                            geo->page_size,
                            geo->oob_size,
                            (uint32_t *)page_oob) != XSPI_DRIVER_OK) {
        return FLASH_DRIVER_ERROR_FAIL;
    }

    if (ctx->nand_rand.enabled && is_nand_block_randomized(seed, get_nand_skip_blks())) {
        ctx->nand_rand.randomize_page(seed, data_buf, page_oob, data_buf, page_oob);
    }

    memcpy(oob_buf, page_oob, geo->oob_size);
    return FLASH_DRIVER_OK;
}

/**
 * \brief Read multiple NAND pages, optionally including OOB data.
 * \param instance_id      Flash/XSPI Instance ID
 * \param start_page_num   First NAND page number to read
 * \param data_buf         Pointer to the destination buffer
 * \param page_count       Number of pages to read
 * \param is_oob           True to append OOB data for each page, false for data only
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en nand_read_multipage(uint32_t instance_id, uint32_t start_page_num, uint8_t *data_buf,
                                    uint32_t page_count, bool is_oob)
{
    flash_ctx_t *ctx = NULL;
    geometry_t *geo = NULL;
    uint8_t *dest = data_buf;
    uint32_t bytes_per_page;
    flash_status_en status;

    if ((data_buf == NULL) || (page_count == 0U)) {
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }

    status = flash_get_device_ctx(instance_id, NULL, &ctx);
    if (status != FLASH_DRIVER_OK) {
        return status;
    }
    geo = &ctx->geo;
    bytes_per_page = is_oob ? (geo->page_size + geo->oob_size) : geo->page_size;

    for (uint32_t i = 0; i < page_count; i++) {
        uint32_t page_num = start_page_num + i;

        if (is_oob) {
            status = nand_read_page(instance_id, page_num, dest, dest + geo->page_size);
        } else {
            uint32_t page_addr = page_num * geo->page_size;
            status = flash_nand_read(instance_id, page_addr, dest, geo->page_size);
        }

        if (status != FLASH_DRIVER_OK) {
            return status;
        }
        dest += bytes_per_page;
    }
    return FLASH_DRIVER_OK;
}

/**
 * \brief Write page-aligned data to SPI NAND flash.
 * \param instance_id      Flash/XSPI Instance ID
 * \param addr             Byte address to start writing
 * \param buf              Pointer to the source data buffer
 * \param len              Number of bytes to write
 * \return flash_status_en Status code indicating success or the reason for failure.
 */
flash_status_en flash_nand_write(uint32_t instance_id, uint32_t addr,
                                 const void *buf, size_t len)
{
    flash_device_t *device = get_flash_device(instance_id);
    flash_ctx_t *ctx = NULL;
    geometry_t *geo = NULL;
    flash_status_en status = FLASH_DRIVER_OK;

    /* Validate context */
    if ((device == NULL) || (device->ctx == NULL) || (buf == NULL) || (len == 0U)) {
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }
    ctx = device->ctx;
    geo = &ctx->geo;

    if (((addr % geo->page_size) != 0U) || ((len % geo->page_size) != 0U)) {
        LOG_ERROR(LOG_MOD_FLASH, "NAND write requires full-page aligned addr/len (addr=0x%X len=%u page_size=%u)\n",
                  addr, (unsigned int)len, geo->page_size);
        return FLASH_DRIVER_ERROR_INVALID_PARAM;
    }

    uint8_t *prog_page = NULL;

    status = nand_prepare_page_buffer(ctx, geo->page_size);
    if (status != FLASH_DRIVER_OK) {
        return status;
    }
    prog_page = ctx->temp_buf;

    const uint8_t *p_buf = (const uint8_t *)buf;
    uint32_t remaining = len;
    uint32_t physical_addr = addr;

    LOG_DEBUG(LOG_MOD_FLASH,"NAND Write: Addr=0x%X Len=%u\n", addr, len);

    while (remaining > 0) {

        /* Compute block, page, and column */
        uint32_t block_id = physical_addr / geo->block_size;
        uint32_t page_in_block = (physical_addr % geo->block_size) / geo->page_size;
        uint32_t col_addr = physical_addr % geo->page_size;
        uint32_t page_addr = (block_id * geo->pages_per_block) + page_in_block;
        uint32_t seed = page_addr * geo->page_size;

        /* Calculate how much data fits in this page */
        uint32_t chunk = geo->page_size - col_addr;

        if (chunk > remaining)
            chunk = remaining;

        if (flash_is_bad_block(instance_id, block_id)) {
            LOG_ERROR(LOG_MOD_FLASH, "Rejecting write into bad block %u (page %u)\n", block_id, page_addr);
            return FLASH_DRIVER_ERROR_FAIL;
        }

        LOG_DEBUG(LOG_MOD_FLASH, "Write: Block=%u Page=%u Col=0x%X Chunk=%u Rem=%u\n",
                  block_id, page_in_block, col_addr, chunk, remaining);

        /* Step 1: Prepare full page buffer */
        memset(prog_page, 0xFF, geo->page_size);
        memcpy(&prog_page[col_addr], p_buf, chunk);

        /* Step 2: Apply randomizer if enabled */
        if (ctx->nand_rand.enabled && is_nand_block_randomized(seed, get_nand_skip_blks())) {
            uint8_t pre0 = prog_page[0];
            uint8_t pre1 = prog_page[1];
            uint8_t pre2 = prog_page[2];
            uint8_t pre3 = prog_page[3];
            ctx->nand_rand.randomize_page(seed,
                prog_page, NULL, prog_page, NULL);
            LOG_DEBUG(LOG_MOD_FLASH, "Randomized write page=%u block=%u pre=%02X %02X %02X %02X post=%02X %02X %02X %02X\n",
                      page_addr, block_id, pre0, pre1, pre2, pre3,
                      prog_page[0], prog_page[1], prog_page[2], prog_page[3]);
        }

        /* Step 3: Program load (02h) */
        status = nand_program_load(instance_id, prog_page, geo->page_size);
        if (status != FLASH_DRIVER_OK) {
            LOG_ERROR(LOG_MOD_FLASH,"Program load failed (page=%u)\n", page_addr);
            break;
        }

        /* Step 4: Program execute (10h) */
        status = nand_program_execute(instance_id, page_addr);
        if (status != FLASH_DRIVER_OK) {
            LOG_ERROR(LOG_MOD_FLASH, "Program execute failed (page=%u)\n", page_addr);
            break;
        }

        /* Step 5: Advance pointers */
        p_buf         += chunk;
        physical_addr += chunk;
        remaining     -= chunk;
    }

    return status;
}
