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


#ifndef _MAILBOX_TEST_H
#define _MAILBOX_TEST_H


#include <stdint.h>
#include "mailbox.h"

#ifdef __cplusplus
extern "C" {
#endif


#define	MAIL_BOX_TEST_RC_OK     (0)
#define MAIL_BOX_TEST_RC_FAIL   (1)


// MISSNIG Tests
uint32_t mailbox_test_write_multiple_threads();

// Running Tests
uint32_t mailbox_test_add_to_full(t_mailbox_st* mb);
uint32_t mailbox_test_add_remove_verify(t_mailbox_st* mb);
uint32_t mailbox_test_overflow(t_mailbox_st* mb);
uint32_t mailbox_test_rw_full_buffer_many(void);
uint32_t mailbox_test_2_mail_instances(void);
uint32_t mailbox_test_get_item_used();

#ifdef __cplusplus
}
#endif

#endif // _MAILBOX_TEST_H
