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
   * @file reg_logger_test.c
   * 
   * @brief Unit test for reg_logger.c 
   *	write/read multiple entries and validate their content
   *
   * @author Ethan
   * @bug No know bugs.
   * 
 */

#include "reg_logger.h"
#include "reg_logger_test.h"
#include "stdio.h"

/**
 * @brief 
 *	add and remove multiple entries and verify  
 * @return 
*/
uint32_t reg_logger_test_add_validate_multiple()
{
    uint32_t rc = REG_LOGGER_TEST_RC_OK;
    log_register_init();

    uint32_t address[] = { 0x1000, 0x1001, 0x1002, 0x1003, 0x1004, 0x1005, 0x1006, 0x1007, 0x1008, 0x1009, 0x1010 };
    uint32_t values[]  = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };

    for (int i = 0; i < sizeof(values) / sizeof(uint32_t); i++)
        log_register_add(address[i], values[i], REG_LOGGER_WRITE);

    uint32_t read_address = 0;
    uint32_t read_value = 0;
    uint32_t is_write = 0;
    for (int i = 0; i < (sizeof(values) / sizeof(uint32_t)); i++)
    {
        log_register_remove(&read_address, &read_value, &is_write);
        if (read_address != address[i] || read_value != values[i] || is_write != 1)
        {
            rc = REG_LOGGER_TEST_RC_FAIL;
            break;
        }
    }
    return rc;
}

/**
 * @brief  Remove from empty logger
 * @return REG_LOGGER_TEST_RC_OK if fail to remove
*/
uint32_t reg_logger_test_remove_none()
{
    log_register_init();

    uint32_t read_address = 0;
    uint32_t read_value = 0;
    uint32_t is_write = REG_LOGGER_NONE;

    if (log_register_remove(&read_address, &read_value, &is_write) == REG_LOGGER_RC_FAIL)
        return REG_LOGGER_TEST_RC_OK;
    else
        return REG_LOGGER_TEST_RC_FAIL;
}

/**
 * @brief  Add till buffer is filled with log messages and remove
 * @return REG_LOGGER_TEST_RC_OK is succeeded
*/
uint32_t reg_logger_test_add_to_full()
{
    log_register_init();

    uint32_t address[] = { 0x1000, 0x1001, 0x1002, 0x1003, 0x1004, 0x1005, 0x1006, 0x1007, 0x1008, 0x1009, 0x1010 };
    uint32_t values[] =  { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };

    int reg_add_rc = REG_LOGGER_RC_OK;
    int i = 0;

    for (; reg_add_rc == REG_LOGGER_RC_OK; i++)
    {
        reg_add_rc = log_register_add(address[i % 11], values[i % 11], REG_LOGGER_WRITE);
    }

    int x = 0;
    reg_add_rc = REG_LOGGER_RC_OK;
    uint32_t read_address;
    uint32_t read_value;
    uint32_t is_write;

    for (; reg_add_rc == REG_LOGGER_RC_OK; x++)
    {
        reg_add_rc = log_register_remove(&read_address, &read_value, &is_write);
    }

    if (x == i)
        return REG_LOGGER_TEST_RC_OK;

    return REG_LOGGER_TEST_RC_FAIL;
}
