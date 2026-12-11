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

/** Generate PRBS-15.
 *
 * At present, only x^15 + x^14 + 1 (0xC001) is supported.
 *
 * @ref ITU-T Recommendation O.150, 05/96
 *
 * @warning: This file is used in other places, so don't inlcude any
 *           kernel related files to it.
 *
 * Author: Yongsen Chen, YongsenChen@gmail.com
 */

/* ALGORITHM (x^15 + x^14 + 1)
 *
 * The polynomial is x^15 + x^14 + 1 (0xC001), it feedback (x15 XOR x14) as
 * the input, and output it (or its reserved bit).
 *
 *    +----------------------------------------------------------+-----NOT-->
 *    |                                                        +XOR +
 *    v                                                        |    |
 *    x1->x2->x3->x4->x5->x6->x7->x8->x9->x10->x11->x12->x13->x14->x15
 *    0   1   0   1   0   1   1   0   1   1    1    0    1    0    1
 *    ------A------   ------6------   -------7-------    -----5-----
 *
 * Here, we take seed = 0x576A(101011101101010b) as example, then the output
 * bit sequence (non-reserved) is
 *
 *      111100110111111 000101011000001 001111101000011 010000111000101 1100...
 *      ^ first output bit
 * so the byte sequence is 0xCF, 0x7E, 0xD4, 0x20, 0x5F, 0x58, 0x38, 0x3A, ...
 *
 * As the algorithm defines, only (x15 XOR x14), so we can convert it as 2
 * uint16_t do the XOR. It would get 14 bits as result. It's shown as follow.
 *      101011101101010                 -> seed = 0x576A
 *    ^  10101110110101                 -> (seed >> 1)
 *   -----------------------------------
 *      x11110011011111                 -> prbs_result: 14bits = 0x3CDF
 *
 * But unfortunately, it's not in the right bit order. The right one should be
 * 11111011001111b = 0x3ECF. There are simple way2 to make it work,
 * (1) one is reversing the result.
 *      101011101101010                 -> seed = 0x576A
 *    ^  10101110110101                 -> (seed >> 1)
 *   -----------------------------------
 *    r x11110011011111                 -> prbs_result': 14bits = 0x3CDF
 *   -----------------------------------
 *       11111011001111                 -> prbs_result: 14bits = 0x3ECF
 *
 * (2) the other is reversing the seed, then it would be correct.
 *    r 101011101101010                 -> seed = 0x576A
 *   -----------------------------------
 *      010101101110101                 -> seed_rev = reverse(seed) = 0x2B75
 *    ^  01010110111010                 -> (seed_rev >> 1)
 *   -----------------------------------
 *      x11111011001111                 -> prbs_result: 14bits = 0x3ECF
 *
 * In fact, it just like consider x15 to be y1 in the LFSR as follow.
 *    +-----------------------------------------------------------+----NOT-->
 *    |                                                         +XOR+
 *    v                                                         |   |
 *    y15->y14->y13->y12->y11->y10->y9->y8->y7->y6->y5->y4->y3->y2->y1
 *    0   1   0   1   0   1   1   0   1   1    1    0    1    0    1
 *    ----2----   ------B------   ------7-------    --------5-------
 *
 * And in order to make the algorithm more efficient, we calculate it for 2 or
 * 4 times to get 28 bits (for 32-bit processor) or 56 bits (for 64-bit processor).
 * Here, we suppose the processor is 32-bit.
 * Then, for the way (1), we get
 *
 *                    101011101101010   -> seed = 0x576A
 *    ^                10101110110101   -> (seed >> 1)
 *   -----------------------------------
 *                    x11110011011111   -> first_prbs_result_rev: 14bits
 *    | 101011101101010                 -> (seed << 14)
 *   -----------------------------------
 *      10101110110101011110011011111   -> temp = (first_prbs_result_rev & 0x3FFF) | (seed << 14)
 *    ^  1010111011010101111001101111   -> (temp >> 1)
 *                    * --> this bit should be calculated again.
 *   -----------------------------------
 *    r x1111001101111110001010110000   -> final_prbs_result_rev: 28 bits = 0xF37E2B0
 *                    110001010110000   -> next_seed = 0x62B0
 *       * the first output bit
 *   -----------------------------------
 *       0000110101000111111011001111   -> final_prbs_result: 28 bits = 0x0D47ECF
 *
 * so, here are the steps.
 * step 1, first_prbs_result_rev = seed ^ (seed >> 1);  // get 14 bits prbs
 * step 2, temp = (first_prbs_result_rev & 0x3FFF) | (seed << 14);
 * step 3, final_prbs_result_rev = (temp ^ (temp >> 1)) & 0xFFFFFFF;
 *         next_seed = final_prbs_result_rev & 0x7FFF;
 * step 4, final_prbs_result_rev = reverse(final_prbs_result_rev)
 *
 * In each loop, we need to do step 1-4.
 *
 * for way (2), we get the follow algorithm. --- Used in the code.
 *
 *    r 101011101101010                 -> seed = 0x576A
 *   -----------------------------------
 *      010101101110101                 -> seed_rev = reverse(seed) = 0x2B75
 *    ^  01010110111010                 -> (seed_rev >> 1)
 *   -----------------------------------
 *      x11111011001111                 -> first_prbs_result: 14bits
 *    |                010101101110101  -> seed_rev
 *   -----------------------------------
 *      x11111011001111010101101110101  -> temp = (first_prbs_result << 15) | seed_rev
 *    ^  x1111101100111101010110111010  -> (temp >> 1)
 *                     * --> this bit should be calculated again.
 *   -----------------------------------
 *      xx0000110101000111111011001111  -> final_prbs_result: 28 bits = 0x0D47ECF
 *    r   000011010100011               -> next_seed_rev = final_prbs_result[13..27] = 0x06A3
 *   -----------------------------------
 *        110001010110000               -> next_seed = reverse(next_seed_rev) = 0x62B0
 *
 * So, here are the steps.
 * step 1, seed_rev = reverse(seed)
 * step 2, first_prbs_result = seed_rev ^ (seed_rev >> 1);  // get 14 bits prbs
 * step 3, temp = (first_prbs_result << 15) | seed_rev;
 * step 4, final_prbs_result = (temp ^ (temp >> 1)) & 0xFFFFFFF;
 *         next_seed_rev = final_prbs_result >> (28 - 15);
 * step 5, next_seed = reverse(next_seed_rev)
 *
 * In fact, from step 2-4, we always use seed_rev, so we only need to reverse
 * the seed enter and exit the main routine. It would get better performance
 * than way (1), so we use it for the code.
 *
 * @note As the algorithm shows, if it works on a 64-bit processor, then it
 *       can loop 2 more times, so it will get 56 bits. It's good, for it's
 *       byte-aligned (7 bytes).
 *
 * The 56 bits result is: (go on with the 28 bits result)
 * xx00001101010001 11111011001111 010101101110101
 *    0000110101000 11111101100111 101010110111010
 * ---------------------------------------------------------------
 *    0001011111001 00000110101000 111111011001111 010101101110101
 *     000101111100 10000011010100 011111101100111 101010110111010
 * ---------------------------------------------------------------
 *     001110000101 10000101111100 100000110101000 111111011001111 -> 0x38585F20D47ECF
 *     001110000101 100                                            -> seed_rev = 0x1C2C
 *
 */

#ifndef ASSERT
#    define ASSERT(x)
#endif /* ASSERT */

/*
 * INCLUDES
 */
#include "prbs.h"

#define PRBS15_BITS                (15)
#define PRBS15_PROCESS_BITS            (28)
#define PRBS15_PROCESS_BYTES            (7)

#ifndef TRUE
#define TRUE                    (1)
#endif

#ifndef FALSE
#define FALSE                    (0)
#endif

/** Reverse 16 bits.
 *
 * @param n                 Data to reverse.
 *
 * @return uint16_t   The reversed data.
 *
 * @sa reverse_bit16(), reverse_bit32()
 */
static uint16_t reverse_bit16(uint16_t n)
{
    n = ((n >> 1) & 0x5555) | ((n << 1) & 0xaaaa);
    n = ((n >> 2) & 0x3333) | ((n << 2) & 0xcccc);
    n = ((n >> 4) & 0x0f0f) | ((n << 4) & 0xf0f0);
    n = ((n >> 8) & 0x00ff) | ((n << 8) & 0xff00);

    return n;
}

/** Get 28 bits PRBS from the reserved seed (seed_rev).
 *
 * It handles step 2-4 in the algorithm.
 * And it would be called by prbs15_next_7_bytes().
 *
 * @param seed_rev          The input 15bit reversed seed.
 * @param next_seed_rev     Field to return the next reversed seed.
 *
 * @return uint32_t    The 28 bits PRBS, in bit0-27.
 *
 * @sa prbs15_next_7_bytes()
 */
static uint32_t prbs15_next_28_bits(uint16_t seed_rev,
                    uint16_t *next_seed_rev)
{
    uint32_t prbs_result, temp;

    prbs_result = seed_rev ^ (seed_rev >> 1);

    temp = (prbs_result << PRBS15_BITS) | seed_rev;

    prbs_result = (temp ^ (temp >> 1)) & 0xFFFFFFF; /* results is 28 bits   */

    if (next_seed_rev) {
        *next_seed_rev = (uint16_t)(prbs_result >>
            (PRBS15_PROCESS_BITS - PRBS15_BITS));
    }

    return prbs_result;
}

/** Gets 7 bytes PRBS from the seed, and return new seed for next loop.
 *
 * For prbs15_next_28_bits() only gets 28 bits, so we will call it twice to get
 * 56 bits, so it can be byte-aligned (7 bytes).
 *
 * @param seed_rev          The input reversed seed.
 * @param buf               Buffer to return the 7 bytes PRBS.
 * @param reserve_output    Whether to reserve the output.
 *
 * @return uint16_t   Next reserved seed.
 *
 * @sa prbs15_next_28_bits()
 */
static uint16_t prbs15_next_7_bytes(uint16_t  seed_rev,
                      uint8_t   buf[PRBS15_PROCESS_BYTES],
                      int32_t       reserve_output)
{
    uint16_t next_seed;
    uint32_t prbs_bits_0_27, prbs_bits_28_55;

    prbs_bits_0_27 = prbs15_next_28_bits(seed_rev, &next_seed);
    prbs_bits_28_55 = prbs15_next_28_bits(next_seed, &next_seed);

    if (reserve_output) {
        prbs_bits_0_27 = ~prbs_bits_0_27;
        prbs_bits_28_55 = ~prbs_bits_28_55;
    }

    buf[0]  = 0xFF & (prbs_bits_0_27);
    buf[1]  = 0xFF & (prbs_bits_0_27 >> 8);
    buf[2]  = 0xFF & (prbs_bits_0_27 >> 16);
    /* buf[3] is 24..27 | 28..31                                            */
    buf[3]  = (prbs_bits_0_27 >> 24) | (0xFF & (prbs_bits_28_55 << 4));
    buf[4]  = 0xFF & (prbs_bits_28_55 >> 4);
    buf[5]  = 0xFF & (prbs_bits_28_55 >> 12);
    buf[6]  = 0xFF & (prbs_bits_28_55 >> 20);

    return next_seed;
}

/*
 * PUBLIC FUNCTIONS
 */

uint16_t prbs15_gen(uint16_t polynomial,
              uint16_t seed,
              uint8_t *buf,
              int32_t      length,
              int32_t      reverse_output)
{
    uint16_t seed_rev;

    if (polynomial == PRBS_POLYNOMIAL_DEFAULT)
        polynomial = 0xC001;

    ASSERT((polynomial == 0xC001) &&        /* only support 0xC001          */
        ((seed & 0x8000) == 0) &&    /* seed should only get 15 bits */
        buf && (length > 0));

    seed_rev = reverse_bit16(seed);
    seed_rev >>= 1;                         /* only 15 bits in the buffer   */

    while (length > 0) {
        if (length >= PRBS15_PROCESS_BYTES) {
            seed_rev = prbs15_next_7_bytes(seed_rev, buf, reverse_output);
            buf += PRBS15_PROCESS_BYTES;
            length -= PRBS15_PROCESS_BYTES;
        } else {
            /* If the buf is not enough to do prbs15_next_7_bytes(), then we
             * buffer the data, then copy to buf[].
             */
            int32_t i;
            uint8_t cur_prbs_buf[PRBS15_PROCESS_BYTES];

            seed_rev = prbs15_next_7_bytes(seed_rev, cur_prbs_buf, reverse_output);

            for (i = 0; i < length; i++)
                buf[i] = cur_prbs_buf[i];

            length = 0;
        }
    }

    /* reverse the seed_rev                                                 */
    seed = reverse_bit16(seed_rev);
    seed >>= 1;                             /* only 15 bits in the buffer   */

    return seed;
}
