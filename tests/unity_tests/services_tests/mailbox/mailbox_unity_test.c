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
* @file mailbox_unity_test.c
* @brief unit tests for mailbox
*
* @details read/write/overflow and empty the mailbox
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mailbox_test.h"
#include "unity.h"

/**
 * Wrapper calls for unity
 */
void mailbox_test_add_to_full_unity()
{
    uint32_t rc = mailbox_test_add_to_full(NULL);
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, MAIL_BOX_TEST_RC_OK, "mailbox_test_add_to_full Error");
}

void mailbox_test_overflow_unity()
{
    uint32_t rc = mailbox_test_overflow(NULL);
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, MAIL_BOX_TEST_RC_OK, "mailbox_test_overflow Error");
}

void mailbox_test_add_remove_verify_unity()
{
    uint32_t rc = mailbox_test_add_remove_verify(NULL);
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, MAIL_BOX_TEST_RC_OK, "mailbox_test_add_remove_verify Error");
}

void mailbox_test_rw_full_buffer_many_unity()
{
    uint32_t rc = mailbox_test_rw_full_buffer_many();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, MAIL_BOX_TEST_RC_OK, "mailbox_test_rw_full_buffer_many Error");
}

void mailbox_test_2_mail_instances_unity()
{
    uint32_t rc = mailbox_test_2_mail_instances();
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(rc, MAIL_BOX_TEST_RC_OK, "mailbox_test_2_mail_instances Error");
}


/**
 * @brief  Run all tests of mailbox
 */
int mailbox_unity_test_main(void)
{
    UNITY_BEGIN();
    RUN_TEST(mailbox_test_add_to_full_unity);
    RUN_TEST(mailbox_test_overflow_unity);
    RUN_TEST(mailbox_test_add_remove_verify_unity);
    RUN_TEST(mailbox_test_rw_full_buffer_many_unity);
    RUN_TEST(mailbox_test_2_mail_instances_unity);
    return(UNITY_END());
}
