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
* \file    lp_disp_rpmsg.h
*
* \brief   This file contains the RPMsg display integration API used to
*          receive panel timing-generator configuration messages from the
*          Linux host and exchange status with the LP_DISP module.
*
*/

#ifndef __LP_DISP_RPMSG_H__
#define __LP_DISP_RPMSG_H__

#include <stdint.h>

/* ======================== RPmsg Display Integration ======================== */

/* RPmsg service name for display TG config */
#define LP_DISP_RPMSG_SERVICE_NAME    "rpmsg-disp"
#define LP_DISP_RPMSG_ENDPOINT        31  /* MCU display RPMsg endpoint (avoid ping-pong collision at 30) */

#define LP_DISP_RPMSG_LOG_ENABLE  0
#if LP_DISP_RPMSG_LOG_ENABLE
    #define LP_DISP_RPMSG_LOG(fmt, ...)  LOG_INFO(LOG_MOD_LCDC, fmt, ##__VA_ARGS__)
#else
    #define LP_DISP_RPMSG_LOG(fmt, ...)  ((void)0)
#endif

/* Message types */
typedef enum {
    LP_DISP_RPMSG_MSG_CONFIG = 0x01,    /* Linux -> MCU: panel display config */
    LP_DISP_RPMSG_MSG_ACK = 0x02,       /* MCU -> Linux: config acknowledgement */
    LP_DISP_RPMSG_MSG_ERROR = 0x03      /* MCU -> Linux: config apply error */
} lp_disp_rpmsg_msg_type_t;

/* Display configuration message exchanged over RPMsg */
typedef struct {
    uint32_t msg_type;
    uint32_t xres;
    uint32_t yres;
    uint32_t orientation; // Reserved for future feature addition.
    uint32_t status;
} lp_disp_rpmsg_cfg_msg_t;

/* Message size constant for validation */
#define LP_DISP_RPMSG_CFG_MSG_SIZE   sizeof(lp_disp_rpmsg_cfg_msg_t)

/**
 * \brief Initialize display RPMsg communication.
 *
 * Creates the RPMsg endpoint and task used to receive timing
 * generator configuration messages from the Linux host.
 */
void lp_disp_rpmsg_init(void);

/**
 * \brief Stop the display RPMsg task and release its runtime resources.
 *
 * \param[in] timeout_ms Timeout in milliseconds. Use 0 to wait indefinitely.
 * \return 0 on success, or a negative error code if the stop operation times out.
 */
int lp_disp_rpmsg_stop(uint32_t timeout_ms);

/**
 * \brief Apply a timing-generator configuration received from Linux.
 *
 * \param[in] config Panel timing-generator configuration message.
 * \return 0 on success, or a negative error code on failure.
 */
int lp_disp_lcdc_apply_config(const lp_disp_rpmsg_cfg_msg_t *config);

/**
 * \brief Get the last timing-generator configuration received over RPMsg.
 *
 * \return Pointer to the current cached timing-generator configuration.
 */
const lp_disp_rpmsg_cfg_msg_t *lp_disp_rpmsg_get_config(void);

#endif /* __LP_DISP_RPMSG_H__ */