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
* @file mailbox.c
* @brief mailbox implementation
*
* @details	this is a cyclic buffer, thread safe for write
*		    read is assumed to be done from one client only
* 
*
* @author 
* @bug No know bugs.
*/

#define BSP_SECURE
#include "mailbox.h"

#include "FreeRTOS.h"
#include "task.h"
#include "dev_common.h"

#if !defined(__arm__)
	#define INIT_CODE  // empty macro when not ARM
#endif

#include <stdio.h>
#include <string.h>

#define NUM_OF_ELEMS(x) ((x)*sizeof(t_mb_elem))

/**
 * @brief init mailbox with a storage for its structure and messages
 *
 * @param mb - this is a buffer that holds the mailbox bookeeping and the space for messages
 * @param mb_storage_size_bytes - size of buffer in bytes
 *       example, case all messages in mailbox are the same format, we want 20 messages stored, 
 *       we need to add the bookeeping structure of the mailbox to the allocated buffer  
 *       #define MAIBOX_TEST_NUM_MSGS       20
 *       #define MAIBOX_TEST_BUFFER_SIZE ((sizeof(struct st_my_new_message_format) * MAIBOX_TEST_NUM_MSGS) + sizeof(struct st_mailbox))
 *       unsigned char mailbox_buffer_1[MAIBOX_TEST_BUFFER_SIZE];
 * 
 *			the new message format needs a header, each message has a header afterwards your data resides 
 *			struct st_my_new_message_format {
 *				struct st_mailbox_msg_header msg_header;
 *				uint32_t x;
 *              uint32_t y;
 *              ...};
 * 
 */
INIT_CODE void mb_init(t_mailbox_st* mb, uint32_t max_elements_, t_on_write_cb_fn cb, const char *filename)
{   
    uint32_t i;
    t_mb_elem* p;
    
    mb->wcnt = mb->rcnt = 0;                // at start both are zeros
    mb->max_elements = max_elements_;
    mb->write_index = mb->read_index = 0;
    mb->write_cb = cb;  

    // sanity init to ffff
    for (i = 0, p = mb->data; i < max_elements_; i++)
    {
        *p++ = (t_mb_elem)0xFF;
    }
}

void mb_use_existing(t_mailbox_st* mb, t_on_write_cb_fn cb, const char* filename)
{
    if (cb)
    {
        mb->write_cb = cb;
    }
}


/**
 * @brief check if mailbox is full
 *
 * @param mb
 * @return  return MAIL_BOX_RC_OK if mailbox is full, else return MAIL_BOX_RC_FAIL
 */
uint32_t mb_full(t_mailbox_st* mb)
{
    return ((mb->wcnt - mb->rcnt) == (uint32_t)mb->max_elements) ? MAIL_BOX_RC_OK : MAIL_BOX_RC_FAIL;
}

/**
 * @brief   return MAIL_BOX_RC_OK if mb is empty by comparing write and read indeces
 *
 * @param mb
 * @return  return MAIL_BOX_RC_OK if mb is empty by comparing write and read indeces
*/
uint32_t mb_empty(t_mailbox_st* mb)
{
    return (mb->wcnt == mb->rcnt) ? MAIL_BOX_RC_OK : MAIL_BOX_RC_FAIL;
}

/**
 * @brief  number of avialable elements in the mailbox
 *
 * @param mb
 * @return number of avialable elements in the mailbox
*/
inline uint32_t mb_available(t_mailbox_st* mb)
{
    return mb->max_elements - ((mb->wcnt - mb->rcnt));
}

/**
 * @brief
 *
 * @param mb
 * @return number of used elements in mailbox
 */
inline uint32_t mb_inuse(t_mailbox_st* mb)
{
    return mb->wcnt - mb->rcnt;
}


static void mb_update_read_indeces(t_mailbox_st* mb, uint32_t n)
{
    uint32_t read_index = mb->read_index + n;
    
    // handle wraparround
    if (read_index >= mb->max_elements)
    {
        read_index -= mb->max_elements;
    }

    // update counter and read index
    mb->read_index = read_index;
    // update rcnt last, to make this function as atomic as possible
    mb->rcnt += n;
}

static void mb_update_write_indeces(t_mailbox_st* mb, uint32_t n)
{
    // update counter and indices
    uint32_t write_index = mb->write_index + n;
    
    // handle wraparround
    if (write_index >= mb->max_elements)
    {
         write_index -= mb->max_elements;
    }
    // modify write index only at the end
    mb->write_index = write_index;
    // update wcnt the last, because it is used by many mb functions
    mb->wcnt += n;
}

/**
 * @brief read full message from cyclic buffer, can
 *		  be 1 or 2 consecutive read for 1 message
 * @param mb
 * @param buf
 * @param num_elems
 * @@return MAIL_BOX_RC_OK,    MAIL_BOX_RC_FAIL
 *
 */
static uint32_t mb_read_buffer_cyclic(t_mailbox_st* mb, t_mb_elem* buf, uint32_t num_elems)
{   
    // is there enough data to read ?
    if (num_elems <= mb_inuse(mb))
    {
        // enough space to copy the message without splitting
        if ((mb->read_index + num_elems) <= mb->max_elements)
        {
            memcpy(buf, mb->data + mb->read_index, NUM_OF_ELEMS(num_elems));
            mb_update_read_indeces(mb, num_elems);
        }
        // read two parts of message, part1 elements till the end, then part2 from the beginning
        else
        {
            uint32_t part1 = mb->max_elements - mb->read_index;
            uint32_t part2;
            memcpy(buf, mb->data + mb->read_index, NUM_OF_ELEMS(part1));
            
            part2 = num_elems - part1;
            memcpy(buf + part1, mb->data /* + 0*/, NUM_OF_ELEMS(part2));
            mb_update_read_indeces(mb, num_elems);
        }
        return MAIL_BOX_RC_OK;
    }
    return MAIL_BOX_RC_FAIL;
}

 /**
  * @brief Read message header, case no messages return fail
  *			NOT thread safe
  *
  *			Read is done only from one thread -- no addition of critical section here
  * @param mb - mailbox instance to retrieve messsage from
  * @param dst_msg - out message
  * @param max_data_len - max data available for message in bytes
  * @return MAIL_BOX_RC_OK,    MAIL_BOX_RC_FAIL
  */
uint32_t mb_read(t_mailbox_st* mb, t_st_mb_msg* dst_msg, uint32_t max_data_len)
{
    if ((mb_read_buffer_cyclic(mb, (t_mb_elem*)dst_msg, MB_MSG_HEADER_SIZE) == MAIL_BOX_RC_OK)     // read header      
        && dst_msg->length <= max_data_len)                                                      // check space at destination
    {
        uint32_t ret = (dst_msg->length != 0) ? mb_read_buffer_cyclic(mb, dst_msg->data, dst_msg->length) : MAIL_BOX_RC_OK;
        return ret;
    }
	return MAIL_BOX_RC_FAIL;
}

 /**
  * @brief write message src_msg to mailbox
  *
  *				thread safe, case no space returns fail
  *
  * @param mb - mailbox instance to write message to
  * @param src_msg
  * @return MAIL_BOX_RC_OK,    MAIL_BOX_RC_FAIL
  */
uint32_t mb_write(t_mailbox_st* mb, t_st_mb_msg* src_msg)
{
    uint32_t ok = MAIL_BOX_RC_OK;
    uint32_t msg_len = MB_MSG_HEADER_SIZE + src_msg->length;
    
    UBaseType_t saved_interrupt_status;
	if(xPortIsInsideInterrupt())
    {
		saved_interrupt_status = taskENTER_CRITICAL_FROM_ISR();
    }
	else
    {
		taskENTER_CRITICAL();
    }  

    // enough free space?
    // this condition assures that there's enough space between write and read indices
    if (msg_len <= mb_available(mb))
    {
        // this is not a wrap arround usecase -> just copy whole message and that's it
        if ((mb->write_index + msg_len) <= mb->max_elements)
        {
            memcpy(mb->data + mb->write_index, src_msg, NUM_OF_ELEMS(msg_len));
            mb_update_write_indeces(mb, msg_len);
        }

        // handle overlap, split to two writes
        else
        {
            // fill till end of data buffer (no updated for indexes yet)
            uint32_t part1 = mb->max_elements - mb->write_index;
            uint32_t part2;
            memcpy(mb->data + mb->write_index, src_msg, NUM_OF_ELEMS(part1));

            // copy <leftover> elements to beginning of mb data buffer
            // write index should already be 0
            part2 = msg_len - part1;
            memcpy(mb->data /* + 0 */, ((t_mb_elem*)src_msg) + part1, NUM_OF_ELEMS(part2));

            // update the indexes only at the end
            mb_update_write_indeces(mb, msg_len);
        }
        // notify remote target on new message
        if (mb->write_cb)
        {
            mb->write_cb();
        }
    }
    else
    {
        ok = MAIL_BOX_RC_FAIL;
    }

    if(xPortIsInsideInterrupt())
    {
		taskEXIT_CRITICAL_FROM_ISR(saved_interrupt_status);
        }
	else
    {
		taskEXIT_CRITICAL();
    }

    return ok;
}

// peak on msg header but dont change reader index
uint32_t mb_peak(t_mailbox_st* mb, t_st_mb_msg_header* dst_header)
{
    uint32_t num_elems = MB_MSG_HEADER_SIZE;
    if (num_elems <= mb_inuse(mb))
    {
        if ((mb->read_index + num_elems) <= mb->max_elements)
        {
            memcpy(dst_header, mb->data + mb->read_index, NUM_OF_ELEMS(num_elems));
        }
        else
        {
            uint32_t part1 = mb->max_elements - mb->read_index;
            //uint32_t part2;
            memcpy(dst_header, mb->data + mb->read_index, NUM_OF_ELEMS(part1));

            // TODO: decide we we peak the header only or the full message?
            // part2 = num_elems - part1;
            //memcpy(dst_header + part1, 0, NUM_OF_U16(part2));         
        }
        return MAIL_BOX_RC_OK;
    }
    return MAIL_BOX_RC_FAIL;
}
