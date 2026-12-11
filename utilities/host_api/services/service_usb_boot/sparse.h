/**
 * SPDX-License-Identifier: Apache-2.0
 *
 * Copyright 2025 Synaptics Incorporated
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * \file sparse.h
 *
 * \brief Sparse image streaming state machine.
 *
 */

#ifndef SPARSE_H
#define SPARSE_H

/*******************************************************************************
 *                              Include files
 *******************************************************************************/
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "service_usb_boot_opcodes.h"

/*******************************************************************************
 *                            Macro Definitions
 *******************************************************************************/

#define SPARSE_OK          0
#define SPARSE_NEED_MORE  -1
#define SPARSE_ERR        -2
#define CONFIG_IMAGE_SPARSE_FILLBUF_SIZE (8 * 1024 * 1024)
#define CARRY_BUFF_SIZE    512
#define ARCH_DMA_MINALIGN  4

/*******************************************************************************
 *                              Type Definitions
 *******************************************************************************/

/**
 * \brief Sparse streaming state machine stages.
 */
typedef enum {
    ST_READ_FILE_HDR,
    ST_SKIP_FILE_HDR_EXTRA,
    ST_READ_CHUNK_HDR,
    ST_SKIP_CHUNK_HDR_EXTRA,
    ST_RAW_PAYLOAD,
    ST_FILL_PAYLOAD,
    ST_DONTCARE,
    ST_CRC32_PAYLOAD,
    ST_DONE
} sparse_stage_t;

/**
 * \brief Sparse streaming state context.
 *
 * Maintains parsing state, block tracking, carry buffers,
 * and streaming statistics.
 */
typedef struct {
    /* Stage and position tracking */
    sparse_stage_t stage;
    uint32_t chunk_index;
    
    /* Parsed headers */
    sparse_header_t sh;
    chunk_header_t ch;
    
    /* Header parsing buffers */
    uint8_t hdr_buf[sizeof(sparse_header_t)];
    size_t hdr_copied;
    
    uint8_t chdr_buf[sizeof(chunk_header_t)];
    size_t chdr_copied;
    
    /* Skip tracking */
    size_t skip_left;
    
    /* Block tracking and conversion */
    uint64_t blk;
    uint64_t sparse_to_backend;
    uint64_t bytes_written;
    uint32_t total_blocks;
    
    /* Fill buffer info */
    int fill_buf_num_blks;
    
    /* Raw payload tracking */
    uint64_t raw_left;
    uint8_t raw_carry[CARRY_BUFF_SIZE];
    size_t raw_carry_len;
    
    /* Computed per-chunk */
    uint64_t chunk_data_sz;
    uint64_t blkcnt_backend;
    
    /* Progress tracking */
    uint64_t k;

    /* Fill buffer cache */
    uint32_t last_fill_val;
    int fill_buf_valid;
} sparse_stream_state_t;

/**
 * \brief Sparse streaming input buffer descriptor.
 */
typedef struct {
    const uint8_t *data;
    size_t len;
    size_t pos;
} sparse_buf_t;

/******************************************************************************
 *                             Function definitions
 ******************************************************************************/

/**
 * \brief   Get number of unread bytes remaining in the sparse buffer.
 *
 * \details Computes how many bytes are still available for consumption
 *          in the sparse buffer based on current read position.
 *
 * \param   sb  Pointer to sparse buffer structure.
 *
 * \return  Number of bytes remaining in the buffer.
 */
static inline size_t sb_avail(sparse_buf_t *sb) {
    return sb->len - sb->pos;
}

/**
 * \brief   Get pointer to current read position in sparse buffer.
 *
 * \details Returns a pointer to the current position within the sparse
 *          input buffer from which data should be read.
 *
 * \param   sb  Pointer to sparse buffer structure.
 *
 * \return  Pointer to current read location within the buffer.
 */
static inline const uint8_t *sb_ptr(sparse_buf_t *sb) {
    return sb->data + sb->pos;
}

/**
 * \brief   Advance the sparse buffer read position.
 *
 * \details Moves the current read position forward by the specified
 *          number of bytes.
 *
 * \param   sb  Pointer to sparse buffer structure.
 * \param   n   Number of bytes to skip.
 *
 * \return  None.
 */
static inline void sb_skip(sparse_buf_t *sb, size_t n) {
    sb->pos += n;
}

/**
 * \brief   Reset sparse buffer read position.
 *
 * \details Resets the read position to the start of the buffer,
 *          allowing the buffer contents to be reprocessed.
 *
 * \param   sb  Pointer to sparse buffer structure.
 *
 * \return  None.
 */
static inline void sb_reset(sparse_buf_t *sb) {
    sb->pos = 0;
}

/**
 * \brief   Check whether sparse streaming has completed.
 *
 * \details Indicates whether the sparse image streaming state machine
 *          has reached the terminal DONE state.
 *
 * \param   S  Pointer to sparse stream state structure.
 *
 * \return  Non-zero if streaming is complete; zero otherwise.
 */
static inline int sparse_stream_done(const sparse_stream_state_t *S) {
    return S->stage == ST_DONE;
}

/**
 * \brief   Retrieve sparse streaming completion statistics.
 *
 * \details Returns cumulative statistics collected during sparse image
 *          processing, including total bytes written and total logical
 *          blocks processed.
 *
 * \param   S           Pointer to sparse stream state structure.
 * \param   bytes_out   Pointer to store total bytes written (optional).
 * \param   blocks_out  Pointer to store total block count (optional).
 *
 * \return  None.
 */
static inline void sparse_stream_stats(const sparse_stream_state_t *S,
                                       uint64_t *bytes_out, uint32_t *blocks_out) {
    if (bytes_out) *bytes_out = S->bytes_written;
    if (blocks_out) *blocks_out = S->total_blocks;
}

/**
 * \brief Initialize the sparse image streaming state machine.
 *
 * \details Resets and initializes the sparse streaming state structure
 *          to prepare for parsing a new sparse image stream.
 *
 * \param   S  Pointer to sparse stream state structure to initialize.
 *
 * \return  SPARSE_OK on successful initialization.
 */
int write_sparse_image_streamed_init(sparse_stream_state_t *S);

/**
 * \brief Process a buffer of sparse image data using the streaming parser.
 *
 * \details Advances the sparse image state machine using the provided
 *          input buffer.
 *
 * \param   info      Sparse storage backend interface providing write,
 *                    reserve, and message callbacks.
 * \param   S         Pointer to sparse stream state structure.
 * \param   sb        Pointer to sparse input buffer descriptor.
 * \param   response  Optional response buffer for error messages.
 *
 * \return  SPARSE_OK        State progressed successfully or streaming completed.
 * \return  SPARSE_NEED_MORE Additional data in buffer is required to continue.
 * \return  SPARSE_ERR       A parsing or write error occurred.
 */
int write_sparse_image_streamed_step(struct sparse_storage *info,
                                     sparse_stream_state_t *S,
                                     sparse_buf_t *sb,
                                     char *response);

#endif /* SPARSE_H */
