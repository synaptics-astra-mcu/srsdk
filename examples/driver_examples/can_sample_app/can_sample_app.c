/**
* SPDX-License-Identifier: Apache-2.0
*
* Copyright 2026 Synaptics Incorporated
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
 * \file	can_sample_app.c
 *
 * \brief	CAN Driver sample application
 */
/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>
#include "can_sample_app.h"
#include "hw_init.h"
#include "logger.h"
#include "task.h"

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/

/**
 * \brief Expected frame description used by loopback-style CAN sample tests.
 */
typedef struct {
    uint32_t expected_id;
    uint8_t expected_dlc;
    bool is_extended;
    bool is_fd;
    bool is_rtr;
    bool expect_brs;
    bool expect_esi;
    bool skip_payload_check;
} can_loopback_test_desc_t;

/**
 * \brief Shared transfer result captured by CAN sample TX/RX callbacks.
 */
typedef struct {
    volatile bool tx_done;
    volatile bool rx_done;
    volatile can_transfer_status_en tx_status;
    can_rx_frame_t rx_frame;
} can_loopback_result_t;

/**
 * \brief Result storage for functional coverage tests that keep multiple RX
 * filters installed at the same time.
 */
typedef struct {
    volatile uint8_t rx_count[CONFIG_APP_CAN_MULTI_FILTER_COUNT];
    can_rx_frame_t rx_frame[CONFIG_APP_CAN_MULTI_FILTER_COUNT];
} can_multi_filter_result_t;

/*******************************************************************************
*                            Variable Definitions
*******************************************************************************/

static const uint32_t can_classic_std_test_ids[] = {
    CONFIG_APP_CAN_CLASSIC_SWEEP_STD_ID0,
    CONFIG_APP_CAN_CLASSIC_SWEEP_STD_ID1,
    CONFIG_APP_CAN_CLASSIC_SWEEP_STD_ID2,
    CONFIG_APP_CAN_CLASSIC_SWEEP_STD_ID3
};

static const uint32_t can_classic_ext_test_ids[] = {
    CONFIG_APP_CAN_CLASSIC_SWEEP_EXT_ID0,
    CONFIG_APP_CAN_CLASSIC_SWEEP_EXT_ID1,
    CONFIG_APP_CAN_CLASSIC_SWEEP_EXT_ID2,
    CONFIG_APP_CAN_CLASSIC_SWEEP_EXT_ID3
};

static const uint32_t can_test_payload_words[] = {
    CONFIG_APP_CAN_TEST_PAYLOAD_WORD0,
    CONFIG_APP_CAN_TEST_PAYLOAD_WORD1,
    CONFIG_APP_CAN_TEST_PAYLOAD_WORD2,
    CONFIG_APP_CAN_TEST_PAYLOAD_WORD3
};

static const can_instance_en can_instance = CAN1;
static const can_instance_en can_tx_instance = CAN0;
static const can_instance_en can_rx_instance = CAN1;
static can_loopback_result_t can_loopback_result;
static can_loopback_result_t can_dual_instance_result;
static can_multi_filter_result_t can_multi_filter_result;
static bool can_instance_initialized;
static bool can_tx_instance_initialized;
static bool can_rx_instance_initialized;
static bool can_dual_instance_external_mode;

static StaticTask_t xTaskBufferCan;
static StackType_t xStackCan[(CONFIG_APP_CAN_TASK_STACK_MULTIPLIER * configMINIMAL_STACK_SIZE)];

/*******************************************************************************
*                           Function Definitions
*******************************************************************************/
can_status_en dual_instance_tx_rx_test(void);

/**
 * \brief Return the active CAN sample test case name.
 *
 * \return Pointer to a printable string describing the selected test case.
 */
static const char *can_test_case_name(void)
{
#if CONFIG_APP_CAN_TEST_CASE_LOOPBACK_TX
    return "LOOPBACK_CLASSIC";
#elif CONFIG_APP_CAN_TEST_CASE_LOOPBACK_FD
    return "LOOPBACK_FD";
#elif CONFIG_APP_CAN_TEST_CASE_CLASSIC_RTR_STD_EXT
    return "CLASSIC_RTR_LOOPBACK";
#elif CONFIG_APP_CAN_TEST_CASE_SCHEDULED_TX_LOOPBACK
    return "SCHEDULED_TX_LOOPBACK";
#elif CONFIG_APP_CAN_TEST_CASE_RX_ACCEPT_ALL_LOOPBACK
    return "RX_ACCEPT_ALL_LOOPBACK";
#elif CONFIG_APP_CAN_TEST_CASE_DUAL_INSTANCE_TX_RX
    return "DUAL_INSTANCE_TX_RX";
#elif CONFIG_APP_CAN_TEST_CASE_FUNCTIONAL_COVERAGE
    return "FUNCTIONAL_COVERAGE";
#else
    return "UNKNOWN";
#endif
}

/**
 * \brief Return the configured loopback frame variant name.
 *
 * \return Constant string describing the active loopback frame variant.
 */
static const char *can_loopback_variant_name(void)
{
#if CONFIG_APP_CAN_TEST_CASE_LOOPBACK_TX
#if CONFIG_APP_CAN_CLASSIC_LOOPBACK_VARIANT_DLC_SWEEP
#if CONFIG_APP_CAN_CLASSIC_LOOPBACK_FRAME_EXTENDED
    return "CLASSIC_EXTENDED_DLC_SWEEP";
#else
    return "CLASSIC_STANDARD_DLC_SWEEP";
#endif
#else
#if CONFIG_APP_CAN_CLASSIC_LOOPBACK_FRAME_EXTENDED
    return "CLASSIC_EXTENDED_SINGLE";
#else
    return "CLASSIC_STANDARD_SINGLE";
#endif
#endif
#elif CONFIG_APP_CAN_TEST_CASE_LOOPBACK_FD
#if CONFIG_APP_CAN_FD_LOOPBACK_VARIANT_MATRIX
#if CONFIG_APP_CAN_ENABLE_FD_WITHOUT_SBC
#if CONFIG_APP_CAN_FD_LOOPBACK_FRAME_EXTENDED
    return "FD_BOSCH_EXTENDED_MATRIX";
#else
    return "FD_BOSCH_STANDARD_MATRIX";
#endif
#else
#if CONFIG_APP_CAN_FD_LOOPBACK_FRAME_EXTENDED
    return "FD_ISO_EXTENDED_MATRIX";
#else
    return "FD_ISO_STANDARD_MATRIX";
#endif
#endif
#else
#if CONFIG_APP_CAN_ENABLE_FD_WITHOUT_SBC
#if CONFIG_APP_CAN_FD_LOOPBACK_FRAME_EXTENDED
    return "FD_BOSCH_EXTENDED_SINGLE";
#else
    return "FD_BOSCH_STANDARD_SINGLE";
#endif
#else
#if CONFIG_APP_CAN_FD_LOOPBACK_FRAME_EXTENDED
    return "FD_ISO_EXTENDED_SINGLE";
#else
    return "FD_ISO_STANDARD_SINGLE";
#endif
#endif
#endif
#else
    return "N/A";
#endif
}

/**
 * \brief Return the configured dual-instance transfer coverage name.
 *
 * \return Constant string describing the active dual-instance variant.
 */
static const char *can_dual_instance_variant_name(void)
{
#if CONFIG_APP_CAN_TEST_CASE_FUNCTIONAL_COVERAGE
    return "MATRIX";
#elif CONFIG_APP_CAN_TEST_CASE_DUAL_INSTANCE_TX_RX
#if CONFIG_APP_CAN_DUAL_INSTANCE_VARIANT_MATRIX
    return "MATRIX";
#else
    return "SINGLE_FRAME";
#endif
#else
    return "N/A";
#endif
}

/**
 * \brief Convert split CAN timestamp words into a 64-bit value.
 *
 * \param timestamp_low  Lower 32 bits of timestamp.
 * \param timestamp_high Higher 32 bits of timestamp.
 *
 * \return Combined 64-bit timestamp value.
 */
static inline uint64_t can_timestamp_to_u64(uint32_t timestamp_low, uint32_t timestamp_high)
{
    return ((uint64_t)timestamp_high << 32) | timestamp_low;
}

/**
 * \brief Extract CAN identifier from a received frame.
 *
 * \param frame Pointer to the received frame.
 *
 * \return Decoded standard or extended CAN identifier.
 */
static uint32_t can_get_rx_id(const can_rx_frame_t *frame)
{
    uint32_t can_id;

    if (frame->header.classic.is_extended != 0u) {
        can_id = ((frame->header.classic.id_0_6 |
                  (frame->header.classic.id_7_10 << CONFIG_APP_CAN_STD_ID_UPPER_SHIFT)) << CONFIG_APP_CAN_EXT_ID_STD_SHIFT) |
                 frame->header.classic.ext_id;
    } else {
        can_id = frame->header.classic.id_0_6 |
                 (frame->header.classic.id_7_10 << CONFIG_APP_CAN_STD_ID_UPPER_SHIFT);
    }

    return can_id;
}

/**
 * \brief Convert a CAN FD DLC code to data length in bytes.
 *
 * \param dlc Raw CAN FD DLC code.
 *
 * \return Payload length in bytes.
 */
static uint8_t can_fd_dlc_to_bytes(uint8_t dlc)
{
    static const uint8_t fd_dlc_lookup[CONFIG_APP_CAN_FD_DLC_CODE_COUNT] = {
        CONFIG_APP_CAN_FD_DLC_BYTES_0,
        CONFIG_APP_CAN_FD_DLC_BYTES_1,
        CONFIG_APP_CAN_FD_DLC_BYTES_2,
        CONFIG_APP_CAN_FD_DLC_BYTES_3,
        CONFIG_APP_CAN_FD_DLC_BYTES_4,
        CONFIG_APP_CAN_FD_DLC_BYTES_5,
        CONFIG_APP_CAN_FD_DLC_BYTES_6,
        CONFIG_APP_CAN_FD_DLC_BYTES_7,
        CONFIG_APP_CAN_FD_DLC_BYTES_8,
        CONFIG_APP_CAN_FD_DLC_BYTES_9,
        CONFIG_APP_CAN_FD_DLC_BYTES_10,
        CONFIG_APP_CAN_FD_DLC_BYTES_11,
        CONFIG_APP_CAN_FD_DLC_BYTES_12,
        CONFIG_APP_CAN_FD_DLC_BYTES_13,
        CONFIG_APP_CAN_FD_DLC_BYTES_14,
        CONFIG_APP_CAN_FD_DLC_BYTES_15
    };

    if (dlc < CONFIG_APP_CAN_FD_DLC_CODE_COUNT) {
        return fd_dlc_lookup[dlc];
    }

    return 0u;
}

/**
 * \brief Return the received frame DLC.
 *
 * \param frame Pointer to the received frame.
 *
 * \return Received DLC value.
 */
static uint8_t can_get_rx_dlc(const can_rx_frame_t *frame)
{
    if (!frame) {
        return 0u;
    }

    if (frame->header.classic.frame_type == CAN_RX_FRAME_TYPE_FD) {
        return can_fd_dlc_to_bytes((uint8_t)frame->header.fd.dlc);
    }

    return (uint8_t)frame->header.classic.dlc;
}

/**
 * \brief Format a payload into a printable hexadecimal byte string.
 *
 * \param data       Pointer to the payload bytes.
 * \param data_len   Number of bytes to print.
 * \param text       Output text buffer.
 * \param text_size  Size of the output text buffer.
 */
static void can_format_payload(const uint8_t *data, uint8_t data_len,
                               char *text, size_t text_size)
{
    size_t offset;
    uint8_t i;
    int written;

    if (!text || (text_size == 0u)) {
        return;
    }

    text[0] = '\0';
    offset = 0u;

    for (i = 0u; i < data_len; i++) {
        written = snprintf(&text[offset], text_size - offset,
                           (i == 0u) ? "%02X" : " %02X", data[i]);
        if ((written < 0) || ((size_t)written >= (text_size - offset))) {
            break;
        }

        offset += (size_t)written;
    }
}

/**
 * \brief Fill a CAN frame payload with the sample-app test pattern.
 *
 * \param data Pointer to the payload buffer.
 * \param data_len Number of bytes to copy.
 */
static void can_fill_test_payload(uint8_t *data, uint8_t data_len)
{
    uint32_t word;
    uint8_t i;

    if (!data || (data_len == 0u)) {
        return;
    }

    for (i = 0u; i < data_len; i++) {
        word = can_test_payload_words[(i / sizeof(uint32_t)) %
                                      (sizeof(can_test_payload_words) /
                                       sizeof(can_test_payload_words[0]))];
        data[i] = (uint8_t)(word >> ((i % sizeof(uint32_t)) * CHAR_BIT));
    }
}

/**
 * \brief Populate the CAN identifier fields in a transmit frame.
 *
 * \param frame Pointer to the transmit frame.
 * \param can_id CAN identifier value.
 * \param is_extended true for a 29-bit ID, false for an 11-bit ID.
 */
static void can_set_tx_id(can_tx_frame_t *frame, uint32_t can_id, bool is_extended)
{
    frame->header.signal_desc.fields.ide = is_extended ? CAN_ID_EXTENDED : CAN_ID_STANDARD;
    if (is_extended) {
        frame->header.signal_desc.fields.id = (can_id >> CONFIG_APP_CAN_EXT_ID_STD_SHIFT) & CAN_STD_ID_MASK;
        frame->header.ext_id = can_id & CONFIG_APP_CAN_EXT_ID_LOW_MASK;
    } else {
        frame->header.signal_desc.fields.id = can_id & CAN_STD_ID_MASK;
        frame->header.ext_id = 0u;
    }
}

/**
 * \brief Initialize a loopback test descriptor with the expected frame shape.
 *
 * \param desc Pointer to the descriptor to initialize.
 * \param can_id Expected CAN identifier.
 * \param dlc Expected payload length in bytes.
 * \param is_extended true for an extended-ID frame.
 * \param is_fd true for a CAN FD frame.
 * \param is_rtr true for a remote frame.
 * \param expect_brs Expected BRS flag for FD frames.
 * \param expect_esi Expected ESI flag for FD frames.
 * \param skip_payload_check true to skip payload compare.
 */
static void can_init_loopback_desc(can_loopback_test_desc_t *desc, uint32_t can_id, uint8_t dlc,
                                   bool is_extended, bool is_fd, bool is_rtr, bool expect_brs,
                                   bool expect_esi, bool skip_payload_check)
{
    memset(desc, 0, sizeof(*desc));
    desc->expected_id = can_id;
    desc->expected_dlc = dlc;
    desc->is_extended = is_extended;
    desc->is_fd = is_fd;
    desc->is_rtr = is_rtr;
    desc->expect_brs = expect_brs;
    desc->expect_esi = expect_esi;
    desc->skip_payload_check = skip_payload_check;
}

/**
 * \brief Initialize a receive filter.
 *
 * \param filter Pointer to the filter to initialize.
 * \param can_id Filter identifier.
 * \param mask Filter mask.
 */
static void can_prepare_filter(can_rx_filter_t *filter, uint32_t can_id, uint32_t mask)
{
    memset(filter, 0, sizeof(*filter));
    filter->id = can_id;
    filter->mask = mask;
    if (mask == CAN_EXT_ID_MASK) {
        filter->flags = CAN_FILTER_IDE;
    }
}

/**
 * \brief Prepare a Classical CAN frame.
 *
 * \param frame Pointer to the frame to initialize.
 * \param can_id CAN identifier.
 * \param is_extended true for an extended-ID frame.
 * \param dlc Classical CAN payload length in bytes.
 * \param is_rtr true for a remote frame.
 */
static void can_prepare_classic_frame(can_tx_frame_t *frame, uint32_t can_id, bool is_extended,
                                      uint8_t dlc, bool is_rtr)
{
    memset(frame, 0, sizeof(*frame));
    frame->header.signal_desc.fields.frame_type = CAN_FRAME_CLASSIC;
    frame->header.signal_desc.fields.dlc = dlc;
    frame->header.signal_desc.fields.rtr = is_rtr ? CAN_FRAME_REMOTE : CAN_FRAME_DATA;
    can_set_tx_id(frame, can_id, is_extended);
    can_fill_test_payload(frame->data, dlc);
}

/**
 * \brief Prepare a CAN FD frame.
 *
 * \param frame Pointer to the frame to initialize.
 * \param can_id CAN identifier.
 * \param is_extended true for an extended-ID frame.
 * \param data_len Payload length in bytes.
 * \param brs true to enable bit-rate switch.
 * \param esi true to set ESI.
 */
static void can_prepare_fd_frame(can_tx_frame_t *frame, uint32_t can_id, bool is_extended,
                                 uint8_t data_len, bool brs, bool esi)
{
    memset(frame, 0, sizeof(*frame));
    frame->header.signal_desc.fields.frame_type = CAN_FRAME_FD;
    frame->header.signal_desc.fields.dlc = data_len;
    frame->header.signal_desc.fields.rtr = CAN_FRAME_DATA;
    frame->header.signal_desc.fields.brs = brs ? 1u : 0u;
    frame->header.signal_desc.fields.esi = esi ? 1u : 0u;
    can_set_tx_id(frame, can_id, is_extended);
    can_fill_test_payload(frame->data, data_len);
}

/**
 * \brief Prepare the selected loopback frame and matching RX filter.
 *
 * \param frame Pointer to the frame to initialize.
 * \param filter Pointer to the RX filter to initialize.
 * \param desc Pointer to the loopback test description to initialize.
 */
static void can_prepare_loopback_frame(can_tx_frame_t *frame, can_rx_filter_t *filter,
                                       can_loopback_test_desc_t *desc)
{
#if CONFIG_APP_CAN_TEST_CASE_LOOPBACK_TX
#if CONFIG_APP_CAN_CLASSIC_LOOPBACK_FRAME_EXTENDED
    can_prepare_classic_frame(frame, CONFIG_APP_CAN_CLASSIC_EXT_TEST_ID, true,
                              CAN_MAX_DATA_LENGTH_CLASSIC, false);
    can_init_loopback_desc(desc, CONFIG_APP_CAN_CLASSIC_EXT_TEST_ID,
                           CAN_MAX_DATA_LENGTH_CLASSIC,
                           true, false, false, false, false, false);
    can_prepare_filter(filter, CONFIG_APP_CAN_CLASSIC_EXT_TEST_ID, CAN_EXT_ID_MASK);
#else
    can_prepare_classic_frame(frame, CONFIG_APP_CAN_CLASSIC_STD_TEST_ID, false,
                              CAN_MAX_DATA_LENGTH_CLASSIC, false);
    can_init_loopback_desc(desc, CONFIG_APP_CAN_CLASSIC_STD_TEST_ID,
                           CAN_MAX_DATA_LENGTH_CLASSIC,
                           false, false, false, false, false, false);
    can_prepare_filter(filter, CONFIG_APP_CAN_CLASSIC_STD_TEST_ID, CAN_STD_ID_MASK);
#endif
#elif CONFIG_APP_CAN_TEST_CASE_LOOPBACK_FD
#if CONFIG_APP_CAN_FD_LOOPBACK_FRAME_EXTENDED
    can_prepare_fd_frame(frame, CONFIG_APP_CAN_CLASSIC_EXT_TEST_ID, true,
                         CONFIG_APP_CAN_FD_TEST_DLC, true, false);
    can_init_loopback_desc(desc, CONFIG_APP_CAN_CLASSIC_EXT_TEST_ID,
                           CONFIG_APP_CAN_FD_TEST_DLC,
                           true, true, false, true, false, false);
    can_prepare_filter(filter, CONFIG_APP_CAN_CLASSIC_EXT_TEST_ID, CAN_EXT_ID_MASK);
#else
    can_prepare_fd_frame(frame, CONFIG_APP_CAN_FD_TEST_ID, false,
                         CONFIG_APP_CAN_FD_TEST_DLC, true, false);
    can_init_loopback_desc(desc, CONFIG_APP_CAN_FD_TEST_ID,
                           CONFIG_APP_CAN_FD_TEST_DLC,
                           false, true, false, true, false, false);
    can_prepare_filter(filter, CONFIG_APP_CAN_FD_TEST_ID, CAN_STD_ID_MASK);
#endif
#else
    can_prepare_classic_frame(frame, CONFIG_APP_CAN_CLASSIC_STD_TEST_ID, false,
                              CAN_MAX_DATA_LENGTH_CLASSIC, false);
    can_init_loopback_desc(desc, CONFIG_APP_CAN_CLASSIC_STD_TEST_ID,
                           CAN_MAX_DATA_LENGTH_CLASSIC,
                           false, false, false, false, false, false);
    can_prepare_filter(filter, CONFIG_APP_CAN_CLASSIC_STD_TEST_ID, CAN_STD_ID_MASK);
#endif
}

#if CONFIG_APP_CAN_TEST_CASE_DUAL_INSTANCE_TX_RX && !CONFIG_APP_CAN_DUAL_INSTANCE_VARIANT_MATRIX
/**
 * \brief Prepare a Classical CAN frame for two-instance transfer validation.
 *
 * \param frame Pointer to the frame to initialize.
 * \param filter Pointer to the RX filter to initialize.
 * \param desc Pointer to the transfer test description to initialize.
 */
static void can_prepare_dual_instance_frame(can_tx_frame_t *frame, can_rx_filter_t *filter,
                                            can_loopback_test_desc_t *desc)
{
    can_prepare_classic_frame(frame, CONFIG_APP_CAN_DUAL_INSTANCE_TEST_STD_ID, false,
                              CONFIG_APP_CAN_DUAL_INSTANCE_TEST_DLC, false);
    can_init_loopback_desc(desc, CONFIG_APP_CAN_DUAL_INSTANCE_TEST_STD_ID,
                           CONFIG_APP_CAN_DUAL_INSTANCE_TEST_DLC,
                           false, false, false, false, false, false);
    can_prepare_filter(filter, CONFIG_APP_CAN_DUAL_INSTANCE_TEST_STD_ID, CAN_STD_ID_MASK);
}
#endif

/**
 * \brief Log a formatted TX/RX payload mismatch.
 *
 * \param tx_data Pointer to expected transmit payload bytes.
 * \param rx_data Pointer to received payload bytes.
 * \param data_len Number of payload bytes to print.
 */
static void can_log_payload_mismatch(const uint8_t *tx_data, const uint8_t *rx_data,
                                     uint8_t data_len)
{
    char tx_payload_text[(CAN_MAX_DATA_LENGTH * CONFIG_APP_CAN_PAYLOAD_TEXT_BYTES_PER_BYTE) +
                         CONFIG_APP_CAN_STRING_TERMINATOR_BYTES];
    char rx_payload_text[(CAN_MAX_DATA_LENGTH * CONFIG_APP_CAN_PAYLOAD_TEXT_BYTES_PER_BYTE) +
                         CONFIG_APP_CAN_STRING_TERMINATOR_BYTES];

    can_format_payload(tx_data, data_len, tx_payload_text, sizeof(tx_payload_text));
    can_format_payload(rx_data, data_len, rx_payload_text, sizeof(rx_payload_text));
    LOG_ERROR(LOG_MOD_CAN, "Loopback RX payload mismatch: tx=%s rx=%s\r\n",
              tx_payload_text, rx_payload_text);
}

/**
 * \brief Validate the received frame against the expected descriptor.
 *
 * \param rx_frame Pointer to the received frame.
 * \param tx_frame Pointer to the transmitted frame.
 * \param desc Pointer to the expected descriptor.
 *
 * \return CAN_OK on success, otherwise CAN_ERROR_RX_FAILED.
 */
static can_status_en can_validate_loopback_frame(const can_rx_frame_t *rx_frame,
                                                 const can_tx_frame_t *tx_frame,
                                                 const can_loopback_test_desc_t *desc)
{
    uint32_t rx_id;
    uint8_t rx_dlc;
    bool is_extended;
    bool is_fd;
    bool is_rtr;
    bool brs;
    bool esi;

    rx_id = can_get_rx_id(rx_frame);
    is_extended = (rx_frame->header.classic.is_extended != 0u);
    is_fd = (rx_frame->header.classic.frame_type == CAN_RX_FRAME_TYPE_FD);
    is_rtr = (rx_frame->header.classic.is_rtr != 0u);
    brs = is_fd && (rx_frame->header.fd.brs != 0u);
    esi = is_fd && (rx_frame->header.fd.esi != 0u);

    if (rx_id != desc->expected_id) {
        LOG_ERROR(LOG_MOD_CAN, "Loopback RX ID mismatch: expected 0x%08X got 0x%08X\r\n",
                  desc->expected_id, rx_id);
        return CAN_ERROR_RX_FAILED;
    }

    if (is_extended != desc->is_extended) {
        LOG_ERROR(LOG_MOD_CAN, "Loopback RX IDE mismatch: expected %u got %u\r\n",
                  desc->is_extended, is_extended);
        return CAN_ERROR_RX_FAILED;
    }

    if (is_fd != desc->is_fd) {
        LOG_ERROR(LOG_MOD_CAN, "Loopback RX frame-type mismatch: expected %u got %u\r\n",
                  desc->is_fd, is_fd);
        return CAN_ERROR_RX_FAILED;
    }

    if (is_rtr != desc->is_rtr) {
        LOG_ERROR(LOG_MOD_CAN, "Loopback RX RTR mismatch: expected %u got %u\r\n",
                  desc->is_rtr, is_rtr);
        return CAN_ERROR_RX_FAILED;
    }

    rx_dlc = can_get_rx_dlc(rx_frame);
    if (rx_dlc != desc->expected_dlc) {
        LOG_ERROR(LOG_MOD_CAN, "Loopback RX DLC mismatch: expected %u got %u\r\n",
                  desc->expected_dlc, rx_dlc);
        return CAN_ERROR_RX_FAILED;
    }

    if (desc->is_fd && (brs != desc->expect_brs)) {
        LOG_ERROR(LOG_MOD_CAN, "Loopback RX BRS mismatch: expected %u got %u\r\n",
                  desc->expect_brs, brs);
        return CAN_ERROR_RX_FAILED;
    }

    if (desc->is_fd && (esi != desc->expect_esi)) {
        LOG_ERROR(LOG_MOD_CAN, "Loopback RX ESI mismatch: expected %u got %u\r\n",
                  desc->expect_esi, esi);
        return CAN_ERROR_RX_FAILED;
    }

    if (!desc->skip_payload_check) {
        if (memcmp(rx_frame->data, tx_frame->data, desc->expected_dlc) != 0) {
            can_log_payload_mismatch(tx_frame->data, rx_frame->data, desc->expected_dlc);
            return CAN_ERROR_RX_FAILED;
        }
    }

    return CAN_OK;
}

/**
 * \brief Wait for TX completion and optionally RX callback completion.
 *
 * \param label Printable test-step label.
 * \param result Pointer to the callback result state.
 * \param wait_for_rx true to wait for RX callback completion.
 *
 * \return CAN_OK on success or an error code on failure.
 */
static can_status_en can_wait_for_transfer(const char *label,
                                           const can_loopback_result_t *result,
                                           bool wait_for_rx)
{
    TickType_t start_ticks;

    start_ticks = xTaskGetTickCount();
    while ((!result->tx_done || (wait_for_rx && !result->rx_done)) &&
           ((xTaskGetTickCount() - start_ticks) <
            pdMS_TO_TICKS(CONFIG_APP_CAN_LOOPBACK_TIMEOUT_MS))) {
        vTaskDelay(pdMS_TO_TICKS(CONFIG_APP_CAN_POLL_INTERVAL_MS));
    }

    if (!result->tx_done) {
        LOG_ERROR(LOG_MOD_CAN, "%s: TX callback timeout\r\n", label);
        return CAN_ERROR_TIMEOUT;
    }

    if (result->tx_status != CAN_TRANSFER_DONE) {
        LOG_ERROR(LOG_MOD_CAN, "%s: TX failed, transfer status = %u\r\n",
                  label, (uint32_t)result->tx_status);
        return CAN_ERROR_TX_FAILED;
    }

    if (wait_for_rx && !result->rx_done) {
        LOG_ERROR(LOG_MOD_CAN, "%s: RX callback timeout\r\n", label);
        return CAN_ERROR_RX_FAILED;
    }

    return CAN_OK;
}

/**
 * \brief Prepare a scheduled transmit timestamp relative to the current CAN clock.
 *
 * \param schedule_time Pointer to the schedule structure to initialize.
 * \param delay_us Delay from now in microseconds.
 *
 * \return CAN_OK on success or an error code on failure.
 */
static can_status_en can_prepare_schedule_time(can_tx_schedule_time_t *schedule_time,
                                               uint32_t delay_us)
{
    can_status_en status;
    uint32_t timestamp_low;
    uint32_t timestamp_high;
    uint32_t timestamp_resolution_ns;
    uint64_t current_timestamp;
    uint64_t delay_ticks;
    uint64_t delay_ns;

    status = can_get_timestamp(can_instance, &timestamp_low, &timestamp_high,
                               &timestamp_resolution_ns);
    if (status != CAN_OK) {
        LOG_ERROR(LOG_MOD_CAN, "can_get_timestamp failed for scheduled TX, status = %d\r\n",
                  status);
        return status;
    }

    if (timestamp_resolution_ns == 0u) {
        LOG_ERROR(LOG_MOD_CAN, "CAN timestamp resolution is zero, cannot schedule TX\r\n");
        return CAN_ERROR_PARAMETER;
    }

    delay_ns = (uint64_t)delay_us * 1000ULL;
    delay_ticks = (delay_ns + timestamp_resolution_ns - 1ULL) /
                  timestamp_resolution_ns;
    if (delay_ticks == 0ULL) {
        delay_ticks = 1ULL;
    }

    current_timestamp = can_timestamp_to_u64(timestamp_low, timestamp_high);
    current_timestamp += delay_ticks;
    schedule_time->timestamp_low = (uint32_t)current_timestamp;
    schedule_time->timestamp_high = (uint32_t)(current_timestamp >> 32);

    return CAN_OK;
}

/**
 * \brief Wait until the CAN timestamp reaches a scheduled target time.
 *
 * \param schedule_time Pointer to the target timestamp.
 *
 * \return CAN_OK when the target time is reached, or an error code on timeout.
 */
static can_status_en can_wait_until_schedule_time(const can_tx_schedule_time_t *schedule_time)
{
    TickType_t start_ticks;
    uint64_t target_timestamp;
    uint64_t current_timestamp;
    uint32_t timestamp_low;
    uint32_t timestamp_high;
    can_status_en status;

    if (!schedule_time) {
        return CAN_ERROR_PARAMETER;
    }

    target_timestamp = ((uint64_t)schedule_time->timestamp_high << 32) |
                       schedule_time->timestamp_low;
    start_ticks = xTaskGetTickCount();

    do {
        status = can_get_timestamp(can_instance, &timestamp_low, &timestamp_high, NULL);
        if (status != CAN_OK) {
            LOG_ERROR(LOG_MOD_CAN,
                      "can_get_timestamp failed while waiting for scheduled TX, status = %d\r\n",
                      status);
            return status;
        }

        current_timestamp = can_timestamp_to_u64(timestamp_low, timestamp_high);
        if (current_timestamp >= target_timestamp) {
            return CAN_OK;
        }

        vTaskDelay(pdMS_TO_TICKS(CONFIG_APP_CAN_POLL_INTERVAL_MS));
    } while ((xTaskGetTickCount() - start_ticks) <
             pdMS_TO_TICKS(CONFIG_APP_CAN_LOOPBACK_TIMEOUT_MS));

    LOG_ERROR(LOG_MOD_CAN,
              "Timed out waiting for CAN timestamp 0x%08X_%08X\r\n",
              schedule_time->timestamp_high, schedule_time->timestamp_low);

    return CAN_ERROR_TIMEOUT;
}

/**
 * \brief CAN TX completion callback used by the loopback sample test.
 *
 * \param user_data Application callback context, unused.
 * \param status    Transfer completion status.
 */
static void can_loopback_tx_callback(void *user_data, can_transfer_status_en status)
{
    (void)user_data;

    can_loopback_result.tx_done = true;
    can_loopback_result.tx_status = status;

}

/**
 * \brief CAN RX callback used by the loopback sample test.
 *
 * \param user_data Application callback context, unused.
 * \param frame     Received frame pointer.
 */
static void can_loopback_rx_callback(void *user_data, const can_rx_frame_t *frame)
{
    (void)user_data;

    if (!frame) {
        return;
    }

    memcpy(&can_loopback_result.rx_frame, frame, sizeof(can_loopback_result.rx_frame));
    can_loopback_result.rx_done = true;

}

/**
 * \brief CAN RX callback used by multi-filter coverage.
 *
 * \param user_data Filter index encoded as a pointer-sized integer.
 * \param frame     Received frame pointer.
 */
static void can_multi_filter_rx_callback(void *user_data, const can_rx_frame_t *frame)
{
    uintptr_t filter_index;

    if (!frame) {
        return;
    }

    filter_index = (uintptr_t)user_data;
    if (filter_index >= sizeof(can_multi_filter_result.rx_count) / sizeof((can_multi_filter_result.rx_count)[0])) {
        return;
    }

    memcpy(&can_multi_filter_result.rx_frame[filter_index], frame,
           sizeof(can_multi_filter_result.rx_frame[filter_index]));
    can_multi_filter_result.rx_count[filter_index]++;

}

/**
 * \brief CAN TX completion callback used by the dual-instance sample test.
 *
 * \param user_data Application callback context, unused.
 * \param status Transfer completion status.
 */
static void can_dual_instance_tx_callback(void *user_data, can_transfer_status_en status)
{
    (void)user_data;

    can_dual_instance_result.tx_done = true;
    can_dual_instance_result.tx_status = status;
}

/**
 * \brief CAN RX callback used by the dual-instance sample test.
 *
 * \param user_data Application callback context, unused.
 * \param frame Received frame pointer.
 */
static void can_dual_instance_rx_callback(void *user_data, const can_rx_frame_t *frame)
{
    (void)user_data;

    if (!frame) {
        return;
    }

    memcpy(&can_dual_instance_result.rx_frame, frame, sizeof(can_dual_instance_result.rx_frame));
    can_dual_instance_result.rx_done = true;

}

/**
 * \brief Check whether a sample-app CAN instance was initialized.
 *
 * \param id CAN instance identifier.
 *
 * \return true if the sample app initialized the instance, otherwise false.
 */
static bool can_is_instance_initialized(can_instance_en id)
{
    return ((id == can_instance) && can_instance_initialized) ||
           ((id == can_tx_instance) && can_tx_instance_initialized) ||
           ((id == can_rx_instance) && can_rx_instance_initialized);
}

/**
 * \brief Record sample-app initialization ownership for a CAN instance.
 *
 * \param id CAN instance identifier.
 * \param initialized true after successful init, false after deinit.
 */
static void can_set_instance_initialized(can_instance_en id, bool initialized)
{
    if (id == can_instance) {
        can_instance_initialized = initialized;
    }
    if (id == can_tx_instance) {
        can_tx_instance_initialized = initialized;
    }
    if (id == can_rx_instance) {
        can_rx_instance_initialized = initialized;
    }
}

/**
 * \brief Execute a single-instance CAN transfer and validate the received frame.
 *
 * \param test_label Printable test-step label.
 * \param tx_frame Pointer to the frame to send.
 * \param filter Pointer to the RX filter to install.
 * \param desc Pointer to the expected receive descriptor.
 * \param schedule_time Pointer to the optional schedule time, NULL for immediate send.
 *
 * \return CAN_OK on success or an error code on failure.
 */
static can_status_en can_run_single_instance_transfer(const char *test_label,
                                                      const can_tx_frame_t *tx_frame,
                                                      const can_rx_filter_t *filter,
                                                      const can_loopback_test_desc_t *desc,
                                                      const can_tx_schedule_time_t *schedule_time)
{
    can_status_en status;
    int sub_id;
    can_rx_filter_t active_filter;

    memset(&can_loopback_result, 0, sizeof(can_loopback_result));
    memcpy(&active_filter, filter, sizeof(active_filter));

    LOG_INFO(LOG_MOD_CAN, "Case: %s\r\n", test_label);

    status = can_rx_subscribe(can_instance, &active_filter,
                              can_loopback_rx_callback, NULL, &sub_id);
    if (status != CAN_OK) {
        LOG_ERROR(LOG_MOD_CAN, "%s: can_rx_subscribe failed, status = %d\r\n",
                  test_label, status);
        return status;
    }

    if (schedule_time) {
        status = can_wait_until_schedule_time(schedule_time);
        if (status != CAN_OK) {
            (void)can_rx_unsubscribe(can_instance, sub_id);
            return status;
        }
    }

    status = can_tx(can_instance, true, tx_frame, NULL,
                    can_loopback_tx_callback, NULL);
    if (status != CAN_OK) {
        LOG_ERROR(LOG_MOD_CAN, "%s: can_tx failed, status = %d\r\n", test_label, status);
        (void)can_rx_unsubscribe(can_instance, sub_id);
        return status;
    }

    status = can_wait_for_transfer(test_label, &can_loopback_result, true);
    if (status == CAN_OK) {
        status = can_validate_loopback_frame(&can_loopback_result.rx_frame, tx_frame, desc);
    }

    (void)can_rx_unsubscribe(can_instance, sub_id);
    return status;
}

/**
 * \brief Execute one transfer between two physical CAN instances.
 *
 * \param tx_instance_id CAN instance used for transmit.
 * \param rx_instance_id CAN instance used for receive.
 * \param test_label Printable test-step label.
 * \param tx_frame Pointer to the frame to send.
 * \param filter Pointer to the RX filter to install.
 * \param desc Pointer to the expected receive descriptor.
 *
 * \return CAN_OK on success or an error code on failure.
 */
static can_status_en can_run_dual_instance_transfer(can_instance_en tx_instance_id,
                                                    can_instance_en rx_instance_id,
                                                    const char *test_label,
                                                    const can_tx_frame_t *tx_frame,
                                                    const can_rx_filter_t *filter,
                                                    const can_loopback_test_desc_t *desc)
{
    can_status_en status;
    int sub_id;
    can_rx_filter_t active_filter;
    bool high_priority;

    memset(&can_dual_instance_result, 0, sizeof(can_dual_instance_result));
    memcpy(&active_filter, filter, sizeof(active_filter));
    high_priority = (tx_frame->header.signal_desc.fields.frame_type == CAN_FRAME_FD);

    LOG_INFO(LOG_MOD_CAN, "Case: %s\r\n", test_label);

    status = can_rx_subscribe(rx_instance_id, &active_filter,
                              can_dual_instance_rx_callback, NULL, &sub_id);
    if (status != CAN_OK) {
        LOG_ERROR(LOG_MOD_CAN, "%s CAN%d->CAN%d: can_rx_subscribe failed, status = %d\r\n",
                  test_label, tx_instance_id, rx_instance_id, status);
        return status;
    }

    status = can_tx(tx_instance_id, high_priority, tx_frame, NULL,
                    can_dual_instance_tx_callback, NULL);
    if (status != CAN_OK) {
        LOG_ERROR(LOG_MOD_CAN, "%s CAN%d->CAN%d: can_tx failed, status = %d\r\n",
                  test_label, tx_instance_id, rx_instance_id, status);
        (void)can_rx_unsubscribe(rx_instance_id, sub_id);
        return status;
    }

    status = can_wait_for_transfer(test_label, &can_dual_instance_result, true);
    if (status == CAN_OK) {
        status = can_validate_loopback_frame(&can_dual_instance_result.rx_frame,
                                             tx_frame, desc);
    }

    (void)can_rx_unsubscribe(rx_instance_id, sub_id);
    return status;
}

/**
 * \brief Stage sample-app CAN settings before driver configuration.
 *
 * \param id CAN instance identifier.
 *
 * \return Status code indicating success or the reason for failure.
 */
static can_status_en can_stage_sample_controller_settings(can_instance_en id, can_config_t *config)
{
    bool loopback_enabled;
    bool self_ack_enabled;
    bool isofd_enabled;
    bool fd_disable_sbc;
    bool disable_ack_check;
    uint32_t watchdog_timeout_us;
    uint32_t retransmit_count;

    if (!config) {
        return CAN_ERROR_PARAMETER;
    }

#if CONFIG_APP_CAN_ENABLE_LOOPBACK
    loopback_enabled = true;
#else
    loopback_enabled = false;
#endif

#if CONFIG_APP_CAN_ENABLE_SELF_ACK
    self_ack_enabled = true;
#else
    self_ack_enabled = false;
#endif

#if CONFIG_APP_CAN_ENABLE_ISO_FD
    isofd_enabled = true;
#else
    isofd_enabled = false;
#endif

#if CONFIG_APP_CAN_ENABLE_FD_WITHOUT_SBC
    fd_disable_sbc = true;
#else
    fd_disable_sbc = false;
#endif

    watchdog_timeout_us = CONFIG_APP_CAN_WATCHDOG_TIMEOUT_US;
    retransmit_count = CONFIG_APP_CAN_RETRANSMIT_COUNT;
    disable_ack_check = false;
#if CONFIG_APP_CAN_TEST_CASE_DUAL_INSTANCE_TX_RX
    can_dual_instance_external_mode = true;
#endif
    if (can_dual_instance_external_mode) {
        loopback_enabled = false;
        self_ack_enabled = false;
        watchdog_timeout_us = 0u;
        retransmit_count = 0u;
        disable_ack_check = true;
    }
    if (retransmit_count > UINT8_MAX) {
        return CAN_ERROR_PARAMETER;
    }
#if CONFIG_APP_CAN_TEST_CASE_SCHEDULED_TX_LOOPBACK
    if (watchdog_timeout_us <= CONFIG_APP_CAN_SCHEDULED_TX_DELAY_US) {
        watchdog_timeout_us = (CONFIG_APP_CAN_SCHEDULED_TX_DELAY_US *
                               CONFIG_APP_CAN_SCHEDULED_WATCHDOG_MARGIN_MULTIPLIER);
        LOG_INFO(LOG_MOD_CAN,
                 "Increasing CAN watchdog timeout to %u us for scheduled TX test\r\n",
                 watchdog_timeout_us);
    }
#endif

    LOG_INFO(LOG_MOD_CAN, "Staging CAN%d controller settings\r\n", id);
    LOG_INFO(LOG_MOD_CAN,
             "CAN%d config: cl=%d fd=%d cl_sp=%d fd_sp=%d ssp=%d loopback=%d self_ack=%d isofd=%d fd_disable_sbc=%d disable_ack_check=%d watchdog_us=%u retransmit=%u\r\n",
             id,
             CONFIG_APP_CAN_CLASSIC_BITRATE,
             CONFIG_APP_CAN_FD_BITRATE,
             CONFIG_APP_CAN_CLASSIC_SAMPLE_POINT,
             CONFIG_APP_CAN_FD_SAMPLE_POINT,
             CONFIG_APP_CAN_SSP,
             loopback_enabled,
             self_ack_enabled,
             isofd_enabled,
             fd_disable_sbc,
             disable_ack_check,
             watchdog_timeout_us,
             retransmit_count
             );

    memset(config, 0, sizeof(*config));
    config->classic_bitrate = CONFIG_APP_CAN_CLASSIC_BITRATE;
    config->fd_bitrate = CONFIG_APP_CAN_FD_BITRATE;
    config->classic_sample_point = CONFIG_APP_CAN_CLASSIC_SAMPLE_POINT;
    config->fd_sample_point = CONFIG_APP_CAN_FD_SAMPLE_POINT;
    config->hw.watchdog_timeout_us = watchdog_timeout_us;
    config->hw.ssp_delay = CONFIG_APP_CAN_SSP;
    config->hw.mode = loopback_enabled ? CAN_MODE_LOOPBACK : CAN_MODE_NORMAL;
    config->ecc_enabled = true;
    config->hw.self_ack_enabled = self_ack_enabled;
    config->hw.iso_fd_enabled = isofd_enabled;
    config->hw.fd_disable_sbc = fd_disable_sbc;
    config->hw.disable_ack_check = disable_ack_check;
    config->hw.max_retransmissions = retransmit_count;

    return CAN_OK;
}

/**
 * \brief Initialize and configure a CAN instance for sample-app testing.
 *
 * \param id CAN instance identifier.
 *
 * \return Status code indicating success or the reason for failure.
 */
can_status_en init_and_set_configuration_instance(can_instance_en id)
{
    can_status_en status;
    can_config_t config;

    status = can_init(id);
    if (status != CAN_OK) {
        LOG_ERROR(LOG_MOD_CAN, "can_init(CAN%d) failed, status = %d\r\n", id, status);
        (void)can_deinit(id);
        return status;
    }

    status = can_stage_sample_controller_settings(id, &config);
    if (status != CAN_OK) {
        LOG_ERROR(LOG_MOD_CAN,
                  "can_stage_sample_controller_settings(CAN%d) failed, status = %d\r\n",
                  id, status);
        (void)can_deinit(id);
        return status;
    }

    status = can_configure(id, &config);
    if (status != CAN_OK) {
        LOG_ERROR(LOG_MOD_CAN, "can_configure(CAN%d) failed, status = %d\r\n",
                  id, status);
        (void)can_deinit(id);
        return status;
    }

    status = can_enable(id);
    if (status != CAN_OK) {
        LOG_ERROR(LOG_MOD_CAN, "can_enable(CAN%d) failed, status = %d\r\n", id, status);
        (void)can_deinit(id);
        return status;
    }

    LOG_INFO(LOG_MOD_CAN, "CAN%d configuration completed successfully.\r\n", id);
    can_set_instance_initialized(id, true);

    return CAN_OK;
}

/**
 * \brief Validate one CAN frame using single-instance internal loopback.
 *
 * \return Status code indicating success or the reason for failure.
 */
static can_status_en loopback_tx_test(void)
{
    can_tx_frame_t tx_frame;
    can_rx_filter_t filter;
    can_loopback_test_desc_t desc;
    can_status_en status;
    char test_label[CONFIG_APP_CAN_TEST_LABEL_LONG_LEN];

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");

    LOG_INFO(LOG_MOD_CAN, "CLASSIC/FD_SINGLE_FRAME_LOOPBACK\r\n");

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");

    can_prepare_loopback_frame(&tx_frame, &filter, &desc);
    snprintf(test_label, sizeof(test_label),
             "id=0x%08X dlc=%u ext=%u fd=%u rtr=%u brs=%u esi=%u",
             (unsigned int)desc.expected_id, desc.expected_dlc, desc.is_extended, desc.is_fd,
             desc.is_rtr, desc.expect_brs, desc.expect_esi);
    status = can_run_single_instance_transfer(test_label, &tx_frame, &filter,
                                              &desc, NULL);
    if (status == CAN_OK) {
        LOG_INFO(LOG_MOD_CAN, "CLASSIC/FD_SINGLE_FRAME_LOOPBACK test passed.\r\n");
    }

    return status;
}

/**
 * \brief Run a Classical CAN DLC sweep for standard or extended identifiers.
 *
 * \param is_extended true to use extended identifiers, false to use standard identifiers.
 *
 * \return CAN_OK on success or an error code on failure.
 */
static can_status_en classic_dlc_sweep_test(bool is_extended)
{
    can_status_en status;
    can_tx_frame_t tx_frame;
    can_rx_filter_t filter;
    can_loopback_test_desc_t desc;
    const uint32_t *id_list;
    size_t id_count;
    size_t id_index;
    uint8_t dlc;
    char test_label[CONFIG_APP_CAN_TEST_LABEL_SHORT_LEN];

    id_list = is_extended ? can_classic_ext_test_ids : can_classic_std_test_ids;
    id_count = is_extended ? sizeof(can_classic_ext_test_ids) / sizeof((can_classic_ext_test_ids)[0]) :
                             sizeof(can_classic_std_test_ids) / sizeof((can_classic_std_test_ids)[0]);

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");

    LOG_INFO(LOG_MOD_CAN, "CLASSIC_DLC_SWEEP\r\n");

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");
    LOG_INFO(LOG_MOD_CAN, "Mode: %s\r\n", is_extended ? "extended_id" : "standard_id");
    for (id_index = 0u; id_index < id_count; id_index++) {
        for (dlc = 0u; dlc <= CAN_MAX_DATA_LENGTH_CLASSIC; dlc++) {
            can_prepare_classic_frame(&tx_frame, id_list[id_index], is_extended, dlc, false);
            can_prepare_filter(&filter, id_list[id_index],
                               is_extended ? CAN_EXT_ID_MASK : CAN_STD_ID_MASK);
            can_init_loopback_desc(&desc, (unsigned int)id_list[id_index], dlc,
                                   is_extended, false, false, false, false, false);

            snprintf(test_label, sizeof(test_label),
                     "id=0x%08X dlc=%u ext=%u fd=0 rtr=0",
                     (unsigned int)id_list[id_index], dlc, is_extended);
            status = can_run_single_instance_transfer(test_label, &tx_frame, &filter, &desc,
                                                      NULL);
            if (status != CAN_OK) {
                return status;
            }
        }
    }

    LOG_INFO(LOG_MOD_CAN, "CLASSIC_DLC_SWEEP test passed.\r\n");
    return CAN_OK;
}

/**
 * \brief Run a Classical CAN RTR internal controller loopback test for standard and extended identifiers.
 *
 * \return CAN_OK on success or an error code on failure.
 */
can_status_en classic_rtr_test(void)
{
    can_status_en status;
    can_tx_frame_t tx_frame;
    can_rx_filter_t filter;
    can_loopback_test_desc_t desc;
    size_t id_index;
    char test_label[CONFIG_APP_CAN_TEST_LABEL_SHORT_LEN];

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");

    LOG_INFO(LOG_MOD_CAN, "CLASSIC_RTR_LOOPBACK\r\n");

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");

    for (id_index = 0u; id_index < sizeof(can_classic_std_test_ids) / sizeof((can_classic_std_test_ids)[0]); id_index++) {
        can_prepare_classic_frame(&tx_frame, can_classic_std_test_ids[id_index], false, 0u, true);
        can_prepare_filter(&filter, can_classic_std_test_ids[id_index], CAN_STD_ID_MASK);
        can_init_loopback_desc(&desc, can_classic_std_test_ids[id_index], 0u, false, false, true, false, false, true);
        snprintf(test_label, sizeof(test_label),
                 "id=0x%08X dlc=0 ext=0 fd=0 rtr=1",
                 (unsigned int)can_classic_std_test_ids[id_index]);
        status = can_run_single_instance_transfer(test_label, &tx_frame, &filter, &desc, NULL);
        if (status != CAN_OK) {
            return status;
        }
    }

    for (id_index = 0u; id_index < sizeof(can_classic_ext_test_ids) / sizeof((can_classic_ext_test_ids)[0]); id_index++) {
        can_prepare_classic_frame(&tx_frame, can_classic_ext_test_ids[id_index], true, 0u, true);
        can_prepare_filter(&filter, can_classic_ext_test_ids[id_index], CAN_EXT_ID_MASK);
        can_init_loopback_desc(&desc, can_classic_ext_test_ids[id_index], 0u, true, false, true, false, false, true);
        snprintf(test_label, sizeof(test_label),
                 "id=0x%08X dlc=0 ext=1 fd=0 rtr=1",
                 (unsigned int)can_classic_ext_test_ids[id_index]);
        status = can_run_single_instance_transfer(test_label, &tx_frame, &filter, &desc, NULL);
        if (status != CAN_OK) {
            return status;
        }
    }

    LOG_INFO(LOG_MOD_CAN, "CLASSIC_RTR_LOOPBACK test passed.\r\n");
    return CAN_OK;
}

/**
 * \brief Run a CAN FD payload/DLC matrix test across IDs, DLC values, BRS, and ESI.
 *
 * \param is_extended true to use extended IDs, false to use standard IDs.
 *
 * \return CAN_OK on success or an error code on failure.
 */
static can_status_en fd_matrix_test(bool is_extended)
{
    can_status_en status;
    can_tx_frame_t tx_frame;
    can_rx_filter_t filter;
    can_loopback_test_desc_t desc;
    const uint32_t *id_list;
    size_t id_count;
    size_t id_index;
    uint8_t dlc_code;
    uint8_t data_len;
    uint8_t brs;
    uint8_t esi;
    char test_label[CONFIG_APP_CAN_TEST_LABEL_LONG_LEN];

    id_list = is_extended ? can_classic_ext_test_ids : can_classic_std_test_ids;
    id_count = is_extended ? sizeof(can_classic_ext_test_ids) / sizeof((can_classic_ext_test_ids)[0]) :
                             sizeof(can_classic_std_test_ids) / sizeof((can_classic_std_test_ids)[0]);

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");

    LOG_INFO(LOG_MOD_CAN, "FD_MATRIX\r\n");

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");
    LOG_INFO(LOG_MOD_CAN, "Mode: %s\r\n", is_extended ? "extended_id" : "standard_id");
    for (id_index = 0u; id_index < id_count; id_index++) {
        for (dlc_code = 0u; dlc_code < CONFIG_APP_CAN_FD_DLC_CODE_COUNT; dlc_code++) {
            data_len = can_fd_dlc_to_bytes(dlc_code);
            for (brs = CONFIG_APP_CAN_FD_FLAG_MIN; brs <= CONFIG_APP_CAN_FD_FLAG_MAX; brs++) {
                for (esi = CONFIG_APP_CAN_FD_FLAG_MIN; esi <= CONFIG_APP_CAN_FD_FLAG_MAX; esi++) {
                    can_prepare_fd_frame(&tx_frame, id_list[id_index], is_extended,
                                         data_len, (brs != 0u), (esi != 0u));
                    can_prepare_filter(&filter, id_list[id_index],
                                       is_extended ? CAN_EXT_ID_MASK : CAN_STD_ID_MASK);
                    can_init_loopback_desc(&desc, (unsigned int)id_list[id_index], data_len, is_extended, true, false,
                                           (brs != 0u), (esi != 0u), false);

                    snprintf(test_label, sizeof(test_label),
                             "id=0x%08X dlc=%u ext=%u fd=1 brs=%u esi=%u",
                             (unsigned int)id_list[id_index], data_len, is_extended, brs, esi);
                    status = can_run_single_instance_transfer(test_label, &tx_frame, &filter,
                                                              &desc, NULL);
                    if (status != CAN_OK) {
                        return status;
                    }
                }
            }
        }
    }

    LOG_INFO(LOG_MOD_CAN, "FD_MATRIX test passed.\r\n");
    return CAN_OK;
}

/**
 * \brief Run the configured Classical CAN internal controller loopback test variant.
 *
 * \return CAN_OK on success or an error code on failure.
 */
can_status_en classic_loopback_test(void)
{
    LOG_INFO(LOG_MOD_CAN, "Loopback variant: %s\r\n", can_loopback_variant_name());

#if CONFIG_APP_CAN_CLASSIC_LOOPBACK_VARIANT_DLC_SWEEP
#if CONFIG_APP_CAN_CLASSIC_LOOPBACK_FRAME_EXTENDED
    return classic_dlc_sweep_test(true);
#else
    return classic_dlc_sweep_test(false);
#endif
#endif
    return loopback_tx_test();
}

/**
 * \brief Run the configured CAN FD loopback test variant.
 *
 * \return CAN_OK on success or an error code on failure.
 */
can_status_en fd_loopback_test(void)
{
    LOG_INFO(LOG_MOD_CAN, "Loopback variant: %s\r\n", can_loopback_variant_name());

#if CONFIG_APP_CAN_FD_LOOPBACK_VARIANT_MATRIX
#if CONFIG_APP_CAN_FD_LOOPBACK_FRAME_EXTENDED
    return fd_matrix_test(true);
#else
    return fd_matrix_test(false);
#endif
#endif
    return loopback_tx_test();
}

/**
 * \brief Run a scheduled transmit loopback test.
 *
 * \return CAN_OK on success or an error code on failure.
 */
can_status_en scheduled_tx_loopback_test(void)
{
    can_status_en status;
    can_tx_frame_t tx_frame;
    can_rx_filter_t filter;
    can_loopback_test_desc_t desc;
    can_tx_schedule_time_t schedule_time;
    uint32_t can_id;
    int frame_index;
    char test_label[CONFIG_APP_CAN_TEST_LABEL_LONG_LEN];

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");

    LOG_INFO(LOG_MOD_CAN, "SCHEDULED_TX_LOOPBACK\r\n");

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");
    LOG_INFO(LOG_MOD_CAN, "Frame count: %u\r\n",
             CONFIG_APP_CAN_SCHEDULED_TX_FRAME_COUNT);

    for (frame_index = 0; frame_index < CONFIG_APP_CAN_SCHEDULED_TX_FRAME_COUNT; frame_index++) {
        can_id = CONFIG_APP_CAN_SCHEDULED_TX_BASE_ID + (uint32_t)frame_index;
        can_prepare_fd_frame(&tx_frame, can_id, false, CAN_MAX_DATA_LENGTH_CLASSIC,
                             true, false);
        can_prepare_filter(&filter, can_id, CAN_STD_ID_MASK);
        can_init_loopback_desc(&desc, can_id, CAN_MAX_DATA_LENGTH_CLASSIC,
                               false, true, false, true, false, false);

        status = can_prepare_schedule_time(&schedule_time,
                                           CONFIG_APP_CAN_SCHEDULED_TX_DELAY_US);
        if (status != CAN_OK) {
            return status;
        }

        snprintf(test_label, sizeof(test_label),
                 "frame=%d id=0x%08X dlc=%u ext=0 fd=1 brs=1 scheduled_us=%u",
                 (int)frame_index, (unsigned int)can_id, CAN_MAX_DATA_LENGTH_CLASSIC,
                 CONFIG_APP_CAN_SCHEDULED_TX_DELAY_US);
        status = can_run_single_instance_transfer(test_label, &tx_frame, &filter, &desc,
                                                  &schedule_time);
        if (status != CAN_OK) {
            return status;
        }
    }

    LOG_INFO(LOG_MOD_CAN, "SCHEDULED_TX_LOOPBACK test passed.\r\n");
    return CAN_OK;
}

/**
 * \brief Run an accept-all RX filter test using a mixed set of loopback frames.
 *
 * \return CAN_OK on success or an error code on failure.
 */
can_status_en rx_accept_all_loopback_test(void)
{
    can_status_en status;
    can_tx_frame_t tx_frame;
    can_rx_filter_t filter;
    can_loopback_test_desc_t desc;
    char test_label[CONFIG_APP_CAN_TEST_LABEL_SHORT_LEN];

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");

    LOG_INFO(LOG_MOD_CAN, "RX_ACCEPT_ALL_LOOPBACK\r\n");

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");

    can_prepare_filter(&filter, 0u, 0u);

    can_prepare_classic_frame(&tx_frame, CONFIG_APP_CAN_CLASSIC_STD_TEST_ID, false,
                              CONFIG_APP_CAN_ACCEPT_ALL_STD_DLC, false);
    can_init_loopback_desc(&desc, CONFIG_APP_CAN_CLASSIC_STD_TEST_ID, CONFIG_APP_CAN_ACCEPT_ALL_STD_DLC, false, false, false,
                           false, false, false);
    snprintf(test_label, sizeof(test_label),
             "accept_all id=0x%08X dlc=%u ext=0 fd=0",
             CONFIG_APP_CAN_CLASSIC_STD_TEST_ID, CONFIG_APP_CAN_ACCEPT_ALL_STD_DLC);
    status = can_run_single_instance_transfer(test_label, &tx_frame, &filter, &desc, NULL);
    if (status != CAN_OK) {
        return status;
    }

    can_prepare_classic_frame(&tx_frame, CONFIG_APP_CAN_CLASSIC_EXT_TEST_ID, true,
                              CAN_MAX_DATA_LENGTH_CLASSIC, false);
    can_init_loopback_desc(&desc, CONFIG_APP_CAN_CLASSIC_EXT_TEST_ID, CAN_MAX_DATA_LENGTH_CLASSIC, true, false, false,
                           false, false, false);
    snprintf(test_label, sizeof(test_label),
             "accept_all id=0x%08X dlc=%u ext=1 fd=0",
             CONFIG_APP_CAN_CLASSIC_EXT_TEST_ID, CAN_MAX_DATA_LENGTH_CLASSIC);
    status = can_run_single_instance_transfer(test_label, &tx_frame, &filter, &desc, NULL);
    if (status != CAN_OK) {
        return status;
    }

    can_prepare_fd_frame(&tx_frame, CONFIG_APP_CAN_ACCEPT_ALL_FD_ID, true,
                         CONFIG_APP_CAN_FD_TEST_DLC, true, false);
    can_init_loopback_desc(&desc, CONFIG_APP_CAN_ACCEPT_ALL_FD_ID, CONFIG_APP_CAN_FD_TEST_DLC, true, true, false,
                           true, false, false);
    snprintf(test_label, sizeof(test_label),
             "accept_all id=0x%08X dlc=%u ext=1 fd=1 brs=1",
             CONFIG_APP_CAN_ACCEPT_ALL_FD_ID, CONFIG_APP_CAN_FD_TEST_DLC);
    status = can_run_single_instance_transfer(test_label, &tx_frame, &filter, &desc, NULL);
    if (status != CAN_OK) {
        return status;
    }

    LOG_INFO(LOG_MOD_CAN, "RX_ACCEPT_ALL_LOOPBACK test passed.\r\n");
    return CAN_OK;
}

/**
 * \brief Send one frame while multiple filters remain installed.
 *
 * \param label Printable test-step label.
 * \param tx_frame Pointer to the frame to transmit.
 *
 * \return CAN_OK on success or an error code on failure.
 */
static can_status_en can_send_multi_filter_frame(const char *label,
                                                 const can_tx_frame_t *tx_frame)
{
    can_status_en status;

    memset(&can_loopback_result, 0, sizeof(can_loopback_result));
    can_loopback_result.tx_status = CAN_TRANSFER_IN_PROGRESS;

    status = can_tx(can_instance, true, tx_frame, NULL,
                    can_loopback_tx_callback, NULL);
    if (status != CAN_OK) {
        LOG_ERROR(LOG_MOD_CAN, "%s: can_tx failed, status = %d\r\n", label, status);
        return status;
    }

    return can_wait_for_transfer(label, &can_loopback_result, false);
}

/**
 * \brief Wait until a multi-filter callback reaches the expected count.
 *
 * \param label Printable test-step label.
 * \param filter_index Multi-filter result index to observe.
 * \param expected_count Minimum expected callback count.
 *
 * \return CAN_OK on success or an error code on timeout.
 */
static can_status_en can_wait_for_multi_filter_count(const char *label,
                                                     uint32_t filter_index,
                                                     uint8_t expected_count)
{
    TickType_t start_ticks;

    if (filter_index >= CONFIG_APP_CAN_MULTI_FILTER_COUNT) {
        return CAN_ERROR_PARAMETER;
    }

    start_ticks = xTaskGetTickCount();
    while ((can_multi_filter_result.rx_count[filter_index] < expected_count) &&
           ((xTaskGetTickCount() - start_ticks) <
            pdMS_TO_TICKS(CONFIG_APP_CAN_LOOPBACK_TIMEOUT_MS))) {
        vTaskDelay(pdMS_TO_TICKS(CONFIG_APP_CAN_POLL_INTERVAL_MS));
    }

    if (can_multi_filter_result.rx_count[filter_index] < expected_count) {
        LOG_ERROR(LOG_MOD_CAN, "%s: RX filter callback timeout, index=%u expected=%u got=%u\r\n",
                  label, (unsigned int)filter_index, expected_count,
                  can_multi_filter_result.rx_count[filter_index]);
        return CAN_ERROR_RX_FAILED;
    }

    return CAN_OK;
}

/**
 * \brief Validate exact, masked, and simultaneous RX filter behavior.
 *
 * \return CAN_OK on success or an error code on failure.
 */
static can_status_en functional_filter_coverage_test(void)
{
    can_status_en status;
    can_tx_frame_t tx_frame;
    can_rx_filter_t exact_filter;
    can_rx_filter_t masked_filter;
    can_loopback_test_desc_t desc;
    int exact_sub_id;
    int masked_sub_id;
    uint8_t exact_count;
    uint8_t masked_count;

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");

    LOG_INFO(LOG_MOD_CAN, "FUNCTIONAL_FILTER_COVERAGE\r\n");

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");

    exact_count = 0u;
    masked_count = 0u;
    memset(&can_multi_filter_result, 0, sizeof(can_multi_filter_result));
    can_prepare_filter(&exact_filter, CONFIG_APP_CAN_FUNCTIONAL_EXACT_FILTER_ID,
                       CAN_STD_ID_MASK);
    can_prepare_filter(&masked_filter, CONFIG_APP_CAN_FUNCTIONAL_MASKED_FILTER_ID,
                       CONFIG_APP_CAN_FUNCTIONAL_MASKED_FILTER_MASK);

    status = can_rx_subscribe(can_instance, &exact_filter,
                              can_multi_filter_rx_callback, (void *)CONFIG_APP_CAN_FILTER_EXACT_INDEX,
                              &exact_sub_id);
    if (status != CAN_OK) {
        return status;
    }

    status = can_rx_subscribe(can_instance, &masked_filter,
                              can_multi_filter_rx_callback, (void *)CONFIG_APP_CAN_FILTER_MASKED_INDEX,
                              &masked_sub_id);
    if (status != CAN_OK) {
        (void)can_rx_unsubscribe(can_instance, exact_sub_id);
        return status;
    }

    can_prepare_classic_frame(&tx_frame, CONFIG_APP_CAN_FUNCTIONAL_EXACT_FILTER_ID,
                              false, CAN_MAX_DATA_LENGTH_CLASSIC, false);
    status = can_send_multi_filter_frame("exact-filter frame", &tx_frame);
    if (status == CAN_OK) {
        status = can_wait_for_multi_filter_count("exact-filter frame",
                                                 CONFIG_APP_CAN_FILTER_EXACT_INDEX,
                                                 CONFIG_APP_CAN_SINGLE_MATCH_COUNT);
    }

    if ((status == CAN_OK) &&
        ((can_multi_filter_result.rx_count[CONFIG_APP_CAN_FILTER_EXACT_INDEX] != CONFIG_APP_CAN_SINGLE_MATCH_COUNT) ||
         (can_multi_filter_result.rx_count[CONFIG_APP_CAN_FILTER_MASKED_INDEX] != 0u))) {
        LOG_ERROR(LOG_MOD_CAN,
                  "Exact filter count mismatch: exact=%u masked=%u\r\n",
                  can_multi_filter_result.rx_count[CONFIG_APP_CAN_FILTER_EXACT_INDEX],
                  can_multi_filter_result.rx_count[CONFIG_APP_CAN_FILTER_MASKED_INDEX]);
        status = CAN_ERROR_RX_FAILED;
    }

    if (status == CAN_OK) {
        can_init_loopback_desc(&desc, CONFIG_APP_CAN_FUNCTIONAL_EXACT_FILTER_ID,
                               CAN_MAX_DATA_LENGTH_CLASSIC,
                               false, false, false, false, false, false);
        status = can_validate_loopback_frame(&can_multi_filter_result.rx_frame[CONFIG_APP_CAN_FILTER_EXACT_INDEX],
                                             &tx_frame, &desc);
    }

    if (status == CAN_OK) {
        exact_count = can_multi_filter_result.rx_count[CONFIG_APP_CAN_FILTER_EXACT_INDEX];
        masked_count = can_multi_filter_result.rx_count[CONFIG_APP_CAN_FILTER_MASKED_INDEX];
        can_prepare_classic_frame(&tx_frame, CONFIG_APP_CAN_FUNCTIONAL_MASKED_FRAME_ID,
                                  false, CAN_MAX_DATA_LENGTH_CLASSIC, false);
        status = can_send_multi_filter_frame("masked-filter frame", &tx_frame);
        if (status == CAN_OK) {
            status = can_wait_for_multi_filter_count("masked-filter frame",
                                                     CONFIG_APP_CAN_FILTER_MASKED_INDEX,
                                                     (uint8_t)(masked_count + 1u));
        }
    }

    if ((status == CAN_OK) &&
        ((can_multi_filter_result.rx_count[CONFIG_APP_CAN_FILTER_EXACT_INDEX] != exact_count) ||
         (can_multi_filter_result.rx_count[CONFIG_APP_CAN_FILTER_MASKED_INDEX] != (uint8_t)(masked_count + 1u)))) {
        LOG_ERROR(LOG_MOD_CAN,
                  "Masked filter count mismatch: exact=%u masked=%u\r\n",
                  can_multi_filter_result.rx_count[CONFIG_APP_CAN_FILTER_EXACT_INDEX],
                  can_multi_filter_result.rx_count[CONFIG_APP_CAN_FILTER_MASKED_INDEX]);
        status = CAN_ERROR_RX_FAILED;
    }

    if (status == CAN_OK) {
        can_init_loopback_desc(&desc, CONFIG_APP_CAN_FUNCTIONAL_MASKED_FRAME_ID,
                               CAN_MAX_DATA_LENGTH_CLASSIC,
                               false, false, false, false, false, false);
        status = can_validate_loopback_frame(&can_multi_filter_result.rx_frame[CONFIG_APP_CAN_FILTER_MASKED_INDEX],
                                             &tx_frame, &desc);
    }

    (void)can_rx_unsubscribe(can_instance, masked_sub_id);
    (void)can_rx_unsubscribe(can_instance, exact_sub_id);
    return status;
}

/**
 * \brief Run high-rate TX/RX burst validation using back-to-back loopback frames.
 *
 * \return CAN_OK on success or an error code on failure.
 */
static can_status_en burst_loopback_test(void)
{
    can_status_en status;
    can_tx_frame_t tx_frame;
    can_rx_filter_t filter;
    can_loopback_test_desc_t desc;
    uint32_t can_id;
    uint32_t frame_index;
    char test_label[CONFIG_APP_CAN_TEST_LABEL_LONG_LEN];

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");

    LOG_INFO(LOG_MOD_CAN, "BURST_LOOPBACK_COVERAGE\r\n");

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");
    LOG_INFO(LOG_MOD_CAN, "Frame count: %u\r\n",
             CONFIG_APP_CAN_BURST_FRAME_COUNT);

    for (frame_index = 0u; frame_index < CONFIG_APP_CAN_BURST_FRAME_COUNT; frame_index++) {
        can_id = CONFIG_APP_CAN_BURST_BASE_ID + frame_index;
        can_prepare_fd_frame(&tx_frame, can_id, false, CONFIG_APP_CAN_FD_TEST_DLC,
                             ((frame_index & CONFIG_APP_CAN_BURST_BRS_TOGGLE_MASK) != 0u), false);
        can_prepare_filter(&filter, can_id, CAN_STD_ID_MASK);
        can_init_loopback_desc(&desc, can_id, CONFIG_APP_CAN_FD_TEST_DLC,
                               false, true, false, ((frame_index & CONFIG_APP_CAN_BURST_BRS_TOGGLE_MASK) != 0u),
                               false, false);
        snprintf(test_label, sizeof(test_label),
                 "burst frame=%u id=0x%08X", (unsigned int)frame_index, (unsigned int)can_id);

        status = can_run_single_instance_transfer(test_label, &tx_frame, &filter, &desc,
                                                  NULL);
        if (status != CAN_OK) {
            return status;
        }
    }

    return CAN_OK;
}

/**
 * \brief Run timestamp monotonicity and scheduled TX timestamp validation.
 *
 * \return CAN_OK on success or an error code on failure.
 */
static can_status_en timestamp_deep_check_test(void)
{
    can_status_en status;
    uint64_t previous_timestamp;
    uint32_t timestamp_low;
    uint32_t timestamp_high;
    uint32_t timestamp_resolution_ns;
    uint32_t sample_index;
    uint64_t current_timestamp;

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");

    LOG_INFO(LOG_MOD_CAN, "TIMESTAMP_DEEP_COVERAGE\r\n");

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");

    previous_timestamp = 0u;
    for (sample_index = 0u; sample_index < CONFIG_APP_CAN_TIMESTAMP_SAMPLE_COUNT;
         sample_index++) {
        status = can_get_timestamp(can_instance, &timestamp_low, &timestamp_high,
                                   (sample_index == 0u) ? &timestamp_resolution_ns : NULL);
        if (status != CAN_OK) {
            return status;
        }

        current_timestamp = can_timestamp_to_u64(timestamp_low, timestamp_high);
        if ((sample_index != 0u) && (current_timestamp <= previous_timestamp)) {
            LOG_ERROR(LOG_MOD_CAN,
                      "Timestamp monotonicity failed at sample %u: prev=0x%llX curr=0x%llX\r\n",
                      sample_index,
                      (unsigned long long)previous_timestamp,
                      (unsigned long long)current_timestamp);
            return CAN_ERROR;
        }

        previous_timestamp = current_timestamp;
        vTaskDelay(pdMS_TO_TICKS(CONFIG_APP_CAN_POLL_INTERVAL_MS));
    }

    LOG_INFO(LOG_MOD_CAN, "Timestamp deep coverage passed, resolution=%u ns\r\n",
             timestamp_resolution_ns);
    return CAN_OK;
}

static can_status_en can_prepare_dual_instance_external_mode(void)
{
    can_status_en status;

    if (can_is_instance_initialized(can_tx_instance)) {
        status = can_deinit(can_tx_instance);
        if (status != CAN_OK) {
            LOG_ERROR(LOG_MOD_CAN, "can_deinit(CAN%d) failed, status = %d\r\n",
                      can_tx_instance, status);
            return status;
        }
        can_set_instance_initialized(can_tx_instance, false);
    }

    if ((can_rx_instance != can_tx_instance) &&
        can_is_instance_initialized(can_rx_instance)) {
        status = can_deinit(can_rx_instance);
        if (status != CAN_OK) {
            LOG_ERROR(LOG_MOD_CAN, "can_deinit(CAN%d) failed, status = %d\r\n",
                      can_rx_instance, status);
            return status;
        }
        can_set_instance_initialized(can_rx_instance, false);
    }

    if (!app_can_board_route_init()) {
        return CAN_ERROR;
    }

    can_dual_instance_external_mode = true;
    return CAN_OK;
}

/**
 * \brief Run consolidated positive functional coverage.
 *
 * \return CAN_OK on success or an error code on failure.
 */
can_status_en functional_coverage_test(void)
{
    can_status_en status;
    bool classic_extended;
    bool fd_extended;

#if CONFIG_APP_CAN_FUNCTIONAL_CLASSIC_FRAME_EXTENDED
    classic_extended = true;
#else
    classic_extended = false;
#endif

#if CONFIG_APP_CAN_FUNCTIONAL_FD_FRAME_EXTENDED
    fd_extended = true;
#else
    fd_extended = false;
#endif

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");

    LOG_INFO(LOG_MOD_CAN, "FUNCTIONAL_COVERAGE\r\n");

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");

    status = functional_filter_coverage_test();
    if (status != CAN_OK) {
        return status;
    }

    status = classic_dlc_sweep_test(classic_extended);
    if (status != CAN_OK) {
        return status;
    }

    status = fd_matrix_test(fd_extended);
    if (status != CAN_OK) {
        return status;
    }

    status = rx_accept_all_loopback_test();
    if (status != CAN_OK) {
        return status;
    }

    status = scheduled_tx_loopback_test();
    if (status != CAN_OK) {
        return status;
    }

    status = burst_loopback_test();
    if (status != CAN_OK) {
        return status;
    }

    status = timestamp_deep_check_test();
    if (status != CAN_OK) {
        return status;
    }

    status = dual_instance_tx_rx_test();
    if (status == CAN_OK) {
        LOG_INFO(LOG_MOD_CAN, "FUNCTIONAL_COVERAGE test passed.\r\n");
    }

    return status;
}

/**
 * \brief Run the configured dual-instance transfer coverage.
 *
 * \return Status code indicating success or the reason for failure.
 */
can_status_en dual_instance_tx_rx_test(void)
{
    static const can_instance_en tx_instances[] = { CAN0, CAN1 };
    static const can_instance_en rx_instances[] = { CAN1, CAN0 };
    static const uint32_t dual_std_ids[] = { CONFIG_APP_CAN_DUAL_INSTANCE_TEST_STD_ID };
    static const uint32_t dual_ext_ids[] = { CONFIG_APP_CAN_DUAL_INSTANCE_TEST_EXT_ID };
    can_status_en status;
    can_tx_frame_t tx_frame;
    can_rx_filter_t filter;
    can_loopback_test_desc_t desc;
    size_t direction;
    size_t id_index;
    uint8_t dlc_code;
    uint8_t dlc;
    uint8_t brs;
    uint8_t esi;
    bool is_extended;
    const uint32_t *id_list;
    size_t id_count;
    uint32_t can_id;
    char test_label[CONFIG_APP_CAN_TEST_LABEL_DUAL_LEN];

    LOG_INFO(LOG_MOD_CAN, "Dual-instance variant: %s\r\n",
             can_dual_instance_variant_name());

    status = can_prepare_dual_instance_external_mode();
    if (status != CAN_OK) {
        return status;
    }

    status = init_and_set_configuration_instance(can_tx_instance);
    if (status != CAN_OK) {
        return status;
    }

    status = init_and_set_configuration_instance(can_rx_instance);
    if (status != CAN_OK) {
        return status;
    }

#if CONFIG_APP_CAN_TEST_CASE_DUAL_INSTANCE_TX_RX && !CONFIG_APP_CAN_DUAL_INSTANCE_VARIANT_MATRIX
    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");
    LOG_INFO(LOG_MOD_CAN, "DUAL_INSTANCE_TX_RX\r\n");
    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");
    can_prepare_dual_instance_frame(&tx_frame, &filter, &desc);
    snprintf(test_label, sizeof(test_label),
             "dual_single id=0x%08X dlc=%u ext=0 fd=0 rtr=0",
             (unsigned int)desc.expected_id, desc.expected_dlc);
    status = can_run_dual_instance_transfer(can_tx_instance, can_rx_instance,
                                            test_label, &tx_frame, &filter, &desc);
    if (status == CAN_OK) {
        LOG_INFO(LOG_MOD_CAN, "DUAL_INSTANCE_TX_RX test passed.\r\n");
    }
    return status;
#endif

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");

    LOG_INFO(LOG_MOD_CAN, "DUAL_INSTANCE_MATRIX\r\n");

    LOG_INFO(LOG_MOD_CAN, "============================================================\r\n");

    for (direction = 0u; direction < sizeof(tx_instances) / sizeof((tx_instances)[0]); direction++) {
        for (is_extended = false; ; is_extended = true) {
            id_list = is_extended ? dual_ext_ids : dual_std_ids;
            id_count = is_extended ? sizeof(dual_ext_ids) / sizeof((dual_ext_ids)[0]) :
                                     sizeof(dual_std_ids) / sizeof((dual_std_ids)[0]);

            for (id_index = 0u; id_index < id_count; id_index++) {
                can_id = id_list[id_index];

                for (dlc = 0u; dlc <= CAN_MAX_DATA_LENGTH_CLASSIC; dlc++) {
                    can_prepare_classic_frame(&tx_frame, can_id, is_extended, dlc, false);
                    can_prepare_filter(&filter, can_id,
                                       is_extended ? CAN_EXT_ID_MASK : CAN_STD_ID_MASK);
                    can_init_loopback_desc(&desc, can_id, dlc,
                                           is_extended, false, false, false, false, false);
                    snprintf(test_label, sizeof(test_label),
                             "dual_classic CAN%d->CAN%d id=0x%08X dlc=%u ext=%u",
                             tx_instances[direction], rx_instances[direction],
                             (unsigned int)can_id, dlc, is_extended);
                    status = can_run_dual_instance_transfer(tx_instances[direction],
                                                            rx_instances[direction],
                                                            test_label, &tx_frame,
                                                            &filter, &desc);
                    if (status != CAN_OK) {
                        return status;
                    }
                }

                for (dlc_code = 0u; dlc_code < CONFIG_APP_CAN_FD_DLC_CODE_COUNT; dlc_code++) {
                    dlc = can_fd_dlc_to_bytes(dlc_code);
                    for (brs = CONFIG_APP_CAN_FD_FLAG_MIN; brs <= CONFIG_APP_CAN_FD_FLAG_MAX; brs++) {
                        for (esi = CONFIG_APP_CAN_FD_FLAG_MIN; esi <= CONFIG_APP_CAN_FD_FLAG_MAX; esi++) {
                            can_prepare_fd_frame(&tx_frame, can_id, is_extended, dlc,
                                                 (brs != 0u), (esi != 0u));
                            can_prepare_filter(&filter, can_id,
                                               is_extended ? CAN_EXT_ID_MASK : CAN_STD_ID_MASK);
                            can_init_loopback_desc(&desc, can_id, dlc,
                                                   is_extended, true, false,
                                                   (brs != 0u), (esi != 0u), false);
                            snprintf(test_label, sizeof(test_label),
                                     "dual_fd CAN%d->CAN%d id=0x%08X dlc=%u ext=%u brs=%u esi=%u",
                                     tx_instances[direction], rx_instances[direction],
                                     (unsigned int)can_id, dlc, is_extended, brs, esi);
                            status = can_run_dual_instance_transfer(tx_instances[direction],
                                                                    rx_instances[direction],
                                                                    test_label, &tx_frame,
                                                                    &filter, &desc);
                            if (status != CAN_OK) {
                                return status;
                            }
                        }
                    }
                }
            }

            if (is_extended) {
                break;
            }
        }
    }

    LOG_INFO(LOG_MOD_CAN, "DUAL_INSTANCE_MATRIX test passed.\r\n");
    return CAN_OK;
}

/**
 * \brief CAN sample task entry.
 *
 * Runs the selected CAN sample test flow, logs result, deinitializes the
 * used CAN instance(s), and then deletes the task.
 *
 * \param pvParameters Task parameter, unused by this sample.
 */
static void can_sample_task(void *pvParameters)
{
    can_status_en status;
    can_status_en deinit_status;

    (void)pvParameters;

    LOG_INFO(LOG_MOD_CAN, "CAN sample application started.\r\n");
    LOG_INFO(LOG_MOD_CAN, "Selected test case: %s\r\n", can_test_case_name());

#if CONFIG_APP_CAN_TEST_CASE_DUAL_INSTANCE_TX_RX
    status = dual_instance_tx_rx_test();
#else
    status = init_and_set_configuration_instance(can_instance);
#if CONFIG_APP_CAN_TEST_CASE_LOOPBACK_TX
    if (status == CAN_OK) {
        status = classic_loopback_test();
    }
#elif CONFIG_APP_CAN_TEST_CASE_LOOPBACK_FD
    if (status == CAN_OK) {
        status = fd_loopback_test();
    }
#elif CONFIG_APP_CAN_TEST_CASE_CLASSIC_RTR_STD_EXT
    if (status == CAN_OK) {
        status = classic_rtr_test();
    }
#elif CONFIG_APP_CAN_TEST_CASE_SCHEDULED_TX_LOOPBACK
    if (status == CAN_OK) {
        status = scheduled_tx_loopback_test();
    }
#elif CONFIG_APP_CAN_TEST_CASE_RX_ACCEPT_ALL_LOOPBACK
    if (status == CAN_OK) {
        status = rx_accept_all_loopback_test();
    }
#elif CONFIG_APP_CAN_TEST_CASE_FUNCTIONAL_COVERAGE
    if (status == CAN_OK) {
        status = functional_coverage_test();
    }
#else
    if (status == CAN_OK) {
        LOG_ERROR(LOG_MOD_CAN, "Unsupported CAN sample configuration for '%s'.\r\n",
                  can_test_case_name());
        status = CAN_ERROR_UNSUPPORTED;
    }
#endif
#endif

    if (status != CAN_OK) {
        LOG_ERROR(LOG_MOD_CAN, "CAN sample application failed, status = %d\r\n", status);
    } else {
        LOG_INFO(LOG_MOD_CAN, "CAN sample application completed successfully.\r\n");
    }

    if (can_tx_instance_initialized && (can_tx_instance != can_instance)) {
        deinit_status = can_deinit(can_tx_instance);
        if (deinit_status != CAN_OK) {
            LOG_ERROR(LOG_MOD_CAN, "can_deinit(CAN%d) failed, status = %d\r\n",
                      can_tx_instance, deinit_status);
        }
        can_set_instance_initialized(can_tx_instance, false);
    }

    if (can_instance_initialized) {
        deinit_status = can_deinit(can_instance);
        if (deinit_status != CAN_OK) {
            LOG_ERROR(LOG_MOD_CAN, "can_deinit(CAN%d) failed, status = %d\r\n",
                      can_instance, deinit_status);
        }
        can_set_instance_initialized(can_instance, false);
    }

    if (can_rx_instance_initialized &&
        (can_rx_instance != can_instance) &&
        (can_rx_instance != can_tx_instance)) {
        deinit_status = can_deinit(can_rx_instance);
        if (deinit_status != CAN_OK) {
            LOG_ERROR(LOG_MOD_CAN, "can_deinit(CAN%d) failed, status = %d\r\n",
                      can_rx_instance, deinit_status);
        }
        can_set_instance_initialized(can_rx_instance, false);
    }

    vTaskDelete(NULL);
}

/**
 * \brief Starts the CAN sample application execution flow.
 */
void can_sample_app_task(void)
{
    xTaskCreateStatic(
        can_sample_task,
        "CAN_SAMPLE_APP",
        (CONFIG_APP_CAN_TASK_STACK_MULTIPLIER * configMINIMAL_STACK_SIZE),
        NULL,
        (tskIDLE_PRIORITY + CONFIG_APP_CAN_TASK_PRIORITY_OFFSET),
        xStackCan,
        &xTaskBufferCan
    );
}
