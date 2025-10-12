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
   * @file reg_logger.c
   * 
   * @brief Add logs to a mailbox
   *
   * intended for storing register write flow while running
   *
   * @author Ethan
   * @bug No know bugs.
   */


#include "reg_logger.h"
#include "../mailbox/mailbox.h"
#include <stddef.h>

enum en_reg_logger_type {
    E_REG_LOGGER_TYPE_R,
    E_REG_LOGGER_TYPE_W,
};

/**
 * @brief Message format for the hw register logger
 * stores the hw address and the value of a register
*/
#pragma pack(push, 1)
struct st_reg_logger_format {
    t_st_mb_msg_header msg_header;
    uint32_t address;
    uint32_t value;
};
#pragma pack(pop)

/*
static struct st_mailbox* mb = 0;
static uint32_t reg_log_size = (sizeof(struct st_reg_logger_format) - sizeof(struct t_st_mailbox_msg_header));
*/

#define REG_LOGGER_MAX_NUM_MSGS (50)
#define REG_LOGGER_MAILBOX_SIZE (sizeof(struct st_reg_logger_format) * REG_LOGGER_MAX_NUM_MSGS)
#define REG_MSG_LOG_SIZE	MB_MSG_DATA_SIZE(struct st_reg_logger_format)                           // size of the payload without the header

/// Allocted the mailbox
static MB_DEFINE(mb, REG_LOGGER_MAILBOX_SIZE);


/**
 * @brief  Initialize the logger mailbox with the buffer
 *  
 * @param  
 * @return 
*/
uint32_t log_register_init(void)
{
    //mb = (struct st_mailbox*)reg_logger_buffer;
    mb_init((t_mailbox_st*)&MB_GET(mb), REG_LOGGER_MAILBOX_SIZE, NULL, NULL);
	return REG_LOGGER_RC_OK;
}

/**
 * @brief  Add register address value and type to the logger database
 * @param addr  - hardware address of the register
 * @param is_write 
 * @return  REG_LOGGER_RC_OK/FAIL
*/
uint32_t log_register_add(uint32_t addr, uint32_t value, uint32_t is_write)
{
    struct st_reg_logger_format reg_log = { 0 };

    if (is_write)
    {
        reg_log.msg_header.type = E_REG_LOGGER_TYPE_W;
    }
    else
    {
        reg_log.msg_header.type = E_REG_LOGGER_TYPE_R;
    }

    reg_log.address = addr;
    reg_log.value = value;
    reg_log.msg_header.length = REG_MSG_LOG_SIZE;

    if (mb_write(MB_GET_PTR(mb), (t_st_mb_msg*)(&reg_log)) != MAIL_BOX_RC_OK)
    {
        return REG_LOGGER_RC_FAIL;
    }

    return REG_LOGGER_RC_OK;
}

/**
 * @brief  Remove register entry from the logger database
 * @param addr  - hardware address of the register
 * @param value - value of the register
 * @param is_write 
 * @return REG_LOGGER_RC_OK/FAIL
*/
uint32_t log_register_remove(uint32_t* addr, uint32_t* value, uint32_t* is_write)
{
    struct st_reg_logger_format reg_log = { 0 };

    if (mb_read(MB_GET_PTR(mb), (t_st_mb_msg*)(&reg_log), REG_MSG_LOG_SIZE) == MAIL_BOX_RC_OK)
    {
        *addr = reg_log.address;
        *value = reg_log.value;
        if(reg_log.msg_header.type == E_REG_LOGGER_TYPE_W)
            *is_write = REG_LOGGER_WRITE; 
        else
            *is_write = REG_LOGGER_READ;
        return REG_LOGGER_RC_OK; 
    }
    else
        return REG_LOGGER_RC_FAIL;
}

