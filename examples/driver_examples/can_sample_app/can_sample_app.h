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

#ifndef CAN_SAMPLE_APP_H
#define CAN_SAMPLE_APP_H

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "can.h"

/*
 * CAN TX/RX/timestamp callbacks execute in ISR context. RX frame pointers are
 * valid only during the callback. CAN FD payload lengths are limited to 0-8,
 * 12, 16, 20, 24, 32, 48, and 64 bytes.
 */

/*******************************************************************************
* Function Name: init_and_set_configuration_instance
********************************************************************************
*
* Initializes, configures, and enables the selected CAN controller instance.
*
* \param id CAN controller instance identifier.
*
* \return can_status_en Status of initialization and configuration.
*
*******************************************************************************/
can_status_en init_and_set_configuration_instance(can_instance_en id);

/*******************************************************************************
* Function Name: classic_loopback_test
********************************************************************************
*
* Executes the configured Classical CAN internal controller loopback test variant.
*
* \return can_status_en Status of the Classical CAN loopback test.
*
*******************************************************************************/
can_status_en classic_loopback_test(void);

/*******************************************************************************
* Function Name: fd_loopback_test
********************************************************************************
*
* Executes the configured CAN FD internal controller loopback test variant.
*
* \return can_status_en Status of the CAN FD loopback test.
*
*******************************************************************************/
can_status_en fd_loopback_test(void);

/*******************************************************************************
* Function Name: classic_rtr_test
********************************************************************************
*
* Executes the Classical CAN RTR internal controller loopback test for standard
* and extended frames.
*
* \return can_status_en Status of the RTR loopback test.
*
*******************************************************************************/
can_status_en classic_rtr_test(void);

/*******************************************************************************
* Function Name: scheduled_tx_loopback_test
********************************************************************************
*
* Executes the scheduled transmit loopback sample test.
*
* \return can_status_en Status of the scheduled transmit test.
*
*******************************************************************************/
can_status_en scheduled_tx_loopback_test(void);

/*******************************************************************************
* Function Name: rx_accept_all_loopback_test
********************************************************************************
*
* Executes the accept-all RX filter loopback sample test.
*
* \return can_status_en Status of the accept-all RX loopback test.
*
*******************************************************************************/
can_status_en rx_accept_all_loopback_test(void);

/*******************************************************************************
* Function Name: dual_instance_tx_rx_test
********************************************************************************
*
* Executes the external two-instance CAN transfer validation test.
*
* \return can_status_en Status of the dual-instance transfer test.
*
*******************************************************************************/
can_status_en dual_instance_tx_rx_test(void);

/*******************************************************************************
* Function Name: functional_coverage_test
********************************************************************************
*
* Executes consolidated positive CAN functional coverage including masked and
* multiple filters, runtime ISO/non-ISO FD framing validation, scheduled TX,
* high-rate TX/RX burst validation, DLC coverage, CAN FD payload/DLC matrix
* coverage, error-state validation, timestamp monotonicity, and scheduled TX
* timestamp validation.
*
* \return can_status_en Status of the functional coverage test.
*
*******************************************************************************/
can_status_en functional_coverage_test(void);

/*******************************************************************************
* Function Name: can_sample_app_task
********************************************************************************
*
* Starts the CAN sample application execution flow.
*
* \return void
*
*******************************************************************************/
void can_sample_app_task(void);

#ifdef __cplusplus
}
#endif

#endif /* CAN_SAMPLE_APP_H */
