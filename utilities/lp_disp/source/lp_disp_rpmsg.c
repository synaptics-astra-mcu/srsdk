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
* \file    lp_disp_rpmsg.c
*
* \brief   This file contains the MCU display RPMsg handler. It implements
*          an independent display RPMsg endpoint and task that receives
*          panel timing-generator configuration from Linux, using a
*          separate RPMsg endpoint (31) to avoid collision with the
*          ping-pong test code (endpoint 30).
*
*/

#include <string.h>
#include "rpmsg_lite.h"
#include "rpmsg_queue.h"
#include "rpmsg_ns.h"
/* When rpmsg_mng is compiled in, reuse its singleton instance to avoid
 * a second rpmsg_lite_remote_init() on the same shmem which corrupts vrings. */
#ifdef CONFIG_MODULE_RPMSG_MNG_ENABLED
#include "rpmsg_mng.h"
#endif
#include "logger.h"
#include "rpmsg/lp_disp_rpmsg.h"
#include "lp_disp_lcdc.h"
#include "FreeRTOS.h"
#include "task.h"

/* ======================== Configuration ======================== */
#define LP_DISP_RPMSG_STACK_DEPTH              (1024 * 3)
#define LP_DISP_RPMSG_TASK_PRIORITY            (tskIDLE_PRIORITY + 1)
/* After link-up the Linux NS endpoint (addr 53) may not be ready yet.
 * Wait this long before sending the service announce once Linux has
 * published at least one NS create event for the current link. */
#define LP_DISP_RPMSG_ANNOUNCE_INITIAL_DELAY_MS 200U
/* If Linux does not emit an observable NS create callback after link-up,
 * send one bounded fallback announce so the service is still discoverable
 * across reboot paths where the NS timing is asymmetric. */
#define LP_DISP_RPMSG_ANNOUNCE_FALLBACK_DELAY_MS 2000U
#define LP_DISP_RPMSG_RECV_TIMEOUT_MS           500U
#define LP_DISP_RPMSG_MNG_POLL_INTERVAL_MS      100U
#define LP_DISP_RPMSG_MNG_LOG_INTERVAL_MS       1000U
#define LP_DISP_RPMSG_LINK_POLL_INTERVAL_MS     100U
#define LP_DISP_RPMSG_LINK_LOG_INTERVAL_MS      1000U
#define LP_DISP_RPMSG_STOP_POLL_INTERVAL_MS     20U

/* Standalone mode (no rpmsg_mng): disp task creates its own rpmsg instance */
#ifndef CONFIG_MODULE_RPMSG_MNG_ENABLED
#define VRING_BASE_ADDRESS      0xB0000000
#define RPMSG_LITE_SHMEM_BASE   VRING_BASE_ADDRESS
#define RPMSG_LITE_LINK_ID      0
#endif

/* ======================== Global Variables ======================== */
static struct rpmsg_lite_instance *g_disp_rpmsg_instance = NULL;
static struct rpmsg_lite_endpoint *g_disp_ept = NULL;
static rpmsg_ns_handle g_disp_ns_handle = NULL;
static rpmsg_queue_handle g_disp_queue = NULL;

/* Current display configuration storage (internal to RPMsg handler) */
static lp_disp_rpmsg_cfg_msg_t g_curr_disp_config = {0};

static volatile uint32_t g_disp_host_ns_seen = 0U;
static volatile uint32_t g_disp_announced_for_link = 0U;
static volatile uint32_t g_disp_rpmsg_stop_requested = 0U;
static TaskHandle_t g_disp_rpmsg_task = NULL;
static StackType_t *g_disp_rpmsg_task_stack = NULL;
static StaticTask_t *g_disp_rpmsg_task_tcb = NULL;

static void lp_disp_rpmsg_release_runtime(void)
{
    if (g_disp_rpmsg_instance && g_disp_ns_handle) {
        (void)rpmsg_ns_unbind(g_disp_rpmsg_instance, g_disp_ns_handle);
        g_disp_ns_handle = NULL;
    }

    if (g_disp_rpmsg_instance && g_disp_ept) {
        (void)rpmsg_lite_destroy_ept(g_disp_rpmsg_instance, g_disp_ept);
        g_disp_ept = NULL;
    }

    if (g_disp_rpmsg_instance && g_disp_queue) {
        (void)rpmsg_queue_destroy(g_disp_rpmsg_instance, g_disp_queue);
        g_disp_queue = NULL;
    }

#ifndef CONFIG_MODULE_RPMSG_MNG_ENABLED
    if (g_disp_rpmsg_instance) {
        (void)rpmsg_lite_deinit(g_disp_rpmsg_instance);
    }
#endif

    g_disp_rpmsg_instance = NULL;
    g_disp_host_ns_seen = 0U;
    g_disp_announced_for_link = 0U;
    (void)memset(&g_curr_disp_config, 0, sizeof(g_curr_disp_config));
}

#ifdef CONFIG_MODULE_RPMSG_MNG_ENABLED
static struct rpmsg_lite_instance *lp_disp_rpmsg_wait_for_shared_rpmsg(void)
{
    struct rpmsg_lite_instance *instance;
    TickType_t start_tick;
    TickType_t last_log_tick;
    TickType_t now;
    uint32_t waited_ms;

    start_tick = xTaskGetTickCount();
    last_log_tick = start_tick;

    LP_DISP_RPMSG_LOG("[DISP_RPMSG] Waiting for rpmsg_mng instance/link-up\n");

    while (1) {
        if (g_disp_rpmsg_stop_requested) {
            LP_DISP_RPMSG_LOG("[DISP_RPMSG] Stop requested while waiting shared RPMsg\n");
            return RL_NULL;
        }

        instance = rpmsg_mng_get_instance();
        now = xTaskGetTickCount();
        waited_ms = (uint32_t)((now - start_tick) * portTICK_PERIOD_MS);

        if (instance == RL_NULL) {
            if ((now - last_log_tick) >= pdMS_TO_TICKS(LP_DISP_RPMSG_MNG_LOG_INTERVAL_MS)) {
                LP_DISP_RPMSG_LOG("[DISP_RPMSG] rpmsg_mng instance not ready after %u ms\n",
                               waited_ms);
                last_log_tick = now;
            }
        } else if (!rpmsg_lite_is_link_up(instance)) {
            if ((now - last_log_tick) >= pdMS_TO_TICKS(LP_DISP_RPMSG_MNG_LOG_INTERVAL_MS)) {
                LP_DISP_RPMSG_LOG("[DISP_RPMSG] rpmsg_mng instance present but link down after %u ms\n",
                               waited_ms);
                last_log_tick = now;
            }
        } else {
            LP_DISP_RPMSG_LOG("[DISP_RPMSG] rpmsg_mng ready after %u ms\n", waited_ms);
            return instance;
        }

        vTaskDelay(pdMS_TO_TICKS(LP_DISP_RPMSG_MNG_POLL_INTERVAL_MS));
    }
}
#endif

static void lp_disp_rpmsg_announce_service(const char *reason)
{
    int32_t result;

    if (!g_disp_rpmsg_instance || !g_disp_ept)
        return;

    result = rpmsg_ns_announce(g_disp_rpmsg_instance, g_disp_ept,
                               LP_DISP_RPMSG_SERVICE_NAME, RL_NS_CREATE);
    if (result == RL_SUCCESS) {
        LP_DISP_RPMSG_LOG("[DISP_RPMSG] Announce sent (%s) for '%s'\n",
                 reason, LP_DISP_RPMSG_SERVICE_NAME);
    } else {
        LOG_WARNING(LOG_MOD_LCDC, "[DISP_RPMSG] Announce failed (%s, rc=%d)\n",
                 reason, result);
    }
}

/* ======================== Nameservice Callback ======================== */
static void lp_disp_rpmsg_nameservice_cb(uint32_t new_ept, const char *new_ept_name,
                                   uint32_t flags, void *user_data)
{
    if ((flags == RL_NS_CREATE) &&
        (new_ept_name != NULL) &&
        (strcmp(new_ept_name, LP_DISP_RPMSG_SERVICE_NAME) != 0)) {
        g_disp_host_ns_seen = 1U;
    }

    LP_DISP_RPMSG_LOG("[DISP_RPMSG] NS: %s (addr: %d)\n",
             new_ept_name, new_ept);
}

/* ======================== ACK/Response Handler ======================== */
/**
 * Send acknowledgement or error response back to Linux
 */
static void lp_disp_rpmsg_send_response(uint32_t src_addr, int status,
                                   uint32_t xres, uint32_t yres)
{
    lp_disp_rpmsg_cfg_msg_t response = {0};
    int32_t result;

    if (!g_disp_ept || !g_disp_rpmsg_instance) {
        LOG_ERROR(LOG_MOD_LCDC, "[DISP_RPMSG] RPmsg not ready for response\n");
        return;
    }

    /* Prepare response message */
    response.msg_type = (status == 0) ? LP_DISP_RPMSG_MSG_ACK : LP_DISP_RPMSG_MSG_ERROR;
    response.xres = xres;
    response.yres = yres;
    response.status = (uint32_t)status;

    /* Send to Linux — use RL_DONT_BLOCK because Linux may be in suspend
     * (mailbox interrupt disabled) when this response is sent.  A blocking
     * send would spin forever waiting for the virtqueue buffer to be freed,
     * causing an MCU deadlock.  Drop the ACK silently on failure; Linux
     * does not wait for it (fire-and-forget send on Linux side). */
    result = rpmsg_lite_send(g_disp_rpmsg_instance, g_disp_ept,
                             src_addr, (void *)&response, sizeof(response),
                             RL_DONT_BLOCK);

    if (result == RL_SUCCESS) {
        LP_DISP_RPMSG_LOG("[DISP_RPMSG] Response sent (type: %s, %ux%u)\n",
                 (status == 0) ? "ACK" : "ERROR", xres, yres);
    } else {
        LOG_ERROR(LOG_MOD_LCDC, "[DISP_RPMSG] Failed to send response (error: %d)\n", result);
    }
}

/* ======================== RPmsg Task ======================== */
/**
 * MCU display RPmsg message handler task
 * Listens for TG config messages from Linux and applies them to display hardware
 */
static void vLP_DispRpmsgTask(void *pvParameters)
{
    int32_t result;
    char rx_buffer[sizeof(lp_disp_rpmsg_cfg_msg_t)];
    uint32_t rx_len;
    uint32_t src_addr;
    lp_disp_rpmsg_cfg_msg_t *msg_data;
    int apply_status;
    uint32_t prev_link_up;
    TickType_t link_up_tick;

    LP_DISP_RPMSG_LOG("[DISP_RPMSG] Task started\n");
    g_disp_rpmsg_stop_requested = 0U;

#ifdef CONFIG_MODULE_RPMSG_MNG_ENABLED
    /*
     * Reuse the singleton RPMsg-lite instance managed by rpmsg_mng.
     * Creating a second rpmsg_lite_remote_init() on the same shmem/link
     * would corrupt the vring state and prevent NS announces from being
     * received by Linux.
     */
    g_disp_rpmsg_instance = lp_disp_rpmsg_wait_for_shared_rpmsg();

    if (g_disp_rpmsg_stop_requested) {
        goto task_exit;
    }

    if (g_disp_rpmsg_instance == RL_NULL) {
        LOG_ERROR(LOG_MOD_LCDC, "[DISP_RPMSG] RPmsg instance not available\n");
        goto task_exit;
    }

    LP_DISP_RPMSG_LOG("[DISP_RPMSG] Using shared RPmsg instance %p (link up)\n",
             g_disp_rpmsg_instance);
#else
    /* Standalone: no rpmsg_mng — create our own instance. */
    g_disp_rpmsg_instance = rpmsg_lite_remote_init(
        (void *)RPMSG_LITE_SHMEM_BASE, RPMSG_LITE_LINK_ID, RL_NO_FLAGS);

    LP_DISP_RPMSG_LOG("[DISP_RPMSG] Standalone rpmsg_lite_remote_init returned %p\n",
             g_disp_rpmsg_instance);

    if (g_disp_rpmsg_instance == RL_NULL) {
        LOG_ERROR(LOG_MOD_LCDC, "[DISP_RPMSG] Failed to init RPmsg\n");
        goto task_exit;
    }

    LP_DISP_RPMSG_LOG("[DISP_RPMSG] RPmsg initialized, waiting for link-up in task loop\n");
#endif

    /* Create message queue */
    g_disp_queue = rpmsg_queue_create(g_disp_rpmsg_instance);
    if (g_disp_queue == RL_NULL) {
        LOG_ERROR(LOG_MOD_LCDC, "[DISP_RPMSG] Failed to create queue\n");
        goto task_exit;
    }

    LP_DISP_RPMSG_LOG("[DISP_RPMSG] Queue created\n");

    /* Create endpoint at specified address */
    g_disp_ept = rpmsg_lite_create_ept(g_disp_rpmsg_instance,
                                       LP_DISP_RPMSG_ENDPOINT,
                                       rpmsg_queue_rx_cb, g_disp_queue);
    if (g_disp_ept == RL_NULL) {
        LOG_ERROR(LOG_MOD_LCDC, "[DISP_RPMSG] Failed to create endpoint\n");
        goto task_exit;
    }

    LP_DISP_RPMSG_LOG("[DISP_RPMSG] Endpoint created (addr: %d)\n",
             g_disp_ept->addr);

    /* Bind nameservice to receive NS announcements from Linux side */
    g_disp_ns_handle = rpmsg_ns_bind(g_disp_rpmsg_instance, lp_disp_rpmsg_nameservice_cb, NULL);
    if (g_disp_ns_handle == RL_NULL) {
        LOG_WARNING(LOG_MOD_LCDC, "[DISP_RPMSG] rpmsg_ns_bind failed\n");
    }

    prev_link_up = rpmsg_lite_is_link_up(g_disp_rpmsg_instance) ? 1U : 0U;
    link_up_tick = xTaskGetTickCount();
    g_disp_host_ns_seen = 0U;
    g_disp_announced_for_link = 0U;

    LP_DISP_RPMSG_LOG("[DISP_RPMSG] Ready to receive TG config from Linux\n");

    /* Main message receive loop */
    while (1) {
        if (g_disp_rpmsg_stop_requested) {
            LP_DISP_RPMSG_LOG("[DISP_RPMSG] Stop requested, exiting task loop\n");
            break;
        }

	result = rpmsg_queue_recv(g_disp_rpmsg_instance, g_disp_queue,
                                  &src_addr, rx_buffer, sizeof(rx_buffer),
                                  &rx_len, pdMS_TO_TICKS(LP_DISP_RPMSG_RECV_TIMEOUT_MS));

        if (result == RL_SUCCESS && rx_len == sizeof(lp_disp_rpmsg_cfg_msg_t)) {
            msg_data = (lp_disp_rpmsg_cfg_msg_t *)rx_buffer;

            if (msg_data->msg_type == LP_DISP_RPMSG_MSG_CONFIG) {
                LP_DISP_RPMSG_LOG("[DISP_RPMSG] RX TG_CONFIG: %ux%u\n",
                         msg_data->xres, msg_data->yres);

                /* Store configuration */
                memcpy(&g_curr_disp_config, msg_data, sizeof(lp_disp_rpmsg_cfg_msg_t));

                /* Apply configuration to MCU display hardware */
                apply_status = lp_disp_lcdc_apply_config(msg_data);

                /* Send ACK/NACK back to Linux based on result */
                lp_disp_rpmsg_send_response(src_addr, apply_status,
                                      msg_data->xres, msg_data->yres);

                LP_DISP_RPMSG_LOG("[DISP_RPMSG] TG config handled, waiting for next message.\n");
            } else {
                LOG_WARNING(LOG_MOD_LCDC, "[DISP_RPMSG] Unknown msg type: 0x%x\n",
                         msg_data->msg_type);
            }
        } else if (result != RL_SUCCESS) {
            /* Timeout/idle is expected when no host message is pending. */
        }

        {
            uint32_t link_up = rpmsg_lite_is_link_up(g_disp_rpmsg_instance) ? 1U : 0U;
            TickType_t now = xTaskGetTickCount();

            if (!link_up) {
                if (prev_link_up) {
                    LP_DISP_RPMSG_LOG("[DISP_RPMSG] Link down, reset announce state\n");
                }
                g_disp_host_ns_seen = 0U;
                g_disp_announced_for_link = 0U;
            } else if (!prev_link_up) {
                g_disp_host_ns_seen = 0U;
                g_disp_announced_for_link = 0U;
                link_up_tick = now;
                LP_DISP_RPMSG_LOG("[DISP_RPMSG] Link up, waiting for host NS\n");
            } else if (!g_disp_announced_for_link) {
                TickType_t elapsed = now - link_up_tick;

                if (g_disp_host_ns_seen &&
                    (elapsed >= pdMS_TO_TICKS(LP_DISP_RPMSG_ANNOUNCE_INITIAL_DELAY_MS))) {
                    lp_disp_rpmsg_announce_service("host-ns-ready");
                    g_disp_announced_for_link = 1U;
                } else if (elapsed >= pdMS_TO_TICKS(LP_DISP_RPMSG_ANNOUNCE_FALLBACK_DELAY_MS)) {
                    lp_disp_rpmsg_announce_service("fallback");
                    g_disp_announced_for_link = 1U;
                }
            }

            prev_link_up = link_up;
        }
    }

task_exit:
    lp_disp_rpmsg_release_runtime();
    g_disp_rpmsg_task = NULL;
    g_disp_rpmsg_stop_requested = 0U;
    LP_DISP_RPMSG_LOG("[DISP_RPMSG] Task exited\n");
    vTaskDelete(NULL);
}

/* ======================== Public API ======================== */

/**
 * \brief Initialize display RPMsg communication.
 *
 * Creates the RPMsg task, endpoint, queue, and nameservice handling used
 * by the LP display flow.
 */
void lp_disp_rpmsg_init(void)
{
    TaskHandle_t handle;

    LP_DISP_RPMSG_LOG("[DISP_RPMSG] Initializing display RPMsg...\n");

    if (g_disp_rpmsg_task != NULL) {
        LP_DISP_RPMSG_LOG("[DISP_RPMSG] Task already running, skip init\n");
        return;
    }

    /* Allocate stack for the task (static allocation) */
    g_disp_rpmsg_task_stack = (StackType_t *)pvPortMalloc(LP_DISP_RPMSG_STACK_DEPTH * sizeof(StackType_t));
    if (!g_disp_rpmsg_task_stack) {
        LOG_ERROR(LOG_MOD_LCDC, "[DISP_RPMSG] Failed to allocate task stack\n");
        return;
    }

    /* Allocate TCB buffer for the task (static allocation) */
    g_disp_rpmsg_task_tcb = (StaticTask_t *)pvPortMalloc(sizeof(StaticTask_t));
    if (!g_disp_rpmsg_task_tcb) {
        LOG_ERROR(LOG_MOD_LCDC, "[DISP_RPMSG] Failed to allocate task buffer\n");
        vPortFree(g_disp_rpmsg_task_stack);
        g_disp_rpmsg_task_stack = NULL;
        return;
    }

    /* Create task with static allocation */
    handle = xTaskCreateStatic(
        vLP_DispRpmsgTask,
        "LP_DISP_RPMSG",
        LP_DISP_RPMSG_STACK_DEPTH,
        NULL,
        LP_DISP_RPMSG_TASK_PRIORITY,
        g_disp_rpmsg_task_stack,
        g_disp_rpmsg_task_tcb
    );

    if (!handle) {
        LOG_ERROR(LOG_MOD_LCDC, "[DISP_RPMSG] Failed to create task\n");
        vPortFree(g_disp_rpmsg_task_stack);
        vPortFree(g_disp_rpmsg_task_tcb);
        g_disp_rpmsg_task_stack = NULL;
        g_disp_rpmsg_task_tcb = NULL;
        return;
    }

    g_disp_rpmsg_task = handle;
    g_disp_rpmsg_stop_requested = 0U;

    LP_DISP_RPMSG_LOG("[DISP_RPMSG] Task created successfully\n");
}

/**
 * \brief Stop display RPMsg task and release associated resources.
 *
 * \param[in] timeout_ms Stop timeout in milliseconds. Use 0 for no timeout.
 *
 * \return 0 on success, -1 on timeout.
 */
int lp_disp_rpmsg_stop(uint32_t timeout_ms)
{
    TickType_t start_tick;
    TickType_t now;

    if (g_disp_rpmsg_task == NULL) {
        lp_disp_rpmsg_release_runtime();
        if (g_disp_rpmsg_task_stack != NULL) {
            vPortFree(g_disp_rpmsg_task_stack);
            g_disp_rpmsg_task_stack = NULL;
        }
        if (g_disp_rpmsg_task_tcb != NULL) {
            vPortFree(g_disp_rpmsg_task_tcb);
            g_disp_rpmsg_task_tcb = NULL;
        }
        return 0;
    }

    LP_DISP_RPMSG_LOG("[DISP_RPMSG] Stop requested\n");
    g_disp_rpmsg_stop_requested = 1U;
    start_tick = xTaskGetTickCount();

    while (g_disp_rpmsg_task != NULL) {
        vTaskDelay(pdMS_TO_TICKS(LP_DISP_RPMSG_STOP_POLL_INTERVAL_MS));
        if (timeout_ms != 0U) {
            now = xTaskGetTickCount();
            if ((now - start_tick) >= pdMS_TO_TICKS(timeout_ms)) {
                LOG_ERROR(LOG_MOD_LCDC, "[DISP_RPMSG] Stop timeout after %u ms\n", timeout_ms);
                return -1;
            }
        }
    }

    if (g_disp_rpmsg_task_stack != NULL) {
        vPortFree(g_disp_rpmsg_task_stack);
        g_disp_rpmsg_task_stack = NULL;
    }
    if (g_disp_rpmsg_task_tcb != NULL) {
        vPortFree(g_disp_rpmsg_task_tcb);
        g_disp_rpmsg_task_tcb = NULL;
    }

    return 0;
}

/**
 * \brief Get cached display configuration received from Linux host.
 *
 * \return Pointer to the current RPMsg display configuration cache.
 */
const lp_disp_rpmsg_cfg_msg_t *lp_disp_rpmsg_get_config(void)
{
    return &g_curr_disp_config;
}

