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
 * \file    sdio_test.h
 *
 * \brief   This file contains function declarations for SDIO driver unit tests
 */

#ifndef _SDIO_TEST_H_
#define _SDIO_TEST_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include "sdio.h"

/**
 * \enum en_sdio_test_return_code
 * \brief Return codes for SDIO test results
 */
enum en_sdio_test_return_code
{
    SDIO_TEST_RC_OK = 0,
    SDIO_TEST_RC_FAIL
};

/*******************************************************************************
*                           Macro Definitions
*******************************************************************************/

/**
 * \addtogroup group_sdio_sample_app_macro_definitions
 * \{
 * \brief Macro Definitions for SDIO sample application
 */

#define TEST_BLOCK_SIZE                     512
#define TEST_NUM_BLOCKS                     1UL
#define TEST_ADDRESS                        0UL
#define TEST_DMA_ENABLE                     false
#define TEST_TIMEOUT                        12UL
#define TEST_AUTO_CMD                       SDIO_AUTO_CMD_NONE
#define TEST_RELIABLE_WRITE                 false
#define CACHE_TYPE_DATA                     1

/** \} */ // end of group_sdio_sample_app_macro_definitions

/*******************************************************************************
*                           Function Declarations
*******************************************************************************/

/**
 * \brief Initialize the SDIO host controller
 *
 * \return SDIO_TEST_RC_OK/SDIO_TEST_RC_FAIL
 */
int sdio_test_init(void);

/**
 * \brief Configure the SDIO host
 *
 * \return SDIO_TEST_RC_OK/SDIO_TEST_RC_FAIL
 */
int sdio_test_config(void);

/**
 * \brief Initialize the SDIO card
 *
 * \return SDIO_TEST_RC_OK/SDIO_TEST_RC_FAIL
 */
int sdio_test_card_init(void);

/**
 * \brief Prepare test buffers and configuration for read/write
 *
 * \return SDIO_TEST_RC_OK/SDIO_TEST_RC_FAIL
 */
int sdio_test_prepare_data(void);

/**
 * \brief Perform SDIO write operation
 *
 * \return SDIO_TEST_RC_OK/SDIO_TEST_RC_FAIL
 */
int sdio_test_write(void);

/**
 * \brief Perform SDIO read operation and verify data integrity
 *
 * \return SDIO_TEST_RC_OK/SDIO_TEST_RC_FAIL
 */
int sdio_test_read_and_verify(void);

/**
 * \brief Sets the card configuration for SDIO.
 *
 * \return None.
 */
void sdio_test_set_config(int);

/**
 * \brief   Tests SDIO API behavior with invalid parameters.
 *
 * \return  SDIO_TEST_RC_OK if all checks pass, otherwise SDIO_TEST_RC_FAIL.
 */
int sdio_test_invalid_parameter(void);

#ifdef __cplusplus
}
#endif

#endif /* _SDIO_TEST_H_ */
