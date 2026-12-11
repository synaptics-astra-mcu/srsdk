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

#ifndef __NAND_SAMPLE_APP_H__
#define __NAND_SAMPLE_APP_H__

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Macro Definitions
*******************************************************************************/
#define FLASH_TEST_RC_OK                     0
#define FLASH_TEST_RC_FAIL                  -1
#define NAND_BLOCK_SIZE                      (CONFIG_APP_NAND_PAGE_SIZE * CONFIG_APP_NAND_PAGES_PER_BLOCK)

/*******************************************************************************
* Function Name: nand_sample_app_main
****************************************************************************//**
 * \brief     Execute the NAND flash sample application to validate NAND APIs.
 *
 *             This function runs a sequence of NAND flash validation tests
 *             including initialization, device identification, read/write,
 *             multipage access, randomizer verification, and throughput
 *             measurement based on compile-time configuration.
 *
 *             The execution flow is controlled using the following macros:
 *             - NAND_BASIC_REW_TEST
 *             - NAND_READ_TEST
 *             - NAND_MULTI_REW_TEST
 *             - NAND_READ_RANDMISER_TEST
 *             - NAND_THROUGHPUT_TEST
 *
 * \param[in] None
 *
 * \return    void
 *
 * \note      If flash initialization fails, the current FreeRTOS task
 *            is deleted to prevent further execution.
 ******************************************************************************/
void nand_sample_app_main(void);

#ifdef __cplusplus
}
#endif
#endif /* __NAND_SAMPLE_APP_H__ */
