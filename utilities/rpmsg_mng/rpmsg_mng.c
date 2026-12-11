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

/*
 * RPMSG-Lite Ping-Pong Remote Application
 *
 * This is the remote (secondary) application that listens for PING messages
 * and responds with PONG messages to the master application.
 */

/* ****************************** Include files ********************************* */

#include "../../third_party/rpmsg-lite/lib/include/rpmsg_lite.h"
#include "sm_rt_module.h"
#include "rpmsg_queue.h"
#include "rpmsg_ns.h"
#include "logger.h"

/*************************** Variable Definitions *****************************/
#define DEFAULT_TASK_STACK_DEPTH             1024
#define RPMSG_MNG_STACK_DEPTH                (DEFAULT_TASK_STACK_DEPTH * 3)
#define RPMSG_MNG_TASK_PRIORITY              (tskIDLE_PRIORITY + 1)

StackType_t  xStackRpmsgMng[RPMSG_MNG_STACK_DEPTH];
StaticTask_t xTaskBufferRpmsgMng;

/* *************************** Configuration **************************** */
#define VRING_BASE_ADDRESS          0xB0000000
#define RPMSG_LITE_SHMEM_BASE       VRING_BASE_ADDRESS
#define RPMSG_LITE_SHMEM_SIZE       0x8000 + 0x8000 + 0xf0000               /* 192KB shared memory (256 buffers + 2×32KB vrings) */
#define RPMSG_LITE_LINK_ID          0
#define RL_PLATFORM_RPMSG_LINK_ID   RPMSG_LITE_LINK_ID

/* Ping-pong configuration */
#define LOCAL_EPT_ADDR              30  /* Let Linux assign endpoint address */
#define INITIAL_MESSAGE             "pingpong!"
#define SERVICE_NAME                "rpmsg-client-pingpong"
#define RPMSG_LITE_NS_ANNOUNCE_STRING "rpmsg-client-pingpong"
#define MAX_PINGPONG_COUNT          100


/* *************************** Global Variables ***************************/
/* Global variables */
static struct rpmsg_lite_instance *g_rpmsg_instance = NULL;
static struct rpmsg_lite_endpoint *g_ept = NULL;
static struct rpmsg_lite_ns_handle *g_ns_handle = NULL;
static rpmsg_queue_handle g_queue = NULL;

/* *************************** MPU Configuration ***************************/

/* Statistics */
static volatile uint32_t g_messages_received = 0;
static volatile uint32_t g_responses_sent = 0;
static volatile bool g_ping_pong_active = true;

/* *************************** Utility Functions **************************** */
#define GET_VALUE(a)                (*(volatile unsigned int*)((a)))
#define SET_VALUE(a, v)             ((*(volatile unsigned int*)((a))) = (v))
static void app_nameservice_isr_cb(uint32_t new_ept, const char *new_ept_name, uint32_t flags, void *user_data)
{
    LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] Received new endpoint: %s, addr: %d\n", new_ept_name, new_ept);

}

/* *************************** Remote Ping-Pong Task **************************** */
 void vRpmsgMngTask(void *pvParameters)
{
    LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] Ping-pong task started\n");

    /* Initialize platform */
    platform_init();

    /* Wait for link to be ready */
    LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] Waiting for RPMSG link... 0x%x\n",RPMSG_LITE_SHMEM_BASE);

    /* Initialize RPMSG remote */
    g_rpmsg_instance = rpmsg_lite_remote_init((void *)RPMSG_LITE_SHMEM_BASE,
                                              RPMSG_LITE_LINK_ID,
                                              RL_NO_FLAGS);

    if (g_rpmsg_instance == RL_NULL) {
        LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] Failed to initialize RPMSG remote\n");
        vTaskDelete(NULL);
        return;
    }

    LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] RPMSG remote initialized successfully\n");

    /* Wait for link to come up */
    while (!rpmsg_lite_is_link_up(g_rpmsg_instance)) {
     //  LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] RPMSG link is not up\n");
        vTaskDelay(pdMS_TO_TICKS(100));
    }
    LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] RPMSG link is up\n");

    /* Create queue and endpoint */
    g_queue = rpmsg_queue_create(g_rpmsg_instance);
    if (g_queue == RL_NULL) {
        LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] Failed to create queue\n");
        vTaskDelete(NULL);
        return;
    }
    LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] RPMSG queue created successfully\n");
    g_ept = rpmsg_lite_create_ept(g_rpmsg_instance, LOCAL_EPT_ADDR,
                                  rpmsg_queue_rx_cb, g_queue);
    if (g_ept == RL_NULL) {
        LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] Failed to create endpoint\n");
        vTaskDelete(NULL);
        return;
    }
    LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] RPMSG endpoint created successfully\n");
    g_ns_handle = rpmsg_ns_bind(g_rpmsg_instance, RL_NULL, ((void *)0));

    LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] rpmsg_ns_bind \n");

    g_ns_handle = rpmsg_ns_bind(g_rpmsg_instance, app_nameservice_isr_cb, ((void *)0));

    if (g_ns_handle == RL_NULL) {
        LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] rpmsg_ns_bind failed\n");
    } else {
        LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] rpmsg_ns_bind success\n");
    }
    /* Announce service to master */
    int32_t result = rpmsg_ns_announce(g_rpmsg_instance, g_ept, SERVICE_NAME, RL_NS_CREATE);
    if (result != RL_SUCCESS) {
        LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] Failed to announce service, error: %d\n", result);
    } else {
        LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] Service announced successfully with endpoint addr: %d\n", g_ept->addr);
    }
    LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] RPMSG service announced successfully\n");

    LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] Ready to receive messages from Linux client...\n");

    /* Listen for messages from Linux client and respond accordingly */
    char rx_buffer[32];
    uint32_t rx_len;
    uint32_t src_addr;
    unsigned int pingpong_counter;

    while (g_ping_pong_active) {
        /* Wait for message from Linux client */
        result = rpmsg_queue_recv(g_rpmsg_instance, g_queue,
                                  &src_addr, rx_buffer, sizeof(rx_buffer),
                                  &rx_len, RL_BLOCK);

        if (result == RL_SUCCESS) {
            g_messages_received++;

            /* Check if it's the initial string message */
            if (rx_len == strlen(INITIAL_MESSAGE) &&
                strncmp(rx_buffer, INITIAL_MESSAGE, rx_len) == 0) {

                LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] Received initial message: %s from addr 0x%x\n",
                         INITIAL_MESSAGE, src_addr);
                /* No response needed for initial message, Linux will send counter next */

            } else if (rx_len == sizeof(unsigned int)) {
                /* This is a counter message */
                pingpong_counter = *(unsigned int *)rx_buffer;
/*                 LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] Received pingpong counter %d from addr 0x%x\n",
                         pingpong_counter, src_addr); */

                /* Check if we should stop (Linux stops after 100) */
                if (pingpong_counter > MAX_PINGPONG_COUNT) {
                    LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] Pingpong limit reached, stopping\n");
                    g_ping_pong_active = false;
                    break;
                }

                /* Increment counter and send back */
                pingpong_counter++;
                result = rpmsg_lite_send(g_rpmsg_instance, g_ept,
                                         src_addr, (char *)&pingpong_counter,
                                         sizeof(pingpong_counter), RL_BLOCK);

                if (result == RL_SUCCESS) {
                    g_responses_sent++;
/*                     LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] Sent pingpong counter %d to addr 0x%x\n",
                             pingpong_counter, src_addr); */
                } else {
                    LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] Failed to send counter, error: %d\n", result);
                }
            } else {
                /* Unknown message format */
                rx_buffer[rx_len < sizeof(rx_buffer) ? rx_len : sizeof(rx_buffer)-1] = '\0';
                LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] Received unexpected message (len=%d): %s from addr 0x%x\n",
                         rx_len, rx_buffer, src_addr);
            }
        } else {
            LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] Failed to receive message, error: %d\n", result);
            vTaskDelay(pdMS_TO_TICKS(100));
        }
    }

    LOG_INFO(LOG_MOD_SYSTEM, "[REMOTE] Ping-pong completed. Messages received: %d, Responses sent: %d\n",
             g_messages_received, g_responses_sent);

    /* Cleanup */
    if (g_ept) {
        rpmsg_lite_destroy_ept(g_rpmsg_instance, g_ept);
    }
    if (g_queue) {
        rpmsg_queue_destroy(g_rpmsg_instance, g_queue);
    }
    if (g_rpmsg_instance) {
        rpmsg_lite_deinit(g_rpmsg_instance);
    }

    /* Keep task running */
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void __attribute__((used)) rpmsg_mng_task(void)
{
    TaskHandle_t handle;

    handle = xTaskCreateStatic(
                    vRpmsgMngTask,
                    "RPMSG_Mng",
                    RPMSG_MNG_STACK_DEPTH,     /* Stack depth (in words) */
                    NULL,                          /* Task parameter */
                    RPMSG_MNG_TASK_PRIORITY,      /* Task priority */
                    xStackRpmsgMng,                   /* Stack buffer */
                    &xTaskBufferRpmsgMng              /* Task control block (TCB) */
                  );

}

DECLARE_RT_MODULE(rpmsg_mng, 0, NULL, rpmsg_mng_task, NULL, NULL);