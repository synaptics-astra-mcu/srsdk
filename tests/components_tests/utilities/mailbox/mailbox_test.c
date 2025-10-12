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
* @file mailbox_test.c
* @brief unit test for mailbox, read/write/overflow and empty the mailbox
*
* @author 
* @bug No know bugs.
*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mailbox_test.h"


struct st_test_message {
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
};
struct st_mailbox_msg_format {
    t_st_mb_msg_header msg_header;
    struct st_test_message msg;
};

#define MAILBOX_TEST_NUM_MSGS       20
#define MAILBOX_TEST_BUFFER_SIZE    (sizeof(struct st_mailbox_msg_format) * MAILBOX_TEST_NUM_MSGS) // + sizeof(struct st_mailbox))

// allocate mailboxes, accesse these via MB_GET(mb) or MB_GET_PTR(mb)
static MB_DEFINE(mb_1, MAILBOX_TEST_BUFFER_SIZE);
static MB_DEFINE(mb_2, MAILBOX_TEST_BUFFER_SIZE);

static t_mailbox_st* mailbox_1 = MB_GET_PTR(mb_1);
static t_mailbox_st* mailbox_2 = MB_GET_PTR(mb_2);

static struct st_mailbox_msg_format message = { 0 };
static struct st_mailbox_msg_format message_2 = { 0 };

static void prepare_message(struct st_mailbox_msg_format *message)
{
    message->msg_header.length = sizeof(struct st_test_message);
    message->msg.value1 = (uint32_t)rand();
    message->msg.value2 = (uint32_t)rand();
    message->msg.value3 = (uint32_t)rand();
}

/**
 * @brief 
 *  fill mailbox to max capacity
 * @return  MAIL_BOX_TEST_RC_OK/FAIL
*/
uint32_t mailbox_test_add_to_full(t_mailbox_st* mb)
{
    uint32_t rc = MAIL_BOX_TEST_RC_OK;
    if (mb == NULL)
        mb = mailbox_1;
    mb_init(mb, MAILBOX_TEST_BUFFER_SIZE, NULL, NULL);
    prepare_message(&message);
    
    for (int i = 0; i < MAILBOX_TEST_NUM_MSGS; i++)
    {
        if (mb_write(mb, (t_st_mb_msg*)(&message)) == MAIL_BOX_RC_FAIL)
        {
            rc = MAIL_BOX_TEST_RC_FAIL;
            break;
        }
    }
    return rc;
}

/**
 * @brief
 *  fill mailbox to max capacity
 *  try to write another message
 * 
 * @return
 *  if adding to overflow fails, we are good, return MAIL_BOX_TEST_RC_OK
 *      
*/
uint32_t mailbox_test_overflow(t_mailbox_st* mb)
{
    uint32_t rc = (uint32_t)MAIL_BOX_TEST_RC_OK;
    if (mb == NULL)
        mb = mailbox_1;
    mailbox_test_add_to_full(mb);

    if (mb_write(mb, (t_st_mb_msg*)(&message)) == MAIL_BOX_RC_OK)
    {
        printf("mailbox_test_test_overflow failed as succeeded adding overflow message \n");
        rc = (uint32_t)MAIL_BOX_TEST_RC_FAIL;
    }
    return rc;
}

/**
 * @brief 
 *  Add and verify same message on removal
 * @return 
*/
uint32_t mailbox_test_add_remove_verify(t_mailbox_st* mb)
{
    if (mb  == NULL)
        mb = mailbox_1;
    mb_init(mb, MAILBOX_TEST_BUFFER_SIZE, NULL, NULL);
    prepare_message(&message);

    struct st_mailbox_msg_format message_read = { 0 };
    if (mb_write(mb, (t_st_mb_msg*)(&message)) == MAIL_BOX_RC_OK)
    {
        if (mb_read(mb, (t_st_mb_msg*)(& message_read), sizeof(struct st_test_message)) == MAIL_BOX_RC_OK)
        {
            if (memcmp(&(message.msg), &(message_read.msg), sizeof(struct st_test_message)) == 0)    
                return MAIL_BOX_TEST_RC_OK;
        }
    }
            
    return MAIL_BOX_TEST_RC_FAIL;
}

/**
 * @brief
 *  clear a full mailbox by reading
 * @return
*/
static uint32_t mailbox_test_empty_a_full_mailbox(t_mailbox_st* mb)
{
    uint32_t rc = MAIL_BOX_TEST_RC_OK;
    struct st_mailbox_msg_format message_read = { 0 };

    if (mb == NULL)
        mb = mailbox_1;

    for (int i = 0; i < MAILBOX_TEST_NUM_MSGS; i++)
    {
        if (mb_read(mb, (t_st_mb_msg*)(&message_read), sizeof(struct st_test_message)) == MAIL_BOX_RC_OK)
        {
            if (memcmp(&(message.msg), &(message_read.msg), sizeof(struct st_test_message)) != 0)
            {
                printf("mailbox_test_empty_a_full_mailbox reading wrong message \n");
                rc = MAIL_BOX_TEST_RC_FAIL;
                break;
            }
        }
        else
        {
            printf("mailbox_test_empty_a_full_mailbox nothing to read \n");
            rc = MAIL_BOX_TEST_RC_FAIL;
        }
    }
    return rc;
}

/**
 * @brief 
 *  write and read entire mailbox couple of times 
 * @param  
 * @return 
*/
uint32_t mailbox_test_rw_full_buffer_many(void)
{
#define MAILBX_TEST_RW_FULL_TIMES 20
    uint32_t rc = MAIL_BOX_TEST_RC_OK;
    for (int i = 0; i < MAILBX_TEST_RW_FULL_TIMES; i++)
    {
        if (mailbox_test_add_to_full(NULL) == MAIL_BOX_RC_FAIL)
        {
            rc = MAIL_BOX_TEST_RC_FAIL;
            break;
        }
        
        if (mailbox_test_empty_a_full_mailbox(NULL) == MAIL_BOX_RC_FAIL)
        {
            rc = MAIL_BOX_TEST_RC_FAIL;
            break;
        }
    }
    return rc;
}

/**
 * @brief   create 2 mailbox instances
 * 
 *  verify we can work with 2 mailbox 
 * @param  
 * @return 
*/
uint32_t mailbox_test_2_mail_instances(void)
{
    uint32_t rc = MAIL_BOX_RC_FAIL;
    struct st_mailbox_msg_format message_read = { 0 };

    mb_init(mailbox_1, MAILBOX_TEST_BUFFER_SIZE, NULL, NULL);
    mb_init(mailbox_2, MAILBOX_TEST_BUFFER_SIZE, NULL, NULL);
    prepare_message(&message);
    prepare_message(&message_2);


    if (mb_write(mailbox_1, (t_st_mb_msg*)(&message)) == MAIL_BOX_RC_OK)
    {
        if (mb_write(mailbox_2, (t_st_mb_msg*)(&message_2)) == MAIL_BOX_RC_OK)
        {
            if (mb_read(mailbox_1, (t_st_mb_msg*)(&message_read), sizeof(struct st_test_message)) == MAIL_BOX_RC_OK)
            {
                if (memcmp(&(message.msg), &(message_read.msg), sizeof(struct st_test_message)) == 0)
                {
                    if (mb_read(mailbox_2, (t_st_mb_msg*)(&message_read), sizeof(struct st_test_message)) == MAIL_BOX_RC_OK)
                    {
                        if (memcmp(&(message_2.msg), &(message_read.msg), sizeof(struct st_test_message)) == 0)
                            rc = MAIL_BOX_TEST_RC_OK;
                    }
                }
            }
        }
    }
 
    return rc;
}

/**
 * @brief  get item used
 * 
 *  read how many free items we have, fill up the mailbox and empty to see we get the same result
 * @return 
*/
uint32_t mailbox_test_get_item_used()
{
    uint32_t rc = MAIL_BOX_RC_FAIL;
    uint32_t item_available, item_available_start;

    mb_init(mailbox_1, MAILBOX_TEST_BUFFER_SIZE, NULL, NULL);
    item_available_start = mb_available(mailbox_1);
    if (mailbox_test_add_to_full(mailbox_1) == MAIL_BOX_TEST_RC_OK)
    {   
        item_available = mb_available(mailbox_1);

        if (mailbox_test_empty_a_full_mailbox(mailbox_1) == MAIL_BOX_TEST_RC_OK)
        {
            item_available = mb_available(mailbox_1);
            if(item_available_start == item_available)
                rc = MAIL_BOX_TEST_RC_OK;
            else
                printf("mailbox_test_get_item_used error avialble items  start %d   after %d\n", item_available_start, item_available);
        }
    }
    return rc;
}

// MISSNIG TESTS
uint32_t mailbox_test_write_multiple_threads()
{
    return MAIL_BOX_TEST_RC_FAIL;
}
