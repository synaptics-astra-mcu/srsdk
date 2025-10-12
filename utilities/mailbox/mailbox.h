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


#ifndef _MAILBOX_H_
#define _MAILBOX_H_

#ifdef __cplusplus
extern "C" {
#endif

//#################################################################
// Includes                                                       #
//#################################################################
#include <stdint.h>

//#################################################################
// Defines and Types                                              #
//#################################################################

enum
{
	MAIL_BOX_RC_OK = 0,
	MAIL_BOX_RC_FAIL = 1
};


// define the basic type of the mailbox buffer
typedef uint8_t t_mb_elem;

// callback that notifies the destination that a new message was written to the mailbox
typedef void (*t_on_write_cb_fn)(void);

// generic message structure
// use it for zero payload messages
// or use it to cast any message to this type to access type and length
#pragma pack(push, 1)
typedef struct
{
    uint16_t type;            // message type
    uint16_t length;          // number of t_mb_elem in data
} t_st_mb_msg_header;
#pragma pack(pop)

// generic message structure
#pragma pack(push, 1)
typedef struct
{
    uint16_t      type;           // message type
    uint16_t      length;         // number of t_mb_elem in data
    t_mb_elem     data[1];        // message value
} t_st_mb_msg;
#pragma pack(pop)

// mailbox structure
#pragma pack(push, 1)
typedef struct
{       
    uint32_t write_index;         // points to next place to write to  (index of next mb element)
    uint32_t read_index;          // points to next place to read from (index of next mb element)
    uint32_t wcnt;                // total number of elements written till now
    uint32_t rcnt;                // total number of elements read till now
    uint32_t max_elements;        // max elements in data buffer
    t_on_write_cb_fn write_cb;		// callback called when new message is written to mailbox (to trigger interrupt for example)
    t_mb_elem data[1];				// data buffer that contains message content
} t_mailbox_st;
#pragma pack(pop)


// allocates a buffer big enough to contain mailbox structure and a buffer for messages
// using a union here to allocate data on the one hand, and access this data via "val" on the other hand
// to access the mailbox structure use MB_GET() macro
// to access mailbox data use MB_GET(mb).data[index]
#define MB_DEFINE(name, num_elems)														\
	union un_##name																		\
	{   																				\
		t_mb_elem       data[(num_elems) + (sizeof(t_mailbox_st) - sizeof(t_mb_elem))]; \
		t_mailbox_st    val;    														\
	} name

// macro to access the mailbox given a mailbox handle
#define MB_GET(mb)      (mb.val)
#define MB_GET_PTR(mb)  (&mb.val)

// number of t_mb_elem elements in mailbox message header (Type + Length fields)
#define MB_MSG_HEADER_SIZE				sizeof(t_st_mb_msg_header)

// size of the data part in a message 
#define MB_MSG_DATA_SIZE(msg_struct)	(sizeof(msg_struct) / sizeof(t_mb_elem) - MB_MSG_HEADER_SIZE)


//#################################################################
// Function Prototypes                                            #
//#################################################################

// init mailbox members to empty mailbox
// mb[out]  - mailbox object, function will fill the internal fields
// mb_max_elements_[in] - number of t_mb_elem elements in mailbox data buffer
// cb[in]   - callback which will be called when message is addted to mailbox
void mb_init(t_mailbox_st* mb, uint32_t mb_max_elements_, t_on_write_cb_fn cb, const char *filename);

// write new message to mailbox
uint32_t mb_write(t_mailbox_st* mb, t_st_mb_msg* src_msg);

// read full message from mb
uint32_t mb_read(t_mailbox_st* mb, t_st_mb_msg* dst_msg, uint32_t max_data_len);

// return number of elements free to write
uint32_t mb_available(t_mailbox_st* mb);

// initialize mailbox with an already existing structure
// for example: when one core initializes the mailbox, 
// for the second core to use this mailbox, call this api to avoid double initialization
void mb_use_existing(t_mailbox_st* mb, t_on_write_cb_fn cb, const char *filename);

// return true if mb is full by comparing write and read counters
uint32_t mb_full(t_mailbox_st* mb);

// return true if mb is empty by comparing write and read indeces
uint32_t mb_empty(t_mailbox_st* mb);


// return number of elements written to mailbox but not read yet
uint32_t mb_inuse(t_mailbox_st* mb);

// return msg header but dont update mailbox counters/indices
uint32_t mb_peak(t_mailbox_st* mb, t_st_mb_msg_header* dst_header);

#ifdef __cplusplus 
}
#endif

#endif // _MAILBOX_H_
