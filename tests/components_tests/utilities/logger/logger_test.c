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
* @file logger_test.c
*
* @brief unit test for logger
* @details test functions for the unity test to logger module
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mailbox.h"
#include "uart.h"
#include "clk.h"
#include "logger_test.h"
#include "logger.h"

#define LOGGER_DEFAULT_BUFFER_SIZE 				1024
#define TEST_INTERFACE							LOGGER_IF_CONSOLE_TEST

static char read[LOGGER_MAX_MSG_SIZE];
static char msg_buffer[LOGGER_MAX_MSG_SIZE + 200];
extern char *logger_test_buffer;

/************************************************************************/

/**
 * @fn logger_test_set_buffer_pointer()
 * @brief set the buffer pointer in logger.c to point to valid buffer
 */
int logger_test_set_buffer_pointer()
{
    logger_test_buffer = msg_buffer;
    return LOGGER_TEST_RC_OK;
}

/**
 * @fn int logger_test_init()
 * @brief test positive return from logger_init
 */
int logger_test_init()
{
    uint32_t rc;

    rc = logger_init(TEST_INTERFACE, LOGGER_DEFAULT_BUFFER_SIZE, LOGGER_ENABLE_ALL_MODULES, LOG_LVL_DEBUG, LOGGER_MODE_ASCII);
    logger_release();
    return rc;
}

/**
 * @fn int logger_test_neg_init()
 * @brief test wrong parameters insert to init function
 * 		  compiled level must not include verbos in oder to fail
 */
int logger_test_neg_init()
{
    uint32_t rc = LOGGER_TEST_RC_OK;
    int test_mode = 0;

    rc = logger_init(LOGGER_IF_LAST, LOGGER_DEFAULT_BUFFER_SIZE, LOGGER_ENABLE_ALL_MODULES, LOG_LVL_DEBUG, test_mode);		// fail wrong param - interface
    if (rc == LOGGER_TEST_RC_OK)
        return LOGGER_TEST_RC_FAIL;

    rc = logger_init(TEST_INTERFACE, LOGGER_DEFAULT_BUFFER_SIZE, LOGGER_ENABLE_ALL_MODULES, LOG_LVL_VERBOS, test_mode);		// fail wrong param - compiled level
    if (rc == LOGGER_TEST_RC_OK)
        return LOGGER_TEST_RC_FAIL;
    return rc;
}

/**
 * @fn int logger_test_log_release()
 * @brief check that logger values are 0 after logger_release() call
 */
int logger_test_log_release()
{
    uint32_t rc = LOGGER_TEST_RC_OK;
    uint32_t *module_list;
    logger_init(TEST_INTERFACE, LOGGER_DEFAULT_BUFFER_SIZE, LOGGER_ENABLE_ALL_MODULES, LOG_LVL_DEBUG, LOGGER_MODE_ASCII);
    logger_release();

    module_list = logger_get_modules_list();
    if ((logger_get_level() != 0) || ((module_list[0] != 0) && (module_list[1] != 0)))
        rc = LOGGER_TEST_RC_FAIL;
    return rc;
}

/**
 * @fn int logger_test_set_get_modules()
 * @brief sets the clear specific module - verify with logger_get_modules_list output
 */
int logger_test_set_get_modules()
{
    uint32_t rc = LOGGER_TEST_RC_OK;
    uint32_t *module_list;

    logger_init(TEST_INTERFACE, LOGGER_DEFAULT_BUFFER_SIZE, LOGGER_DISABLE_ALL_MODULES, LOG_LVL_DEBUG, 1);

    rc = logger_en_module(LOGGER_MODULE_SET, LOG_MOD_GENERIC);							// turn the generic module print on (first bit)
    module_list = logger_get_modules_list();
    if ((rc != LOGGER_TEST_RC_OK) || (module_list[0] != (1 << LOG_MOD_GENERIC)))
    {
        logger_release();
        return LOGGER_TEST_RC_FAIL;
    }
    logger_release();
    logger_init(TEST_INTERFACE, LOGGER_DEFAULT_BUFFER_SIZE, LOGGER_ENABLE_ALL_MODULES, LOG_LVL_DEBUG, 1);
    rc = logger_en_module(LOGGER_MODULE_CLEAR, LOG_MOD_UART);							// clear the UART module bit
    module_list = logger_get_modules_list();

    if ((rc != LOGGER_TEST_RC_OK) || (module_list[0] != ~(0x1 << LOG_MOD_UART)))
    {
        logger_release();
        return LOGGER_TEST_RC_FAIL;
    }
    logger_release();
    return rc;
}

/**
 * @fn int logger_test_neg_set_levels()
 * @brief sets level that not compiled
 */
int logger_test_neg_set_levels()
{
    uint32_t rc = LOGGER_TEST_RC_FAIL;
    int test_level = CONFIG_LOG_LVL_LOWEST_AVAILABLE + 1;

    logger_init(TEST_INTERFACE, LOGGER_DEFAULT_BUFFER_SIZE, LOGGER_ENABLE_ALL_MODULES, LOG_LVL_ERROR, 1);
    if (logger_set_level(test_level) == 0)
            rc = LOGGER_TEST_RC_OK;
    logger_release();
    return rc;
}

/**
 * @fn int logger_test_set_get_levels()
 * @brief sets different levels - verify with logger_get_level()
 */
int logger_test_set_get_levels()
{
    uint32_t rc = LOGGER_TEST_RC_OK;

    logger_init(TEST_INTERFACE, LOGGER_DEFAULT_BUFFER_SIZE, LOGGER_ENABLE_ALL_MODULES, LOG_LVL_DEBUG, 1);

    if (logger_get_level() != LOG_LVL_DEBUG)
    {
        logger_release();
        return LOGGER_TEST_RC_FAIL;
    }
    if (logger_set_level(CONFIG_LOG_LVL_LOWEST_AVAILABLE + 1) == LOGGER_RC_OK)
    {
        logger_release();
        return LOGGER_TEST_RC_FAIL;
    }
    if (logger_set_level(LOG_LVL_INFO) != LOGGER_RC_OK)
    {
        logger_release();
        return LOGGER_TEST_RC_FAIL;
    }
    if (logger_get_level() != LOG_LVL_INFO)
    {
        logger_release();
        return LOGGER_TEST_RC_FAIL;
    }
    logger_release();
    return rc;

}

/**
 * @fn int logger_test_all_levels_print()
 * @brief prints all levels of logger - verify correct strings with mailbox les msg value in logger_test_buffer
 */
int logger_test_all_levels_print()
{
    uint32_t rc = LOGGER_TEST_RC_OK;
    logger_init(TEST_INTERFACE,LOGGER_DEFAULT_BUFFER_SIZE, LOGGER_ENABLE_ALL_MODULES, CONFIG_LOG_LVL_LOWEST_AVAILABLE, 1);
#if CONFIG_SR110_CM55
    char s0[] = "****************\n0000000000:[0][ERR][LOGR]:0\n****************\n";
    char s1[] = "0000000000:[0][WRN][LOGR]:1111\n";
    char s2[] = "0000000000:[0][INF][LOGR]:2222\n";
    char s3[] = "0000000000:[0][DBG][LOGR]:3333\n";
    char s4[] = "0000000000:[0][VER][LOGR]:4444\n";
#elif CONFIG_SR110_CM4
    char s0[] = "****************\n0000000000:[1][ERR][LOGR]:0\n****************\n";
    char s1[] = "0000000000:[1][WRN][LOGR]:1111\n";
    char s2[] = "0000000000:[1][INF][LOGR]:2222\n";
    char s3[] = "0000000000:[1][DBG][LOGR]:3333\n";
    char s4[] = "0000000000:[1][VER][LOGR]:4444\n";
#endif

    LOG_ERROR(LOG_MOD_LOGGER, "%d\n", 0);
    if (strcmp(&logger_test_buffer[LOGGER_HEADER_TIMESTAMP_SIZE+sizeof(LOGGER_ERROR_INDICATION)], &s0[LOGGER_HEADER_TIMESTAMP_SIZE+sizeof(LOGGER_ERROR_INDICATION)]) != 0)
    {
        rc = LOGGER_TEST_RC_FAIL;
        return rc;
    }

    LOG_WARNING(LOG_MOD_LOGGER, "%d\n", 1111);
    if (strcmp(&logger_test_buffer[LOGGER_HEADER_TIMESTAMP_SIZE], &s1[LOGGER_HEADER_TIMESTAMP_SIZE]) != 0)
    {
        rc = LOGGER_TEST_RC_FAIL;
        return rc;
    }

    LOG_INFO(LOG_MOD_LOGGER, "%d\n", 2222);
    if (strcmp(&logger_test_buffer[LOGGER_HEADER_TIMESTAMP_SIZE], &s2[LOGGER_HEADER_TIMESTAMP_SIZE]) != 0)
    {
        rc = LOGGER_TEST_RC_FAIL;
        return rc;
    }

    LOG_DEBUG(LOG_MOD_LOGGER, "%d\n", 3333);
    if (strcmp(&logger_test_buffer[LOGGER_HEADER_TIMESTAMP_SIZE], &s3[LOGGER_HEADER_TIMESTAMP_SIZE]) != 0)
    {
        rc = LOGGER_TEST_RC_FAIL;
        return rc;
    }

    LOG_VERBOS(LOG_MOD_LOGGER, "%d\n", 4444);
    if (strcmp(&logger_test_buffer[LOGGER_HEADER_TIMESTAMP_SIZE], &s4[LOGGER_HEADER_TIMESTAMP_SIZE]) != 0)
    {
        rc = LOGGER_TEST_RC_FAIL;
        return rc;
    }
    return rc;

}

/**
 * @fn int logger_test_new_line()
 * @brief test the '\n' indicator
 */
int logger_test_new_line()
{
    uint32_t rc = LOGGER_TEST_RC_OK;
#if CONFIG_SR110_CM55
    char s1[] = "0000000000:[0][INF][LOGR]:test 1\n";
    char s2[] = "0000000000:[0][INF][LOGR]:test 2\n";
#elif CONFIG_SR110_CM4
    char s1[] = "0000000000:[1][INF][LOGR]:test 1\n";
    char s2[] = "0000000000:[1][INF][LOGR]:test 2\n";
#endif

    logger_init(TEST_INTERFACE, LOGGER_DEFAULT_BUFFER_SIZE, LOGGER_ENABLE_ALL_MODULES, CONFIG_LOG_LVL_LOWEST_AVAILABLE, LOGGER_DEFAULT_MODE);
// regular message test
    LOG_INFO(LOG_MOD_LOGGER,"test %d\n", 1);
    if (strcmp(&logger_test_buffer[LOGGER_HEADER_TIMESTAMP_SIZE], &s1[LOGGER_HEADER_TIMESTAMP_SIZE]) != 0)
    {
        rc = LOGGER_TEST_RC_FAIL;
        return rc;
    }
// connect 2 logger_test_buffer buffers in order to test that second message is correct (without header)
    LOG_INFO(LOG_MOD_LOGGER,"te");
    strcpy(read, logger_test_buffer);
    LOG_INFO(LOG_MOD_LOGGER,"st %d\n", 2);
    strcpy(read + strlen(read), logger_test_buffer);
    if (strcmp(&read[LOGGER_HEADER_TIMESTAMP_SIZE], &s2[LOGGER_HEADER_TIMESTAMP_SIZE]) != 0)
    {
        rc = LOGGER_TEST_RC_FAIL;
        return rc;
    }

    logger_release();
    return rc;
}

/**
 * @fn int logger_test_modules_filtering()
 * @brief printing message from module - turning module off - printing error - turning module on - printing from module.
 * 		  verify that error message did not end up in mailbox
 */
int logger_test_modules_filtering()
{
    uint32_t rc = LOGGER_TEST_RC_OK;
#if CONFIG_SR110_CM55
    char s1[] = "0000000000:[0][WRN][LOGR]:1st print from logger\n";
    char s2[] = "0000000000:[0][WRN][LOGR]:2nd print from logger\n";
    char s_err[] = "****************\n0000000000:[0][ERR][LOGR]THIS SHOULD NOT BE PRINTED - module filtering\n****************\n";
#elif CONFIG_SR110_CM4
    char s1[] = "0000000000:[1][WRN][LOGR]:1st print from logger\n";
    char s2[] = "0000000000:[1][WRN][LOGR]:2nd print from logger\n";
    char s_err[] = "****************\n0000000000:[1][ERR][LOGR]THIS SHOULD NOT BE PRINTED - module filtering\n****************\n";
#endif

    logger_init(TEST_INTERFACE, LOGGER_DEFAULT_BUFFER_SIZE, LOGGER_ENABLE_ALL_MODULES, CONFIG_LOG_LVL_LOWEST_AVAILABLE, LOGGER_DEFAULT_MODE);

    LOG_WARNING(LOG_MOD_LOGGER,"1st print from logger\n");
    if (strcmp(&logger_test_buffer[LOGGER_HEADER_TIMESTAMP_SIZE], &s1[LOGGER_HEADER_TIMESTAMP_SIZE]) != 0)
    {
        rc = LOGGER_TEST_RC_FAIL;
        return rc;
    }

    logger_en_module(LOGGER_MODULE_CLEAR, LOG_MOD_LOGGER);
    LOG_ERROR(LOG_MOD_LOGGER,"THIS SHOULD NOT BE PRINTED - module filtering\n");
    if (strcmp(&logger_test_buffer[LOGGER_HEADER_TIMESTAMP_SIZE], &s_err[LOGGER_HEADER_TIMESTAMP_SIZE]) == 0)
    {
        rc = LOGGER_TEST_RC_FAIL;
        return rc;
    }

    logger_en_module(LOGGER_MODULE_SET, LOG_MOD_LOGGER);
    LOG_WARNING(LOG_MOD_LOGGER,"2nd print from logger\n");
    if (strcmp(&logger_test_buffer[LOGGER_HEADER_TIMESTAMP_SIZE], &s2[LOGGER_HEADER_TIMESTAMP_SIZE]) != 0)
    {
        rc = LOGGER_TEST_RC_FAIL;
        return rc;
    }

    logger_release();
    return rc;
}

/**
 * @fn int logger_test_level_filtering()
 * @brief printing from debug level - turning the logger off (level = NONE) - printing error message - turning logger on verbose mode - printing from verbos mode
 * 		  verify that error message did not end up in mailbox module
 */
int logger_test_level_filtering()
{
    uint32_t rc = LOGGER_TEST_RC_OK;
#if CONFIG_SR110_CM55
    char s1[] = "0000000000:[0][DBG][LOGR]:1st print - debug level\n";
    char s2[] = "0000000000:[0][VER][LOGR]:2nd print - verbos level\n";
    char s_err[] = "****************\n0000000000:[0][ERR][LOGR]THIS SHOULD NOT BE PRINTED - level filtering\n****************\n";
#elif CONFIG_SR110_CM4
    char s1[] = "0000000000:[1][DBG][LOGR]:1st print - debug level\n";
    char s2[] = "0000000000:[1][VER][LOGR]:2nd print - verbos level\n";
    char s_err[] = "****************\n0000000000:[1][ERR][LOGR]THIS SHOULD NOT BE PRINTED - level filtering\n****************\n";
#endif

    logger_init(TEST_INTERFACE, LOGGER_DEFAULT_BUFFER_SIZE, LOGGER_ENABLE_ALL_MODULES, CONFIG_LOG_LVL_LOWEST_AVAILABLE, LOGGER_DEFAULT_MODE);

    LOG_DEBUG(LOG_MOD_LOGGER, "1st print - debug level\n");
    if (strcmp(&logger_test_buffer[LOGGER_HEADER_TIMESTAMP_SIZE], &s1[LOGGER_HEADER_TIMESTAMP_SIZE]) != 0){
        rc = LOGGER_TEST_RC_FAIL;
        return rc;
    }

    logger_set_level(LOG_LVL_NONE);
    LOG_ERROR(LOG_MOD_LOGGER,"THIS SHOULD NOT BE PRINTED - level filtering\n");
    if (strcmp(&logger_test_buffer[LOGGER_HEADER_TIMESTAMP_SIZE], &s_err[LOGGER_HEADER_TIMESTAMP_SIZE]) == 0){
        rc = LOGGER_TEST_RC_FAIL;
        return rc;
    }

    logger_set_level(LOG_LVL_VERBOS);
    LOG_VERBOS(LOG_MOD_LOGGER, "2nd print - verbos level\n");
    if (strcmp(&logger_test_buffer[LOGGER_HEADER_TIMESTAMP_SIZE], &s2[LOGGER_HEADER_TIMESTAMP_SIZE]) != 0){
        rc = LOGGER_TEST_RC_FAIL;
        return rc;
    }

    logger_release();
    return rc;
}
/**
 * @fn int logger_test_max_prints()
 * @brief prints amount of logs that require mailbox buffer wrap around
 * 		  to verify that logger_mb work properly.
 * 		  fail in the test might result in hardfault !!! finishing the for loop is indication for test pass
 */

int logger_test_max_prints()
{
    char s1[] = "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA";

    logger_init(TEST_INTERFACE, LOGGER_DEFAULT_BUFFER_SIZE, LOGGER_ENABLE_ALL_MODULES, LOG_LVL_DEBUG, LOGGER_MODE_ASCII);

    for (int i = 0; i < (LOGGER_BUFFER_DEFAULT_SIZE / 100) + 5 ; i++)
        LOG_INFO(LOG_MOD_LOGGER, "%s\n",s1);
    logger_release();
    return LOGGER_TEST_RC_OK;
}


/**
 * @fn int logger_test_huge_msg()
 * @brief try to print message in size larger then LOGGER_MAX_MSG_SIZE
 * 		  expect warning message print and actual message only in size of LOGGER_MAX_MSG_SIZE

 */
static char test_msg[LOGGER_ACTUAL_MAX_MESSAGE_SIZE + 10];
static char expected[LOGGER_ACTUAL_MAX_MESSAGE_SIZE];

int logger_test_huge_msg()
{
    uint32_t rc = LOGGER_TEST_RC_OK;
#if 1
    char s1[] = "0000000000:[0][INF][LOGR]:";
#elif SR100_CORE == SR100_CORE_CM4_FP
    char s1[] = "0000000000:[1][INF][LOGR]:";
#endif

    memcpy(expected,s1, strlen(s1));
    memset(&expected[LOGGER_MSG_HEADER_SIZE], 'A', LOGGER_MAX_MSG_SIZE);
    strcpy(&expected[LOGGER_MAX_MSG_SIZE + LOGGER_MSG_HEADER_SIZE - 3 ] , "\n");

    logger_init(TEST_INTERFACE, LOGGER_DEFAULT_BUFFER_SIZE, LOGGER_ENABLE_ALL_MODULES, LOG_LVL_DEBUG, LOGGER_MODE_ASCII);
    memset(test_msg, 'A', LOGGER_MAX_MSG_SIZE + 10);
    LOG_INFO(LOG_MOD_LOGGER,"%s\n", test_msg);
    if (strcmp(&logger_test_buffer[LOGGER_HEADER_TIMESTAMP_SIZE], &expected[LOGGER_HEADER_TIMESTAMP_SIZE]) != 0)
        rc = LOGGER_TEST_RC_FAIL;
    logger_release();
    return rc;
}

/**
 * @fn int 	logger_test_uart()
 * @brief 	Test UART 1 as logger interface
 */
int logger_test_uart()
{
    uint32_t rc = LOGGER_TEST_RC_OK;
#if 0
#if 1
    char expected[] = "0000000000:[0][INFO][LOGR]:UART TEST\n";
#elif SR100_CORE == SR100_CORE_CM4_FP
    char expected[] = "0000000000:[1][INFO][LOGR]:UART TEST\n";
#endif

    char recive[40];
    FILE *p_tx_file;

#if CONFIG_MODULE_UART_1_ENABLED
    if (reg_emul_init() != REGISTER_SIMULATOR_RC_OK)
    {
        reg_emul_close();
        return LOGGER_TEST_RC_FAIL;
    }

    logger_init(LOGGER_IF_UART_1, LOGGER_DEFAULT_BUFFER_SIZE, LOGGER_ENABLE_ALL_MODULES, LOG_LVL_VERBOS, LOGGER_MODE_ASCII);
    LOG_INFO(LOG_MOD_LOGGER,"UART TEST\n");

    if (reg_emul_close() != REGISTER_SIMULATOR_RC_OK)
            return LOGGER_TEST_RC_FAIL;

    p_tx_file = fopen("c:\\temp\\uart_1_tx_output.bin", "rb");
    fread(recive, sizeof(uint8_t), sizeof(recive), p_tx_file);
    fclose(p_tx_file);

    if (strcmp(&recive[LOGGER_HEADER_TIMESTAMP_SIZE], &expected[LOGGER_HEADER_TIMESTAMP_SIZE]) == 0){
        rc = LOGGER_TEST_RC_FAIL;
        return rc;
    }
#endif
#endif
    return rc;
}
