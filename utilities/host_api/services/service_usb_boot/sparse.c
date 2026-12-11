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
 * \file sparse.c
 *
 * \brief Sparse image streaming parser implementation.
 *
 * \details
 * ============================================================================
 * Sparse Image Streaming Flow
 * ============================================================================
 *
 * OVERVIEW
 * --------
 * This module implements a streaming parser for the Android sparse image
 * format.  A sparse image divides a flash partition into typed chunks so
 * that unneeded regions (e.g. all-zero or unused blocks) need not be
 * transmitted verbatim.  The parser is designed for low-memory, streaming
 * environments where the full image is never held in RAM at once; it
 * processes arbitrary-sized input buffers and accumulates state across
 * successive calls.
 *
 * SPARSE IMAGE STRUCTURE
 * ----------------------
 * A sparse image consists of:
 *   1. File header (sparse_header_t)  -- magic, block size, total chunk count.
 *   2. One or more chunks, each with:
 *      a. Chunk header (chunk_header_t) -- type and logical block count.
 *      b. Type-specific payload.
 *
 * Chunk types:
 *   CHUNK_TYPE_RAW       -- verbatim block data; written directly to storage.
 *   CHUNK_TYPE_FILL      -- single 32-bit fill value replicated across blocks.
 *   CHUNK_TYPE_DONT_CARE -- blocks not covered; storage is reserved/skipped.
 *   CHUNK_TYPE_CRC32     -- 4-byte CRC32 checksum field; read and discarded.
 *
 * STATE MACHINE
 * -------------
 * The parser is driven by a finite state machine (sparse_stage_t).  Each call
 * to write_sparse_image_streamed_step() advances the machine as far as the
 * current input buffer allows, then returns one of:
 *   SPARSE_OK        -- consumed all input (or reached ST_DONE).
 *   SPARSE_NEED_MORE -- current state needs more bytes to proceed.
 *   SPARSE_ERR       -- format violation or backend write failure.
 *
 * State transitions:
 *
 *   ST_READ_FILE_HDR
 *     Accumulates bytes into hdr_buf until the full sparse_header_t is
 *     received.  Validates the magic number and file_hdr_sz, computes the
 *     sparse-to-backend block ratio (sparse_to_backend), and initialises the
 *     fill-buffer block count and starting block pointer.
 *     --> ST_SKIP_FILE_HDR_EXTRA
 *
 *   ST_SKIP_FILE_HDR_EXTRA
 *     Discards any extra bytes present when file_hdr_sz > sizeof(sparse_header_t).
 *     --> ST_READ_CHUNK_HDR
 *
 *   ST_READ_CHUNK_HDR
 *     Accumulates bytes into chdr_buf until the full chunk_header_t is
 *     received.  Computes chunk_data_sz (logical bytes) and blkcnt_backend
 *     (backend blocks).  If all chunks have been processed, transitions to
 *     ST_DONE; otherwise calls dispatch_chunk() to validate the header and
 *     select the appropriate payload state.
 *     --> ST_SKIP_CHUNK_HDR_EXTRA  (if chunk_hdr_sz is extended)
 *     --> ST_RAW_PAYLOAD / ST_FILL_PAYLOAD / ST_DONTCARE / ST_CRC32_PAYLOAD
 *
 *   ST_SKIP_CHUNK_HDR_EXTRA
 *     Discards extra bytes when chunk_hdr_sz > sizeof(chunk_header_t), then
 *     calls dispatch_chunk() to select the payload state.
 *     --> (same targets as ST_READ_CHUNK_HDR via dispatch_chunk)
 *
 *   ST_RAW_PAYLOAD
 *     Writes verbatim block data to the backend via info->write().
 *     A 512-byte carry buffer (raw_carry) absorbs partial-block data that
 *     straddles two successive input buffers:
 *       - If carry bytes are pending, they are completed from the new buffer
 *         before issuing a single-block write.
 *       - Aligned full-block runs are written directly from the input buffer
 *         (zero-copy).
 *       - A trailing sub-block remainder is saved in raw_carry for the next
 *         call.
 *     Advances blk and bytes_written for every block committed.
 *     --> ST_READ_CHUNK_HDR  (when raw_left reaches zero)
 *
 *   ST_FILL_PAYLOAD
 *     Reads the 4-byte fill value.  Zero-fill is optimised by advancing the
 *     block pointer without any write.  For non-zero values, an 8 MB fill
 *     buffer (pointed to by __sparse_buff_start, DMA-aligned) is populated
 *     with the repeated pattern -- only when the fill value changes from the
 *     previous chunk (fill_buf_valid / last_fill_val cache).  The buffer is
 *     then written in fill_buf_num_blks-sized passes via info->write_fill()
 *     (or info->write() as fallback) until all blkcnt_backend blocks are
 *     covered.
 *     --> ST_READ_CHUNK_HDR
 *
 *   ST_DONTCARE
 *     Calls info->reserve() to advance the block pointer over the unneeded
 *     region without writing.
 *     --> ST_READ_CHUNK_HDR
 *
 *   ST_CRC32_PAYLOAD
 *     Reads and discards the 4-byte CRC field (verification not performed).
 *     --> ST_READ_CHUNK_HDR
 *
 *   ST_DONE
 *     Terminal state.  Returns SPARSE_OK immediately on every subsequent call.
 *
 * BACKEND INTERFACE (sparse_storage)
 * ------------------------------------
 *   write()       -- write one or more blocks to the target partition.
 *   write_fill()  -- optimised fill write to write the fill blocks
 *   reserve()     -- advance the block pointer without writing.
 *   blksz         -- backend block size in bytes.
 *   start, size   -- partition start block and length (for bounds checking).
 *
 * USAGE SEQUENCE
 * --------------
 *   1. Call write_sparse_image_streamed_init() once to zero the state and
 *      set stage = ST_READ_FILE_HDR.
 *   2. For each input buffer received:
 *        ret = write_sparse_image_streamed_step(info, &S, &sb, response);
 *        if (ret == SPARSE_ERR)  --> abort and report error.
 *        if (ret == SPARSE_OK && sparse_stream_done(&S)) --> flashing complete.
 *        (SPARSE_NEED_MORE / SPARSE_OK without done --> fetch next buffer)
 * ============================================================================
 */

/*******************************************************************************
 *                              Include files
 *******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "service_usb_boot_opcodes.h"
#include "sparse.h"
#include "logger.h"

/*******************************************************************************
 *                            Macro definitions
 *******************************************************************************/

/**
 * \brief Divide and round up for unsigned long long values.
 */
#define DIV_ROUND_UP_ULL(x, y) (((x) + (y) - 1) / (y))

/**
 * \brief Return minimum of two values.
 */
#define SPARSE_MIN(a, b) (((a) < (b)) ? (a) : (b))

/**
 * \brief Check if value represents an error.
 */
#define IS_ERR_VALUE(x) ((unsigned long)(x) >= (unsigned long)-4095)

extern uint8_t __sparse_buff_start[];

/******************************************************************************
 *                             Function definitions
 ******************************************************************************/

/**
 * \brief Divide 64-bit value and return remainder.
 *
 * \param dividend   64-bit dividend.
 * \param divisor    32-bit divisor.
 * \param remainder  Pointer to store remainder.
 *
 * \return Quotient of division.
 */
static unsigned long long div_u64_rem(unsigned long long dividend,
                                      unsigned int divisor,
                                      unsigned int *remainder) {
    *remainder = dividend % divisor;
    return dividend / divisor;
}

/**
 * \brief Dispatch sparse chunk to appropriate state handler.
 *
 * Validates chunk header and transitions state machine
 * to next stage based on chunk type.
 *
 * \param info     Backend storage interface.
 * \param S        Sparse stream state.
 * \param response Optional response buffer.
 *
 * \return SPARSE_OK on success, SPARSE_ERR on error.
 */
static int dispatch_chunk(struct sparse_storage *info,
                          sparse_stream_state_t *S,
                          char *response) {
    switch (S->ch.chunk_type) {
    case CHUNK_TYPE_RAW:
        if (S->ch.total_sz != (S->sh.chunk_hdr_sz + S->chunk_data_sz)) {
            return SPARSE_ERR;
        }
        if (S->blk + S->blkcnt_backend > info->start + info->size) {
            return SPARSE_ERR;
        }
        S->raw_left = S->chunk_data_sz;
        S->raw_carry_len = 0;
        S->stage = ST_RAW_PAYLOAD;
        break;

    case CHUNK_TYPE_FILL:
        if (S->ch.total_sz != (S->sh.chunk_hdr_sz + sizeof(uint32_t))) {
            return SPARSE_ERR;
        }
        if (S->blk + S->blkcnt_backend > info->start + info->size) {
            return SPARSE_ERR;
        }
        S->stage = ST_FILL_PAYLOAD;
        break;

    case CHUNK_TYPE_DONT_CARE:
        S->stage = ST_DONTCARE;
        break;

    case CHUNK_TYPE_CRC32:
        if (S->ch.total_sz != (S->sh.chunk_hdr_sz + sizeof(uint32_t))) {
            return SPARSE_ERR;
        }
        S->stage = ST_CRC32_PAYLOAD;
        break;

    default:
        return SPARSE_ERR;
    }

    return SPARSE_OK;
}

/**
 * \brief Initialize sparse image streaming state machine.
 *
 * Resets the sparse stream state structure and prepares
 * the parser to process a new sparse image stream.
 *
 * Initializes:
 * - Stage to ST_READ_FILE_HDR
 * - Chunk index to zero
 * - Progress counters
 *
 * \param S Pointer to sparse stream state structure.
 *
 * \return SPARSE_OK on successful initialization.
 */
int write_sparse_image_streamed_init(sparse_stream_state_t *S) {
    memset(S, 0, sizeof(*S));
    S->stage = ST_READ_FILE_HDR;
    S->chunk_index = 0;
    S->k = 0;
    return SPARSE_OK;
}

/**
 * \brief Process sparse image data incrementally.
 *
 * Advances the sparse streaming state machine using
 * the provided input buffer. Depending on the current
 * state, it parses headers, processes chunk payloads,
 * and performs backend write or reserve operations.
 *
 * Designed for streaming scenarios where sparse image
 * data arrives in partial buffers 
 *
 * \param info      Backend storage interface providing
 *                  write(), reserve(), and mssg() callbacks.
 * \param S         Sparse stream state structure.
 * \param sb        Sparse input buffer descriptor.
 * \param response  Optional response buffer for error messages.
 *
 * \return SPARSE_OK        If state advanced successfully or completed.
 * \return SPARSE_NEED_MORE If additional input data is required.
 * \return SPARSE_ERR       If parsing or backend error occurred.
 */
int write_sparse_image_streamed_step(struct sparse_storage *info,
                                     sparse_stream_state_t *S,
                                     sparse_buf_t *sb,
                                     char *response) {
    while (sb->pos < sb->len) {
        switch (S->stage) {

        case ST_READ_FILE_HDR: {
            unsigned int offset;
            size_t need = sizeof(sparse_header_t) - S->hdr_copied;
            size_t take = SPARSE_MIN(need, sb_avail(sb));
            memcpy(S->hdr_buf + S->hdr_copied, sb_ptr(sb), take);
            S->hdr_copied += take;
            sb_skip(sb, take);

            if (S->hdr_copied < sizeof(sparse_header_t)) {
                return SPARSE_NEED_MORE;
            }

            memcpy(&S->sh, S->hdr_buf, sizeof(sparse_header_t));
            S->hdr_copied = 0;

            if (S->sh.magic != SPARSE_HEADER_MAGIC) {
                return SPARSE_ERR;
            }

            if (S->sh.file_hdr_sz < sizeof(sparse_header_t)) {
                return SPARSE_ERR;
            }
            S->skip_left = (size_t)S->sh.file_hdr_sz - sizeof(sparse_header_t);
            S->stage = ST_SKIP_FILE_HDR_EXTRA;

            div_u64_rem(S->sh.blk_sz, info->blksz, &offset);
            if (offset) {
                return SPARSE_ERR;
            }
            S->sparse_to_backend = S->sh.blk_sz / info->blksz;
            S->fill_buf_num_blks = CONFIG_IMAGE_SPARSE_FILLBUF_SIZE / info->blksz;
            S->blk = info->start;
            break;
        }

        case ST_SKIP_FILE_HDR_EXTRA: {
            size_t take = SPARSE_MIN(S->skip_left, sb_avail(sb));
            sb_skip(sb, take);
            S->skip_left -= take;
            if (S->skip_left) {
                return SPARSE_NEED_MORE;
            }

            S->stage = ST_READ_CHUNK_HDR;
            break;
        }

        case ST_READ_CHUNK_HDR: {
            if (S->chunk_index >= S->sh.total_chunks) {
                S->stage = ST_DONE;
                break;
            }

            size_t need = sizeof(chunk_header_t) - S->chdr_copied;
            size_t take = SPARSE_MIN(need, sb_avail(sb));
            memcpy(S->chdr_buf + S->chdr_copied, sb_ptr(sb), take);
            S->chdr_copied += take;
            sb_skip(sb, take);

            if (S->chdr_copied < sizeof(chunk_header_t)) {
                return SPARSE_NEED_MORE;
            }

            memcpy(&S->ch, S->chdr_buf, sizeof(chunk_header_t));
            S->chdr_copied = 0;

            if (S->sh.chunk_hdr_sz < sizeof(chunk_header_t)) {
                return SPARSE_ERR;
            }

            S->skip_left = (size_t)S->sh.chunk_hdr_sz - sizeof(chunk_header_t);

            S->chunk_data_sz = (uint64_t)S->sh.blk_sz * S->ch.chunk_sz;
            S->blkcnt_backend = (lbaint_t)DIV_ROUND_UP_ULL(S->chunk_data_sz, info->blksz);

            if (S->skip_left == 0) {
                if (dispatch_chunk(info, S, response) != SPARSE_OK) {
                    return SPARSE_ERR;
                }
            } else {
                S->stage = ST_SKIP_CHUNK_HDR_EXTRA;
            }
            break;
        }

        case ST_SKIP_CHUNK_HDR_EXTRA: {
            size_t take = SPARSE_MIN(S->skip_left, sb_avail(sb));
            sb_skip(sb, take);
            S->skip_left -= take;
            if (S->skip_left) {
                return SPARSE_NEED_MORE;
            }

            if (dispatch_chunk(info, S, response) != SPARSE_OK) {
                return SPARSE_ERR;
            }
            break;
        }

        case ST_RAW_PAYLOAD: {
            if (S->raw_left == 0) {
                S->total_blocks += S->ch.chunk_sz;
                S->chunk_index++;
                S->stage = ST_READ_CHUNK_HDR;
                break;
            }

            if (S->raw_left < info->blksz) {
                size_t need = (size_t)S->raw_left;

                if (sb_avail(sb) < need) {
                    return SPARSE_NEED_MORE;
                }

                sb_skip(sb, need);
                S->raw_left = 0;
                S->raw_carry_len = 0;

                S->total_blocks += S->ch.chunk_sz;
                S->chunk_index++;
                S->stage = ST_READ_CHUNK_HDR;
                break;
            }

            size_t avail = sb_avail(sb);
            if (!avail && !S->raw_carry_len) {
                return SPARSE_NEED_MORE;
            }

            if (S->raw_carry_len) {
                size_t need = info->blksz - S->raw_carry_len;
                if (avail < need) {
                    return SPARSE_NEED_MORE;
                }

                memcpy(S->raw_carry + S->raw_carry_len, sb_ptr(sb), need);

                lbaint_t blks = info->write(info, S->blk, 1, S->raw_carry);
                if (IS_ERR_VALUE((long)blks)) {
                    return SPARSE_ERR;
                }
                S->fill_buf_valid = 0;

                S->blk++;
                S->bytes_written += info->blksz;
                S->raw_left -= info->blksz;
                sb_skip(sb, need);
                S->raw_carry_len = 0;
                avail = sb_avail(sb);
                if (!avail || S->raw_left == 0) {
                    break;
                }
            }

            size_t want = SPARSE_MIN(avail, (size_t)S->raw_left);
            size_t blk_bytes = (want / info->blksz) * info->blksz;
            if (!blk_bytes)
            {
                if (want > sizeof(S->raw_carry)) {
                    return SPARSE_ERR;
                }

                S->raw_carry_len = want;
                memcpy(S->raw_carry, sb_ptr(sb), S->raw_carry_len);
                sb_skip(sb, S->raw_carry_len);
                return SPARSE_NEED_MORE;
            }

            lbaint_t blkcnt_now = blk_bytes / info->blksz;

            lbaint_t blks = info->write(info, S->blk, blkcnt_now, (void *)sb_ptr(sb));
            if (IS_ERR_VALUE((long)blks)) {
                return SPARSE_ERR;
            }
            S->fill_buf_valid = 0;

            S->blk += blks;
            S->bytes_written += (uint64_t)blks * info->blksz;
            S->raw_left -= blk_bytes;
            sb_skip(sb, blk_bytes);

            S->raw_carry_len = want - blk_bytes;
            if (S->raw_carry_len) {
                memcpy(S->raw_carry, sb_ptr(sb), S->raw_carry_len);
                sb_skip(sb, S->raw_carry_len);
            }

            break;
        }

        case ST_FILL_PAYLOAD: {
            if (sb_avail(sb) < sizeof(uint32_t)) {
                return SPARSE_NEED_MORE;
            }

            uint32_t fill_val;
            memcpy(&fill_val, sb_ptr(sb), sizeof(uint32_t));
            sb_skip(sb, sizeof(uint32_t));

            if (fill_val == 0) {
                S->blk += S->blkcnt_backend;
                S->bytes_written += (uint64_t)S->blkcnt_backend * info->blksz;
                S->total_blocks += S->ch.chunk_sz;
                S->chunk_index++;
                S->stage = ST_READ_CHUNK_HDR;
                break;
            }

            uintptr_t scratch = (uintptr_t)&__sparse_buff_start;
            scratch = (scratch + (ARCH_DMA_MINALIGN - 1u)) & ~(uintptr_t)(ARCH_DMA_MINALIGN - 1u);
            uint32_t *fill_buf = (uint32_t *)scratch;

            if (!S->fill_buf_valid || S->last_fill_val != fill_val) {
                size_t words = ((size_t)info->blksz * S->fill_buf_num_blks) / sizeof(uint32_t);
                if (fill_val == 0) {
                    memset(fill_buf, 0, words * sizeof(uint32_t));
                } else {
                    for (size_t ii = 0; ii < words; ii++) {
                        fill_buf[ii] = fill_val;
                    }
                }
                S->last_fill_val = fill_val;
                S->fill_buf_valid = 1;
            }

            lbaint_t remaining = S->blkcnt_backend;
            lbaint_t (*fill_fn)(struct sparse_storage *, lbaint_t, lbaint_t, const void *);
            fill_fn = info->write_fill ? info->write_fill : info->write;

            while (remaining > 0) {
                lbaint_t j = remaining;
                if (j > (lbaint_t)S->fill_buf_num_blks) {
                    j = (lbaint_t)S->fill_buf_num_blks;
                }

                lbaint_t w = fill_fn(info, S->blk, j, fill_buf);
                if (w < j) {
                    return SPARSE_ERR;
                }

                S->blk += w;
                S->bytes_written += (uint64_t)w * info->blksz;
                remaining -= j;
            }

            S->total_blocks += S->ch.chunk_sz;
            S->chunk_index++;
            S->stage = ST_READ_CHUNK_HDR;
            break;
        }

        case ST_DONTCARE: {
            S->blk += info->reserve(info, S->blk, S->blkcnt_backend);
            S->total_blocks += S->ch.chunk_sz;
            S->chunk_index++;
            S->stage = ST_READ_CHUNK_HDR;
            break;
        }

        case ST_CRC32_PAYLOAD: {
            if (sb_avail(sb) < sizeof(uint32_t)) {
                return SPARSE_NEED_MORE;
            }

            uint32_t crc;
            memcpy(&crc, sb_ptr(sb), sizeof(uint32_t));
            sb_skip(sb, sizeof(uint32_t));

            S->total_blocks += S->ch.chunk_sz;
            S->chunk_index++;
            S->stage = ST_READ_CHUNK_HDR;
            break;
        }

        case ST_DONE:
            return SPARSE_OK;

        default:
            return SPARSE_ERR;
        }
    }

    if (sb->len == 0 && (S->stage == ST_DONTCARE || S->stage == ST_CRC32_PAYLOAD)) {
        switch (S->stage) {
        case ST_DONTCARE: {
            S->blk += info->reserve(info, S->blk, S->blkcnt_backend);
            S->total_blocks += S->ch.chunk_sz;
            S->chunk_index++;
            S->stage = ST_READ_CHUNK_HDR;
            break;
        }

        case ST_CRC32_PAYLOAD: {
            S->total_blocks += S->ch.chunk_sz;
            S->chunk_index++;
            S->stage = ST_READ_CHUNK_HDR;
            break;
        }

        default:
            break;
        }
    }

    return SPARSE_OK;
}
