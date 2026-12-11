// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (C) 2016~2026 Synaptics Incorporated. All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 or
 * later as published by the Free Software Foundation.
 *
 * INFORMATION CONTAINED IN THIS DOCUMENT IS PROVIDED "AS-IS," AND
 * SYNAPTICS EXPRESSLY DISCLAIMS ALL EXPRESS AND IMPLIED WARRANTIES,
 * INCLUDING ANY IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE, AND ANY WARRANTIES OF NON-INFRINGEMENT OF ANY
 * INTELLECTUAL PROPERTY RIGHTS. IN NO EVENT SHALL SYNAPTICS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, PUNITIVE, OR
 * CONSEQUENTIAL DAMAGES ARISING OUT OF OR IN CONNECTION WITH THE USE
 * OF THE INFORMATION CONTAINED IN THIS DOCUMENT, HOWEVER CAUSED AND
 * BASED ON ANY THEORY OF LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
 * NEGLIGENCE OR OTHER TORTIOUS ACTION, AND EVEN IF SYNAPTICS WAS
 * ADVISED OF THE POSSIBILITY OF SUCH DAMAGE. IF A TRIBUNAL OF
 * COMPETENT JURISDICTION DOES NOT PERMIT THE DISCLAIMER OF DIRECT
 * DAMAGES OR ANY OTHER DAMAGES, SYNAPTICS' TOTAL CUMULATIVE LIABILITY
 * TO ANY PARTY SHALL NOT EXCEED ONE HUNDRED U.S. DOLLARS.
 */

/** Randomize the data in NAND.
 *
 * At present, it only supports SAMSUNG NAND randomization way at present.
 *
 * Some key points.
 * 1. Don't randomize bad block marker.
 * 2. Seed can use randomized data.
 *
 * Important things for modifications, for the follow things would change
 * the random data, and it would make the data won't be binary compatible.
 * 1. Initial Seed.
 * 2. Page start positions.
 * 3. Randomize or unrandomized some special bytes, such as bad block marker.
 *
 * @warning: This file is used in other places, so don't inlcude any
 *           kernel related files to it.
 *
 * Author: Yongsen Chen, YongsenChen@gmail.com
 */


#ifndef ASSERT
#   define ASSERT(x)
#endif /* ASSERT */

/* We use random seed to make it work for all chip that requires randomization.
 */
#define RANDOM_SEED

/*
 * INCLUDES
 */
#include <stdint.h>
#include <stdlib.h>
#include "prbs.h"
#include "nand_randomizer.h"
#include "logger.h"

extern uint32_t get_nand_skip_blks(void);

#define NAND_ID_MAX_SIZE                (8)
#define NAND_DEFAULT_OOB_SIZE        (32)

#define IS_POWER_OF_2(x) \
    ({ typeof(x) _x = (x); !(_x & (_x - 1)); })
#define ARRAYSIZE(a)                    (sizeof(a) / sizeof(*(a)))

#define PAGE_START_POS_ALIGNED_BYTES    (4)
#define PAGE_START_POS_MASK(cycle_len)                                    \
    ((cycle_len) - 1) & (~(PAGE_START_POS_ALIGNED_BYTES - 1))

/** NAND randomizer types.
 *
 * We only support SAMSUNG PRBS-15 at present.
 * @sa SAMSUNG Recommendation for a randomizer v0.1
 */
enum nand_randomizer_type_e {
    NAND_RANDOMIZER_FROM_MEMORY,     /* Use the input buffer directly */
    NAND_RANDOMIZER_SAMSUNG_PRBS15,  /* Generate by PRBS-15 with seeds
                         * defined by SAMSUNG.
                         */

    NAND_RANDOMIZER_TYPE_MAX
};

/*
 * TYPES
 */

/** NAND Randomizer chip information.
 */
struct nand_randomized_chip_info_s {
    uint32_t block_size;
    uint32_t page_size;
    uint32_t spare_size;
    enum nand_randomizer_type_e randomizer_type;
    uint32_t randomizer_buffer_length;
};

/* Samsung randomizer.
 */
#ifndef RANDOM_SEED
static const unsigned short g_nand_randomozer_seed_start_pos_table_samsung[] = {
       0,   32, 1020, 2564, 2664, 3408, 1300, 3048,
     848,  332,  860,  804,  800, 3816, 3064, 3096,
    1136, 3208,  304, 3264,  500, 3944, 2348, 1260,
    3884,  516, 1280, 3980,  176, 2552, 2584,  648,
    1832, 1928,  656,  224, 1848,  340, 2544,  988,
    2468,  292,  224, 2968, 3000, 1168, 2000,   36,
     792, 1972, 3684,  928, 4052, 2752, 1016,  440,
    2412,  176, 2184, 2216, 1824, 2536, 2456, 2992,
    1848, 2120,  184, 2484, 2220, 1324, 2056, 3472,
    3544, 3576, 3600,  556, 3428, 2936,  336, 2284,
     804, 3620, 3140, 1660, 2888, 3476,   44, 1816,
    1848,  408, 3864, 1592, 2896,  452, 3564, 1916,
    3300, 1852,  172,  964,  804,  296,  328, 1052,
    2168, 2180,  356, 4064, 2096, 1228, 2484, 2204,
    1996, 1192,  984, 1052, 3356, 3388, 2368, 3260,
    2308, 1920, 1304, 2732, 3744, 3112, 3256,  732
};

#define NAND_RANDOMIZER_SEED_COUNT_SAMSUNG                                  \
    ARRAYSIZE(g_nand_randomozer_seed_start_pos_table_samsung)

#endif /* RANDOM_SEED */

#define NAND_RANDOMIZER_SEED_SAMSUNG                (0x576A)

/* Global randomizer. */
struct nand_randomizer_s *n_rand;

#define ENABLE_DUMP 1

/*
 * PRIVATE FUNCTIONS
 */
#if ENABLE_DUMP
#define DUMP_8_BYTES(name, b) \
    do { \
        const uint8_t *_b = (b); \
        if (_b) { \
            LOG_DEBUG(LOG_MOD_FLASH,"%s(0x%08X): %02X %02X %02X %02X %02X %02X %02X %02X\n", \
            name, (int32_t)_b, _b[0], _b[1], _b[2], _b[3], _b[4], _b[5], _b[6], _b[7]); \
        } \
    } while (0)
#else
#define DUMP_8_BYTES(n, b)
#endif

/** Get shift of x.
 */
static uint32_t get_shift(uint32_t x)
{
    uint32_t s = 0;

    ASSERT(x > 0 && IS_POWER_OF_2(x));

    for (s = 0; s < sizeof(x) * 8; s++)
        if ((uint32_t)(1 << s) == x)
            break;
    return s;
}

/** Get the random data by PRBS generator
 *
 */
static uint32_t gen_prbs15_random_data_samsung(uint8_t *p_random_data_buffer,
                           uint32_t   random_data_length)
{
    unsigned short seed = NAND_RANDOMIZER_SEED_SAMSUNG;

    ASSERT(p_random_data_buffer);
    ASSERT(random_data_length);

    prbs15_gen(PRBS_POLYNOMIAL_DEFAULT,
           seed,
           p_random_data_buffer,
           random_data_length,
           false);
    return random_data_length;
}

/** Randomize data by XOR way.
 *
 * For each byte, *p_dest = *p_random_data ^ *p_src.
 *
 * @param p_random_data             Random data.
 * @param p_src                     Source data.
 * @param p_dst                     Buffer to save the randomized data.
 * @param length                    Length of the data to randomize.
 *
 * @return void
 *
 * @sa nand_randomizer_init(), nand_randomizer_get_page().
 */
static void randomize_by_xor(const uint8_t *p_random_data,
                 const uint8_t *p_src,
                 uint8_t       *p_dst,
                 int32_t                  length)
{
    int32_t i;
    const uintptr_t aligned_mask = sizeof(uint32_t) - 1U;

    ASSERT(p_random_data);
    ASSERT(p_src);
    ASSERT(p_dst);
    ASSERT(length > 0);

    /* if it's 4-byte aligned, then we use a faster way to do so            */
    if ((0U == ((uintptr_t)p_random_data & aligned_mask)) &&
        (0U == ((uintptr_t)p_src & aligned_mask)) &&
        (0U == ((uintptr_t)p_dst & aligned_mask)) &&
        (0U == (((uintptr_t)length) & aligned_mask))) {
        const uint32_t *p_random_data_32 = (const uint32_t *)p_random_data;
        const uint32_t *p_src_32 = (const uint32_t *)p_src;
        uint32_t *p_dst_32 = (uint32_t *)p_dst;
        int32_t length_32 = length / sizeof(*p_random_data_32);

        for (i = 0; i < length_32; i++)
            p_dst_32[i] = p_src_32[i] ^ p_random_data_32[i];
    } else {
        for (i = 0; i < length; i++)
            p_dst[i] = p_src[i] ^ p_random_data[i];
    }
}

/** It will randomize the data in ring.
 *
 * @param p_random_data             Random data.
 * @param random_data_length        Length of the random data.
 * @param p_src                     Source data.
 * @param p_dst                     Buffer to save the randomized data.
 * @param length                    Length of the data to randomize, must not
 *                                  be larger than a page_random_data_length.
 * @param start                     Start position in the page to randomize.
 *
 * @return void
 *
 * @sa randomize_by_xor()
 */
static void randomize_by_xor_ring(const uint8_t *p_random_data,
                  uint32_t         random_data_length,
                  const uint8_t *p_src,
                  uint8_t       *p_dst,
                  uint32_t         length,
                  uint32_t         start)
{
    uint32_t randomized_length = 0;
    uint32_t offset = start;

    /* make sure offset is in a page */
    while (offset >= random_data_length)
        offset -= random_data_length;

    while (randomized_length < length) {
        uint32_t processing_length = random_data_length - offset;

        if (processing_length > length - randomized_length)
            processing_length = length - randomized_length;

        if (offset != 0)
            DUMP_8_BYTES("RANDOM ", p_random_data + offset);

        randomize_by_xor(p_random_data + offset,
                 p_src + randomized_length,
                 p_dst + randomized_length,
                 processing_length);
        offset = 0;
        randomized_length += processing_length;
    }
}

/** Get the start random data pos for a page.
 *
 * @param page_addr                 Address of a page.
 *
 * @return uint32_t             Start pos in random data for the page.
 *
 * @sa
 */
static uint32_t nand_get_page_start(uint32_t page_addr)
{
    struct nand_randomizer_s *p_nr = n_rand;
    uint32_t page_index_in_block = (page_addr & p_nr->page_mask) / p_nr->page_size;

#ifdef RANDOM_SEED
    uint32_t start;
    /* 2 for each pos need 2 bytes
     * we don't use pos = page_addr * 2; because LEAPimg need repeat the seed
     * in each block, for the which block is bad is unexpected.
     */
    uint32_t pos = page_index_in_block * 2;

    pos = pos & (p_nr->random_data_buffer_length - 1);

    start = (p_nr->p_random_data_buffer[pos + 1] << 8) +
        p_nr->p_random_data_buffer[pos];

    start &= PAGE_START_POS_MASK(p_nr->random_data_buffer_length);
    /* & p_nr->random_data_buffer_length is to make sure it won't exceed random
     * data length.
     * & (~0x3) is to make sure it's 32-bit aligned
     */

    return start;
#else /* !RANDOM_SEED */
    while (page_index_in_block >= NAND_RANDOMIZER_SEED_COUNT_SAMSUNG)
        page_index_in_block -= NAND_RANDOMIZER_SEED_COUNT_SAMSUNG;

    return g_nand_randomozer_seed_start_pos_table_samsung[page_index_in_block];
#endif /* RANDOM_SEED */
}

/** The function to do real randomization.
 *
 * It will be called by all randomization functions.
 *
 * @param page_addr                 Address of the page (start from 0).
 * @param p_src                     Source data.
 * @param p_dst                     Buffer to save the randomized data.
 * @param length                    Length of the data to randomize, must not
 *                                  be larger than a page_random_data_length.
 * @param offset_in_page            Start position in the page to randomize.
 *
 * @return void
 *
 * @sa
 */
static void nand_do_randomize(uint32_t         page_addr,
                 const uint8_t *p_src,
                 uint8_t       *p_dst,
                 uint32_t         length,
                 uint32_t         offset_in_page)
{
    struct nand_randomizer_s *p_nr = n_rand;

    int32_t start = nand_get_page_start(page_addr);

    randomize_by_xor_ring(p_nr->p_random_data_buffer,
                  p_nr->random_data_buffer_length,
                  p_src,
                  p_dst,
                  length,
                 start + offset_in_page);
}

/** Initialize the NAND randomizer.
 *
 * It will initialize the global randomizer, and make it ready to randomize data.
 *
 * @param block_size                NAND block size.
 * @param page_size                 NAND page size.
 * @param oob_size                  NAND OOB size.
 *
 * @retval <0                       Failed to initialize the randomizer.
 * @retval =0                       The chip is not randomized.
 * @retval >0                       Size of real valid data in random buffer.
 *
 * @note If the chip is not randomized, it will return 0, and the randomization
 *       functions will do nothing. So it's safe to call the randomization
 *       functions even if you don't know whether the chip is randomized or not,
 *       but you must call this initialization function first.
 *
 * @sa nand_randomizer_randomize(), nand_randomizer_randomize_page()
 */
int32_t nand_randomizer_init(uint32_t  block_size, uint32_t page_size, uint32_t oob_size)
{

    struct nand_randomizer_s *p_nr = NULL;

    if (!n_rand) {
        n_rand = calloc(1, sizeof(struct nand_randomizer_s));
        if(!n_rand) {
            LOG_ERROR(LOG_MOD_FLASH, "Failed to allocate memory for NAND randomizer structure\n");
            return -1;
        }
        p_nr = n_rand;
    }

    ASSERT(IS_POWER_OF_2(page_size));
    ASSERT(IS_POWER_OF_2(block_size));

    p_nr->p_random_data_buffer = calloc(1, RANDOMIZER_BUFF_SIZE);
    if (p_nr->p_random_data_buffer == NULL) {
        LOG_ERROR(LOG_MOD_FLASH, "Failed to allocate memory for NAND randomizer buffer\n");
        return -1;
    }

    /* we initialize randomizer ASAP, to make sure the randomizer can be initialized
     * as unrandomized first.
     */
    /*memset(p_nr, 0, sizeof(*p_nr));*/
    p_nr->chip_randomized           = false;

    p_nr->block_size                = block_size;
    p_nr->page_size                 = page_size;
    p_nr->oob_size                  = oob_size;

    /* calculate the masks and shifts */
    p_nr->page_per_block = block_size / page_size;
    p_nr->page_mask = p_nr->block_size - 1;
    p_nr->block_shift = get_shift(p_nr->block_size);

    gen_prbs15_random_data_samsung(p_nr->p_random_data_buffer, RANDOMIZER_BUFF_SIZE);

    ASSERT(IS_POWER_OF_2(RANDOMIZER_BUFF_SIZE));
    p_nr->chip_randomized = true;
    p_nr->random_data_buffer_length = RANDOMIZER_BUFF_SIZE;

    if (p_nr->chip_randomized)
        LOG_DEBUG(LOG_MOD_FLASH,"Nand Randomizer is enabled!\n");

    return RANDOMIZER_BUFF_SIZE;
}

uint32_t nand_randomizer_randomize(uint32_t         page_addr,
                      const uint8_t *p_src,
                      uint8_t       *p_dst,
                      uint32_t         length,
                      uint32_t         offset_in_page)
{
    const struct nand_randomizer_s *p_nr = n_rand;
    uint32_t block_index = page_addr >> p_nr->block_shift;

    int32_t need_set_bad_marker = false;
    uint8_t bad_marker = 0;
    uint32_t bad_marker_pos = 0;

    ASSERT(p_src);
    ASSERT(p_dst);
    ASSERT(length > 0);

    if (!p_nr->chip_randomized || !is_nand_block_randomized(page_addr, get_nand_skip_blks()))
        return 0;

    if (offset_in_page <= p_nr->page_size &&
        (offset_in_page + length) > p_nr->page_size) {
        need_set_bad_marker = true;
        bad_marker_pos = p_nr->page_size - offset_in_page;
        bad_marker = p_src[bad_marker_pos];
    }

    nand_do_randomize(page_addr, p_src, p_dst, length, offset_in_page);

    if (need_set_bad_marker)
        p_dst[bad_marker_pos] = bad_marker;

    return length;
}

/** Randomize a page (with OOB).
 *
 * Before calling it, the global randomizer must be initialized by
 * nand_randomizer_init() first.
 *
 * @param page_addr                 Address of the page (start from 0).
 * @param p_data_src                Page data source, size must be page_size.
 *                                  NULL for not randomize page data.
 * @param p_oob_src                 OOB data source, size must be oob_size.
 *                                  NULL for not randomize OOB data.
 */
uint32_t nand_randomizer_randomize_page(uint32_t         page_addr,
                           const uint8_t *p_data_src,
                           const uint8_t *p_oob_src,
                           uint8_t       *p_data_dst,
                           uint8_t       *p_oob_dst)
{
    const struct nand_randomizer_s *p_nr = n_rand;
    uint32_t block_index = page_addr >> p_nr->block_shift;
    uint32_t page_index = (page_addr & p_nr->page_mask) / p_nr->page_size;
    uint32_t randomized_length = 0;

    if (!p_nr->chip_randomized) {
        return 0;
    } else {
        LOG_DEBUG(LOG_MOD_FLASH, "Randomizing page at addr: 0x%08X (block: %u, page: %u)\n",
            page_addr, block_index, page_index);
    }

    if (p_data_src) {
        /* randomize page data  */
        DUMP_8_BYTES("DATA_SRC", p_data_src);
        nand_do_randomize(page_addr, p_data_src, p_data_dst, p_nr->page_size, 0);
        randomized_length += p_nr->page_size;
        DUMP_8_BYTES("DATA_DST", p_data_dst);
    }

    //if oob data is null or oob_size is zero, ignore this step
    if (p_oob_src && p_nr->oob_size) {
        uint8_t bad_marker = p_oob_src[0];
        /* randomize oob data   */
        DUMP_8_BYTES("OOB_SRC", p_oob_src);

        nand_do_randomize(page_addr, p_oob_src, p_oob_dst,
                     p_nr->oob_size, p_nr->page_size);
        /* we don't randomize the bad block marker  */
        p_oob_dst[0] = bad_marker;
        randomized_length += p_nr->oob_size;
        DUMP_8_BYTES("OOB_DST", p_oob_dst);
    }

    return randomized_length;
}

/** Check whether the block is randomized  */
bool is_nand_block_randomized(uint32_t addr, uint32_t skip_randomized_blks)
{
    const struct nand_randomizer_s *p_nr = n_rand;
    uint32_t block_index = addr >> p_nr->block_shift;

    LOG_DEBUG(LOG_MOD_FLASH, "Checking if block %u is randomized (skip_randomized_blks: %u) status %d\n", block_index, skip_randomized_blks, block_index < skip_randomized_blks);
    if (block_index < skip_randomized_blks)
        return false;
    else
        return true;
}

