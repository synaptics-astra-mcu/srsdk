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
 * \file	sdio_test.c
 *
 * \brief	This file contains functions to unit test the SDIO master driver
 */

#include "sdio.h"
#include "logger.h"
#include "sdio_test.h"
#include "FreeRTOS.h"
#include "task.h"

static uint8_t sdio_tx_buff[TEST_BLOCK_SIZE] SRAM_DATA_ATTRIBUTE;
static uint8_t sdio_rx_buff[TEST_BLOCK_SIZE] SRAM_DATA_ATTRIBUTE;

static sdio_sd_card_config_t cardConfig;
static sdio_card_type_en cardType;
static sdio_card_capacity_en cardCapacity;
static uint32_t rca;

/*********************************** Function Definition *************************************/

/**
 * \brief  Initializes the SDIO host controller.
 * \return SDIO_TEST_RC_OK if initialization is successful, SDIO_TEST_RC_FAIL otherwise.
 */
int sdio_test_init()
{
    sdio_status_en ret;
    const sdio_config_t config = {
        .dmaType = CONFIG_SDIO_HOST_DMA_TYPE,
    };

    ret = sdio_init(SDIO0);
    if (ret != SDIO_OK) {
        LOG_ERROR(LOG_MOD_SDIO, "SDIO init failed: %d\n", ret);

        return SDIO_TEST_RC_FAIL;
    }

    return SDIO_TEST_RC_OK;
}

void sdio_test_set_config(int clkspeed)
{
    cardConfig.busWidth     = CONFIG_SDIO_CARD_BUS_WIDTH;
    cardConfig.cardType     = &cardType;
    cardConfig.rca          = &rca;
    cardConfig.cardCapacity = &cardCapacity;
    cardConfig.clockSpeed   = clkspeed;
    cardConfig.busSpeed     = CONFIG_SDIO_SDR50_SPEED;

#ifdef CONFIG_SDIO_CARD__LOW_VOLTAGE_SIGNALING
    cardConfig.lowVoltageSignaling = true;
#endif
}

/**
 * \brief  Initializes the SD card connected to the SDIO host controller.
 * \return SDIO_TEST_RC_OK/SDIO_TEST_RC_FAIL.
 */
int sdio_test_card_init()
{
    sdio_status_en ret;

    ret = sdio_sd_card_init(SDIO0, &cardConfig);
    if (ret != SDIO_OK) {
        LOG_ERROR(LOG_MOD_SDIO, "Card init failed: %d\n", ret);

        return SDIO_TEST_RC_FAIL;
    }

    return SDIO_TEST_RC_OK;
}

/**
 * \brief  Configures the SDIO host controller.
 * \return SDIO_TEST_RC_OK/SDIO_TEST_RC_FAIL
 */
int sdio_test_config()
{
    sdio_config_t config = {
        .dmaType = CONFIG_SDIO_HOST_DMA_TYPE,
    };

    return sdio_config(SDIO0, &config) == SDIO_OK ? SDIO_TEST_RC_OK : SDIO_TEST_RC_FAIL;
}

/**
 * \brief  Prepares data buffers for SDIO read/write operations.
 * \return SDIO_TEST_RC_OK.
 */
int sdio_test_prepare_data()
{
    for (int i = 0; i < TEST_BLOCK_SIZE; ++i) {
        sdio_tx_buff[i] = (uint8_t)(rand());
        sdio_rx_buff[i] = 0;
    }
    cache_clean_addr((uint32_t*)sdio_tx_buff, TEST_BLOCK_SIZE);
    sdio_clear_normal_interrupt_status(SDIO0, SDIO_XFER_COMPLETE);

    return SDIO_TEST_RC_OK;
}

/**
 * \brief  Performs a blocking SDIO write operation to the SD card.
 * \return SDIO_TEST_RC_OK/SDIO_TEST_RC_FAIL.
 */
int sdio_test_write()
{
    sdio_write_read_config_t data = {
        .address         = TEST_ADDRESS,
        .numberOfBlocks  = TEST_NUM_BLOCKS,
        .autoCommand     = TEST_AUTO_CMD,
        .dataTimeout     = TEST_TIMEOUT,
        .enReliableWrite = TEST_RELIABLE_WRITE,
        .enableDma       = TEST_DMA_ENABLE,
        .data            = (uint32_t*)sdio_tx_buff,
    };

    return sdio_sd_card_write(SDIO0, &data) == SDIO_OK ? SDIO_TEST_RC_OK : SDIO_TEST_RC_FAIL;
}

/**
 * \brief Checks the status of an SDIO transfer and waits for completion.
 * \param ret The return status of the SDIO operation .
 * \param dma_enabled Boolean indicating if DMA was enabled .
 * \param is_read Boolean indicating if the operation was a read or write.
 */
void sdio_test_transfer_check(sdio_status_en ret, bool dma_enabled, bool is_read)
{
    if ((SDIO_OK == ret) && (dma_enabled == true) ) {
        while (SDIO_XFER_COMPLETE != (sdio_get_normal_interrupt_status(SDIO0) \
                                        & SDIO_XFER_COMPLETE)) {
            /* Wait for the data-transaction complete event. */
        }
        /* Clear the data-transaction complete event. */
        sdio_clear_normal_interrupt_status(SDIO0, SDIO_XFER_COMPLETE);
    } else if(SDIO_OK != ret) {
        if (is_read) {
            LOG_INFO(LOG_MOD_SDIO,"Read Error!\n");
        } else {
            LOG_INFO(LOG_MOD_SDIO,"Write Error!\n");
        }
    }
}

/**
 * \brief   Performs an SDIO write operation followed by a read operation, then verifies
 *          the data integrity.
 * \return  SDIO_TEST_RC_OK/SDIO_TEST_RC_FAIL
 */
int sdio_test_read_and_verify()
{
    sdio_write_read_config_t data;
    sdio_status_en ret;

    data.address         = TEST_ADDRESS;
    data.numberOfBlocks  = TEST_NUM_BLOCKS;
    data.autoCommand     = TEST_AUTO_CMD;
    data.dataTimeout     = TEST_TIMEOUT;
    data.enReliableWrite = TEST_RELIABLE_WRITE;
    data.enableDma       = TEST_DMA_ENABLE;

    sdio_clear_normal_interrupt_status(SDIO0, SDIO_XFER_COMPLETE);

    /* Populate test buffers */
    for (int i = 0; i < TEST_BLOCK_SIZE; i++) {
        sdio_rx_buff[i] = 0x00;
        sdio_tx_buff[i] = (uint8_t)(rand());
    }

    /* Clean TX buffer for DMA visibility */
    cache_clean_addr((uint32_t*)&sdio_tx_buff[0], TEST_BLOCK_SIZE);

    /* Perform SDIO write */
    data.data = (uint32_t*)sdio_tx_buff;
    ret = sdio_sd_card_write(SDIO0, &data);
    sdio_test_transfer_check(ret, data.enableDma,false); /* Corrected is_read to false for write */

    /* Perform SDIO read */
    data.data = (uint32_t*)sdio_rx_buff;
    LOG_INFO(LOG_MOD_SDIO, "Starting SDIO read with DMA=%d\n", TEST_DMA_ENABLE);
    ret = sdio_sd_card_read(SDIO0, &data);
    LOG_INFO(LOG_MOD_SDIO, "sdio_sd_card_read() = %d\n", ret);

    sdio_test_transfer_check(ret, data.enableDma,true);

    /*force read buffer from memory*/
    if(data.enableDma == false) {
        cache_clean_addr((uint32_t*)&sdio_rx_buff[0], SDIO_BLOCK_SIZE);
    }
    /* Invalidate RX buffer after DMA */
    cache_invalidate_addr(CACHE_TYPE_DATA, (void *)sdio_rx_buff, TEST_BLOCK_SIZE);

    /* Compare tx and rx data */
    int match_count = 0;
    for (int i = 0; i < TEST_BLOCK_SIZE; ++i) {
        if (sdio_rx_buff[i] == sdio_tx_buff[i])
            match_count++;
    }

    LOG_INFO(LOG_MOD_SDIO, "Block Size: %d\n", TEST_BLOCK_SIZE);
    LOG_INFO(LOG_MOD_SDIO, "Number of matches: %d\n", match_count);
    LOG_INFO(LOG_MOD_SDIO, "Number of mismatches: %d\n", TEST_BLOCK_SIZE - match_count);

    return (match_count == TEST_BLOCK_SIZE) ? SDIO_TEST_RC_OK : SDIO_TEST_RC_FAIL;
}

/**
 * \brief   Test SDIO API behavior with invalid parameters.
 *
 * \details This test verifies that the SDIO driver correctly returns error codes
 *          when given invalid arguments across major APIs.
 *
 * \return  SDIO_TEST_RC_OK if all invalid parameter checks pass,
 *          otherwise SDIO_TEST_RC_FAIL.
 */
int sdio_test_invalid_parameter(void)
{
    sdio_status_en rc;
    uint32_t dummy_data = 0xABCD1234;
    sdio_write_read_config_t valid_data = {
        .address         = 0x00,
        .numberOfBlocks  = 1,
        .autoCommand     = SDIO_AUTO_CMD_NONE,
        .dataTimeout     = 12,
        .enReliableWrite = false,
        .enableDma       = false,
        .data            = &dummy_data,
    };

    sdio_write_read_config_t null_data_ptr = valid_data;
    null_data_ptr.data = NULL;

    /* NULL config in sdio_config() */
    rc = sdio_config(SDIO0, NULL);
    if (rc != SDIO_ERROR_INVALID_PARAMETER) {
        LOG_DEBUG(LOG_MOD_SDIO, "sdio_config() with NULL config - failed\n");

        return SDIO_TEST_RC_FAIL;
    }

    /* NULL config in sdio_sd_card_init() */
    rc = sdio_sd_card_init(SDIO0, NULL);
    if (rc != SDIO_ERROR_INVALID_PARAMETER) {
        LOG_DEBUG(LOG_MOD_SDIO, "sdio_sd_card_init() with NULL config - failed\n");

        return SDIO_TEST_RC_FAIL;
    }

    /* NULL data buffer in sdio_sd_card_write() */
    rc = sdio_sd_card_write(SDIO0, &null_data_ptr);
    if (rc != SDIO_ERROR_INVALID_PARAMETER) {
        LOG_DEBUG(LOG_MOD_SDIO, "sdio_sd_card_write() with NULL data buffer - failed\n");

        return SDIO_TEST_RC_FAIL;
    }

    /* NULL data buffer in sdio_sd_card_read() */
    rc = sdio_sd_card_read(SDIO0, &null_data_ptr);
    if (rc != SDIO_ERROR_INVALID_PARAMETER) {
        LOG_DEBUG(LOG_MOD_SDIO, "sdio_sd_card_read() with NULL data buffer - failed\n");

        return SDIO_TEST_RC_FAIL;
    }

    return SDIO_TEST_RC_OK;
}
