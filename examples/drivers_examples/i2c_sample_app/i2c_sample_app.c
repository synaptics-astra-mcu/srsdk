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
 * \file	i2c_sample_app.c
 *
 * \brief	I2C Driver sample application
 */

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stdio.h>
#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "pinmux.h"
#include "logger.h"
#include "i2c_sample_app.h"


/*******************************************************************************
*                              Macro definitions
*******************************************************************************/

/**< Default stack depth for sample task */
#define DEFAULT_STACK_DEPTH                  (8 * configMINIMAL_STACK_SIZE)
/**< Task priority */
#define UC_MANAGER_TASK_PRIORITY             (tskIDLE_PRIORITY + 1)
/**< Task priority for target task */
#define UC_MANAGER_TARGET_TASK_PRIORITY      (tskIDLE_PRIORITY + 2)
/**< Task priority for controller task */
#define UC_MANAGER_CONTROLLER_TASK_PRIORITY  (tskIDLE_PRIORITY + 2)

/* I2C slave target address */
#if I2C_SINGLE_BOARD_MODE
    #define I2C_TARGET_ADDRESS               0x32
#elif I2C_DOUBLE_BOARD_MODE
    #define I2C_TARGET_ADDRESS               0x34
#endif

/* Select I2C instance: I2CM0, I2CM1, I2CS */
#define I2C_INST_M                           board_get_i2c_instance()
#define I2C_INST_S                           I2CS

#define SEMAPHORE_TIMEOUT                    5000

/*******************************************************************************
*                              Variable definitions
*******************************************************************************/
static StaticTask_t xTaskBufferTarget, xTaskBufferController;
static StackType_t xStackTarget[DEFAULT_STACK_DEPTH], xStackController[DEFAULT_STACK_DEPTH];
static SemaphoreHandle_t target_ready_semaphore;
static SemaphoreHandle_t i2c_controller_semaphore;
static SemaphoreHandle_t i2c_target_semaphore;

static volatile uint32_t i2c_event_flag        = 0;   /**< Flag for target event occurrence */
static volatile uint32_t i2c_event_type        = 0;   /**< Type of  target event triggered */
static volatile uint32_t i2c_event_master_flag = 0;   /**< Flag for controller event occurrence */
static volatile uint32_t i2c_event_master_type = 0;   /**< Type of  controller event triggered */

uint8_t match_count    = 0;    /**< Flag to track the match count */
uint8_t mismatch_count = 0;    /**< Flag to track the mismatch count */

/* 12 bytes */
static uint8_t controller_tx_buf[] = {
    0x02, 0x01, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
    0x29, 0x30, 0x31, 0x32
};

static uint8_t target_rx_buf[sizeof(controller_tx_buf)] = {0};

/* 12 bytes */
static uint8_t target_tx_buf[] = {
    0x02, 0x01, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
    0x29, 0x30, 0x31, 0x32
};

static uint8_t controller_rx_buf[sizeof(target_tx_buf)] = {0};

/**
 * Controller configuration used for sample app
 */
i2c_controller_config_t i2c_con_config = {
    .ten_bit_addr          = false,
    .speed                 = I2C_SPEED_FAST,
    .enable_bus_clear      = false,
    .clear_stuck_sda       = false,
    .scl_stuck_timeout_ms  = 1,
    .sda_stuck_timeout_ms  = 1
};

/**
 * Target configuration used for sample app
 */
i2c_target_config_t i2c_t_config = {
    .ten_bit_addr          = false,
    .speed                 = I2C_SPEED_FAST,
    .target_address        = I2C_TARGET_ADDRESS,
    .general_call_response = false,
    .scl_stuck_timeout_ms  = 1,
    .sda_stuck_timeout_ms  = 1
};

/**
 * Configuration for blocking/non-blocking read and write
 */
i2c_nonblocking_config_t write_cfg = {
    .buf       = controller_tx_buf,
    .size      = sizeof(controller_tx_buf),
    .send_stop = true
};

i2c_blocking_config_t config = {
    .buf         = controller_tx_buf,
    .size        = sizeof(controller_tx_buf),
    .timeout     = 10,
    .send_stop   = false
};

i2c_nonblocking_config_t read_non_block = {
    .buf       = controller_rx_buf,
    .size      = sizeof(controller_rx_buf),
    .send_stop = true
};

i2c_blocking_config_t read_config = {
    .buf        = controller_rx_buf,
    .size       = sizeof(controller_rx_buf),
    .timeout    = 10,
    .send_stop  = true
};

/*******************************************************************************
*                              Function definitions
*******************************************************************************/
/**
 * \brief            I²C event callback handler for controller and target modes.
 *
 * \details          This callback is invoked by the I²C driver when an event occurs on the specified
 *                   I²C instance. It records the event type, updates internal flags, logs the event, and
 *                   releases the appropriate semaphore to notify waiting tasks. The callback supports both
 *                   controller and target roles. If the function is called from within an interrupt
 *                   context, it uses the appropriate ISR-safe semaphore release function to ensure real-time
 *                   safety.
 *
 * \param id         I²C instance identifier (e.g., I2CM0, I2CM1, I2CS)
 * \param event_mask Bitmask representing one or more I²C events (e.g., read complete,
 *                   write complete, abort)
 * \param user_data  user-defined data pointer
 *
 * \return           void
 */
static void i2c_event_cb(i2c_instance_en id, i2c_event_en event_mask, void* user_data)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    if (id == I2C_INST_M) {
        i2c_event_master_type = event_mask;
        i2c_event_master_flag = 1;
        LOG_INFO(LOG_MOD_GENERIC, "[Controller] I2C Event: 0x%X\n", event_mask);

        if (xPortIsInsideInterrupt()) {
            xSemaphoreGiveFromISR(i2c_controller_semaphore, &xHigherPriorityTaskWoken);
        } else {
            xSemaphoreGive(i2c_controller_semaphore);
        }

    } else {
        i2c_event_type = event_mask;
        i2c_event_flag = 1;
        LOG_INFO(LOG_MOD_GENERIC, "[Target] I2C Event: 0x%X\n", event_mask);

        if (xPortIsInsideInterrupt()) {
            xSemaphoreGiveFromISR(i2c_target_semaphore, &xHigherPriorityTaskWoken);
        } else {
            xSemaphoreGive(i2c_target_semaphore);
        }
    }

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}


/**
 * \brief     Execute the I²C target task for validating I²C target mode APIs.
 *
 * \details   This task initializes and configures the I²C peripheral to operate in target mode
 *            (formerly known as slave mode). It registers the appropriate event callback and
 *            prepares the peripheral to either receive data from or transmit data to an I²C controller.
 *
 *            In controller-transmit scenarios, the task prepares to receive data using
 *            \ref i2c_target_prep_controller_write and verifies the integrity of the received data.
 *            In target-transmit scenarios, it prepares data using
 *            \ref i2c_target_prep_controller_read and waits for the controller to initiate
 *            a read operation.
 *
 *            The task uses semaphores to synchronize with the controller task in single-board mode
 *            and logs the results of all operations, including any transfer mismatches or
 *            abort events.
 *
 * \param[in] pvParams
 *
 * \return    void
 */
void i2c_target_task(void *pvParams)
{

    i2c_status_en ret = I2C_OK;
    /* Init and config */
    i2c_init(I2C_INST_S);
    i2c_disable(I2C_INST_S);
    i2c_target_set_config(I2C_INST_S, &i2c_t_config);
    if (i2c_target_get_config(I2C_INST_S, &i2c_t_config) == I2C_OK) {
        LOG_INFO(LOG_MOD_GENERIC,"ten_bit_addr: %d, general_call_response:%d, "
            "scl_stuck_timeout_ms:%d, sda_stuck_timeout_ms:%d, target_address:%d\n",
            i2c_t_config.ten_bit_addr, i2c_t_config.general_call_response,
            i2c_t_config.scl_stuck_timeout_ms, i2c_t_config.sda_stuck_timeout_ms,
            i2c_t_config.target_address);
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "Failed to get the target device configuration\n");
    }
    i2c_enable(I2C_INST_S);
    i2c_register_callback(I2C_INST_S, i2c_event_cb, NULL);

#if CONTROLLER_TRANSMIT
    /* Clear flags before prep */
    i2c_event_flag = 0;
    i2c_event_type = 0;
    LOG_INFO(LOG_MOD_GENERIC,"Target: Reading Starts...\n");
    /* Prepare to receive */
    ret = i2c_target_prep_controller_write(I2C_INST_S, target_rx_buf, sizeof(target_rx_buf));
    if (ret != I2C_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "Target: Failed to prep controller write: %d\n", ret);
        vTaskDelete(NULL);
    }
#if I2C_SINGLE_BOARD_MODE
    xSemaphoreGive(target_ready_semaphore);
#endif

    if (xSemaphoreTake(i2c_target_semaphore, pdMS_TO_TICKS(SEMAPHORE_TIMEOUT)) == pdTRUE) {
        LOG_INFO(LOG_MOD_GENERIC, "Target semaphore taken!\n");
    } else {
        LOG_INFO(LOG_MOD_GENERIC, "Target semaphore TIMEOUT!\n");
    }
    if ((i2c_event_type == I2C_EVENT_READ_COMPLETE) || (i2c_event_type == I2C_EVENT_STOP_DET)) {
        LOG_INFO(LOG_MOD_GENERIC, "Target: Data received:");
        for (size_t i = 0; i < sizeof(target_rx_buf); ++i) {
            LOG_INFO(LOG_MOD_GENERIC, "RX[%d] = 0x%02X\n", (int)i, target_rx_buf[i]);
            if (target_rx_buf[i] == controller_tx_buf[i]) {
                match_count++;
            } else {
                mismatch_count++;
            }
        }
    } else if (i2c_event_type == I2C_EVENT_ABORT) {
        LOG_ERROR(LOG_MOD_GENERIC, "Target: Transaction aborted.\n");
    } else {
        LOG_INFO(LOG_MOD_GENERIC, "Target: Unexpected event 0x%X\n", i2c_event_type);
    }

    if (mismatch_count == 0) {
        LOG_INFO(LOG_MOD_GENERIC, "All %d bytes matched!\n", match_count);
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "Match count: %d, Mismatch count: %d\n", match_count,
            mismatch_count);
    }
    match_count = 0;
    mismatch_count = 0;
#elif TARGET_TRANSMIT
    /* Clear flags before prep */
    i2c_event_flag = 0;
    i2c_event_type = 0;
    ret = i2c_target_prep_controller_read(I2C_INST_S, target_tx_buf, sizeof(target_tx_buf));
    if (ret != I2C_OK) {
        LOG_ERROR(LOG_MOD_GENERIC, "Target: Failed to prep controller read: %d\n", ret);
        vTaskDelete(NULL);
    }
#if I2C_SINGLE_BOARD_MODE
    /* Notify master */
    xSemaphoreGive(target_ready_semaphore);
#endif
    /* Wait for actual WRITE_COMPLETE or ABORT */
    if (xSemaphoreTake(i2c_target_semaphore, pdMS_TO_TICKS(SEMAPHORE_TIMEOUT)) == pdTRUE) {
        LOG_INFO(LOG_MOD_GENERIC, "Target semaphore taken!\n");
    } else {
        LOG_INFO(LOG_MOD_GENERIC, "Target semaphore TIMEOUT!\n");
    }
    if (i2c_event_type == I2C_EVENT_ABORT) {
        LOG_ERROR(LOG_MOD_GENERIC, "Non-Blocking target write failed due to NACK/invalid address\n");
    }
    else if (i2c_event_type == I2C_EVENT_WRITE_COMPLETE) {
        LOG_INFO(LOG_MOD_GENERIC, "Non-Blocking target write success with event type: %d\n",
            i2c_event_type);
    }
    else {
        LOG_INFO(LOG_MOD_GENERIC, "Non-Blocking target write with event type: %d\n",
            i2c_event_type);
    }
#endif
    vTaskDelete(NULL);
}

/**
 * \brief        Execute the I²C controller task for validating I²C controller APIs.
 *
 * \details      This task initializes, configures, and exercises the I²C controller peripheral.
 *               It sets up the controller instance, configures the target address, and optionally
 *               performs data transfers using blocking or non-blocking APIs.
 *
 *               In single-board mode, it waits for synchronization with the target task using semaphores.
 *               Depending on the configured mode, the controller either transmits data to the target or
 *               receives data from the target. Transfer completion is detected using event callbacks and
 *               synchronization semaphores.
 *
 *               The task logs all major configuration values, success/failure of API calls, and
 *               the integrity of data transmission through match/mismatch checks.
 *
 * \param[in]    pvParams
 *
 * \return       void
 */
void i2c_controller_task(void *pvParams)
{
    i2c_status_en ret = I2C_OK;
    uint32_t address = 0;
    /* Init and config */
    i2c_init(I2C_INST_M);
    i2c_disable(I2C_INST_M);
    i2c_controller_set_config(I2C_INST_M, &i2c_con_config);
    if (i2c_controller_get_config(I2C_INST_M, &i2c_con_config) == I2C_OK) {
        LOG_INFO(LOG_MOD_GENERIC,"ten_bit_addr: %d, enable_bus_clear:%d, clear_stuck_sda:%d, "
            "scl_stuck_timeout_ms:%d, sda_stuck_timeout_ms:%d\n", i2c_con_config.ten_bit_addr,
            i2c_con_config.enable_bus_clear, i2c_con_config.clear_stuck_sda,
            i2c_con_config.scl_stuck_timeout_ms, i2c_con_config.sda_stuck_timeout_ms);
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "Failed to get the controller device configuration\n");
    }
    i2c_controller_set_target_address(I2C_INST_M, I2C_TARGET_ADDRESS);
    if (i2c_controller_get_target_address(I2C_INST_M, &address) == I2C_OK) {
        LOG_INFO(LOG_MOD_GENERIC, "Controller target address: 0x%02X\n", address);
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "Failed to get I2C target address\n");
    }
    i2c_enable(I2C_INST_M);
    i2c_register_callback(I2C_INST_M, i2c_event_cb, NULL);
#if CONTROLLER_TRANSMIT
    #if I2C_SINGLE_BOARD_MODE
        if (xSemaphoreTake(target_ready_semaphore, SEMAPHORE_TIMEOUT / portTICK_PERIOD_MS) == pdTRUE) {
             LOG_INFO(LOG_MOD_GENERIC, "Semaphore successfully taken\n");
        } else {
             LOG_ERROR(LOG_MOD_GENERIC, "Semaphore take failed\n");
        }
    #endif
    #if NON_BLOCKING_XFER
        i2c_event_master_flag = 0;
        i2c_event_master_type = 0;
        LOG_INFO(LOG_MOD_GENERIC, "Controller: Sending data...\n");
        ret = i2c_controller_write_non_blocking(I2C_INST_M, &write_cfg);
        if (ret != I2C_OK) {
            LOG_ERROR(LOG_MOD_GENERIC, "Controller: Failed to write: %d\n", ret);
            vTaskDelete(NULL);
        }

        if (xSemaphoreTake(i2c_controller_semaphore, pdMS_TO_TICKS(SEMAPHORE_TIMEOUT)) == pdTRUE) {
            LOG_INFO(LOG_MOD_GENERIC, "Controller semaphore taken!\n");
        } else {
            LOG_INFO(LOG_MOD_GENERIC, "Controller semaphore TIMEOUT!\n");
        }
        if ((i2c_event_master_type == I2C_EVENT_WRITE_COMPLETE) ||
            (i2c_event_master_type == I2C_EVENT_STOP_DET)) {
            LOG_INFO(LOG_MOD_GENERIC, "Controller: Write completed with event: 0x%X\n",
                i2c_event_master_type);
        } else if (i2c_event_master_type == I2C_EVENT_ABORT) {
            LOG_ERROR(LOG_MOD_GENERIC, "Controller: Transaction aborted.\n");
        } else {
            LOG_INFO(LOG_MOD_GENERIC, "Controller: Write completed with event: 0x%X\n",
                i2c_event_master_type);
        }
    #elif BLOCKING_XFER
        LOG_INFO(LOG_MOD_GENERIC, "I2C controller write blocking started\n");
        ret = i2c_controller_write_blocking(I2C_INST_M, &config);
        if (ret == I2C_OK) {
          LOG_INFO(LOG_MOD_GENERIC, "Controller write success with status code:%d\n", ret);
        }
        else {
            LOG_ERROR(LOG_MOD_GENERIC, "Controller write failed with status code:%d\n", ret);
        }

    #endif
#elif TARGET_TRANSMIT
    #if I2C_SINGLE_BOARD_MODE
        if (xSemaphoreTake(target_ready_semaphore, SEMAPHORE_TIMEOUT / portTICK_PERIOD_MS) == pdTRUE) {
            LOG_INFO(LOG_MOD_GENERIC, "Semaphore successfully taken");
        } else {
            LOG_ERROR(LOG_MOD_GENERIC, "Semaphore take failed");
        }
    #endif

    i2c_event_master_flag = 0;
    i2c_event_master_type = 0;
    LOG_INFO(LOG_MOD_GENERIC,"Controller: Reading starts...\n");
    #if BLOCKING_XFER
        ret = i2c_controller_read_blocking(I2C_INST_M, &read_config);

        if (ret == I2C_OK) {
            LOG_INFO(LOG_MOD_GENERIC, "Blocking read success with status code: %d\n", ret);
            for (int i = 0; i < read_config.size; i++) {
                LOG_INFO(LOG_MOD_GENERIC, "Read byte [%d]: 0x%02X\n", i, read_config.buf[i]);
                if (read_config.buf[i] == target_tx_buf[i]) {
                    match_count++;
                } else {
                    mismatch_count++;
                }
            }
        }
        else {
            LOG_ERROR(LOG_MOD_GENERIC, "Blocking read failed with status code: %d\n", ret);
        }
    #elif NON_BLOCKING_XFER
        i2c_controller_read_non_blocking(I2C_INST_M, &read_non_block);
        if (xSemaphoreTake(i2c_controller_semaphore, pdMS_TO_TICKS(SEMAPHORE_TIMEOUT)) == pdTRUE) {
            LOG_INFO(LOG_MOD_GENERIC, "Controller semaphore taken!");
        } else {
            LOG_INFO(LOG_MOD_GENERIC, "Controller semaphore TIMEOUT!");
        }
        if (i2c_event_master_type == I2C_EVENT_ABORT) {
            LOG_ERROR(LOG_MOD_GENERIC, "Non-Blocking read failed due to NACK/invalid address\n");
        } else if (i2c_event_master_type == I2C_EVENT_READ_COMPLETE) {
            LOG_INFO(LOG_MOD_GENERIC, "Non-Blocking read success with event type: %d\n",
                i2c_event_master_type);
            for (int i = 0; i < read_non_block.size; i++) {
                LOG_INFO(LOG_MOD_GENERIC, "Read byte [%d]: 0x%02X\n", i, read_non_block.buf[i]);
                if (read_non_block.buf[i] == target_tx_buf[i]) {
                    match_count++;
                } else {
                    mismatch_count++;
                }
            }
        } else {
            LOG_INFO(LOG_MOD_GENERIC, "Non-Blocking read with event type: %d\n",
                i2c_event_master_type);
        }
    #endif
    if (mismatch_count == 0) {
            LOG_INFO(LOG_MOD_GENERIC, "All %d bytes matched!\n", match_count);
    } else {
            LOG_ERROR(LOG_MOD_GENERIC, "Match count: %d, Mismatch count: %d\n",
                match_count, mismatch_count);
    }
    match_count = 0;
    mismatch_count = 0;
#endif
    vTaskDelete(NULL);
}

/**
 * \brief       Starts the I²C Sample Application
 *
 * \details     This function initializes and launches the I²C sample application.
 *              Depending on the selected mode (single-board or double-board),
 *              it configures the I²C pins, creates the required RTOS semaphores,
 *              and starts the corresponding controller and/or target tasks.
 *
 *              In single-board mode, both controller and target tasks are launched
 *              on the same board. In double-board mode, either the controller or
 *              the target role is instantiated based on compile-time flags.
 *
 * \return      void
 */
void i2c_sample_app_task(void) {
    LOG_INFO(LOG_MOD_GENERIC, "Starting I2C sample app...");
    i2c_config_mux();
#if I2C_SINGLE_BOARD_MODE
    target_ready_semaphore   = xSemaphoreCreateBinary();
    i2c_target_semaphore     = xSemaphoreCreateBinary();
    i2c_controller_semaphore = xSemaphoreCreateBinary();

    if (target_ready_semaphore == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "Semaphore creation failed!");
    }

    LOG_INFO(LOG_MOD_GENERIC, "Target task started\n");
    xTaskCreateStatic(i2c_target_task, "I2C_Target", DEFAULT_STACK_DEPTH, NULL,
                    UC_MANAGER_TARGET_TASK_PRIORITY, xStackTarget, &xTaskBufferTarget);
    LOG_INFO(LOG_MOD_GENERIC, "Controller task started\n");
    xTaskCreateStatic(i2c_controller_task, "I2C_Controller", DEFAULT_STACK_DEPTH, NULL,
                    UC_MANAGER_CONTROLLER_TASK_PRIORITY, xStackController, &xTaskBufferController);
#elif I2C_DOUBLE_BOARD_MODE
    i2c_target_semaphore     = xSemaphoreCreateBinary();
    i2c_controller_semaphore = xSemaphoreCreateBinary();
    #if I2C_TARGET_MODE
        LOG_INFO(LOG_MOD_GENERIC, "Target task started\n");
        xTaskCreateStatic(i2c_target_task, "I2C_Target", DEFAULT_STACK_DEPTH, NULL,
                    UC_MANAGER_TARGET_TASK_PRIORITY, xStackTarget, &xTaskBufferTarget);
    #elif I2C_CONTROLLER_MODE
        LOG_INFO(LOG_MOD_GENERIC, "Controller task started\n");
        xTaskCreateStatic(i2c_controller_task, "I2C_Controller", DEFAULT_STACK_DEPTH, NULL,
                    UC_MANAGER_CONTROLLER_TASK_PRIORITY, xStackController, &xTaskBufferController);
    #endif
#endif
}
