/* SPDX-License-Identifier: GPL-2.0+ */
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

#ifndef _NAND_RANDOMIZER_H_
#define _NAND_RANDOMIZER_H_
/** Randomizer API.
 *
 * Follow the steps to use it.
 * step 1, call nand_randomizer_init() to initialize the randomizer.
 * step 2, loop calling nand_randomizer_randomize_page() or
 *         nand_randomizer_randomize() to randomize the pages.
 *
 * Take the unit test in nand_randomize.c as an example.
 *
 * Author: Yongsen Chen, YongsenChen@gmail.com
 */

#ifdef __cplusplus
extern "C"  {
#endif /* __cplusplus */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define RANDOMIZER_BUFF_SIZE 4096
#define MAX_PAGE_SIZE 8192

/** NAND Randomizer.
 */
struct nand_randomizer_s {
    int32_t  chip_randomized;

    uint32_t block_size;
    uint32_t page_size;
    uint32_t oob_size;

    uint32_t page_per_block;
    uint32_t block_shift;
    uint32_t page_mask;

    uint32_t random_data_buffer_length;
    uint8_t *p_random_data_buffer;
};

/** Check whether the NAND chip is randomized.
 *
 * @param p_chip_id                 Chip ID data.
 * @param chip_id_len               Chip ID length.
 * @param p_randomizer_buffer_length Field to return the buffer length required
 *                                  for the randomizer. NULL for not return.
 *
 * @retval 0                        Chip is not randomized.
 * @retval !0                       Chip is randomized.
 *
 * @sa nand_randomizer_init()
 */
uint32_t nand_chip_randomized(const uint8_t *p_chip_id,
                int32_t                  chip_id_len,
                uint32_t        *p_randomizer_buffer_length);

/** Initialize the global NAND randomizer.
 *
 * @param p_chip_id                 Chip ID data. If it's NULL, then it will
 *                                  use a default randomization pattern.
 * @param chip_id_len               Chip ID length.
 * @param block_size                Block size of the chip, must be power of 2.
 * @param page_size                 Page size of the chip, must be power of 2.
 * @param oob_size                  OOB size.
 * @param p_randomizer_buffer       Randomizer buffer. If it's NULL, it will
 *                                  only return the randomizer buffer length.
 * @param randomizer_buffer_length  Length of the randomizer buffer.
 *
 * @retval <0                       Invalid inputs.
 * @retval 0                        The chip is not randomized.
 * @retval >0                       Size of real valid data in random buffer.
 *
 * @sa nand_chip_randomized(), nand_randomizer_get_page()
 */
int32_t nand_randomizer_init(uint32_t block_size,
                uint32_t         page_size,
                uint32_t         oob_size);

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
 * @param p_data_dst                Randomized page data, size must be page_size.
 * @param p_oob_dst                 Randomized OOB data, size must be oob_size.
 *
 * @retval =0                       The page is not randomized.
 * @retval >0                       Size of data has been randomized, including
 *                                  both page and OOB data.
 *
 * @note If you want to randomize data in any position in a page, you should use
 *       nand_randomizer_randomize().
 *
 * @sa nand_randomizer_init(), nand_randomizer_randomize()
 */
uint32_t nand_randomizer_randomize_page(uint32_t         page_addr,
                           const uint8_t *p_data_src,
                           const uint8_t *p_oob_src,
                           uint8_t       *p_data_dst,
                           uint8_t       *p_oob_dst);

/** Randomize data in a page.
 *
 * Before calling it, the global randomizer must be initialized by
 * nand_randomizer_init() first.
 *
 * @param page_addr                 Address of the page (start from 0).
 * @param p_src                     Source data.
 * @param p_dst                     Buffer to save the randomized data.
 * @param length                    Length of the data to randomize, must not
 *                                  be larger than a page_random_data_length.
 * @param offset_in_page            Start position in the page to randomize.
 *
 * @retval <0                       Parameter input error.
 * @retval =0                       The page is not randomized.
 * @retval >0                       Size of data has been randomized.
 *
 * @sa nand_randomizer_init(), nand_randomizer_randomize_page()
 */
uint32_t nand_randomizer_randomize(uint32_t         page_addr,
                      const uint8_t *p_src,
                      uint8_t       *p_dst,
                      uint32_t         length,
                      uint32_t         offset_in_page);

/** Check whether the address is randomized  */
int32_t nand_addr_randomized(uint32_t addr);

/** Check whether the block is randomized  */
bool is_nand_block_randomized(uint32_t addr, uint32_t skip_randomized_blks);

#ifdef __cplusplus
}      /* extern "C"  */
#endif /* __cplusplus */

#endif /* _NAND_RANDOMIZER_H_ */
