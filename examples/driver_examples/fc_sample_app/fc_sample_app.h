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

#ifndef FC_SAMPLE_APP_H
#define FC_SAMPLE_APP_H

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include "fc.h"

/*
 * FC callbacks execute in ISR context. The sample callback only records status
 * and log-count capture; all reconfiguration is performed from task context.
 * Public validation APIs declared in this header are intended for task context.
 */

/*******************************************************************************
* Function Name: fc_run_wd_interrupt_validation
********************************************************************************
*
* Runs the watchdog FC interrupt validation path.
*
* \return fc_status_en Status of the watchdog interrupt validation.
*
*******************************************************************************/
fc_status_en fc_run_wd_interrupt_validation(void);

/*******************************************************************************
* Function Name: fc_run_wd_dma_trigger_validation
********************************************************************************
*
* Runs the watchdog FC DMA-trigger validation path.
*
* \return fc_status_en Status of the watchdog DMA-trigger validation.
*
*******************************************************************************/
fc_status_en fc_run_wd_dma_trigger_validation(void);

/*******************************************************************************
* Function Name: fc_run_wd_reset_validation
********************************************************************************
*
* Runs the watchdog FC reset validation path.
*
* \return fc_status_en Status of the watchdog reset validation.
*
*******************************************************************************/
fc_status_en fc_run_wd_reset_validation(void);

/*******************************************************************************
* Function Name: fc_run_ppc_interrupt_validation
********************************************************************************
*
* Runs the PPC FC interrupt validation path.
*
* \return fc_status_en Status of the PPC interrupt validation.
*
*******************************************************************************/
fc_status_en fc_run_ppc_interrupt_validation(void);

/*******************************************************************************
* Function Name: fc_run_ppc_reset_validation
********************************************************************************
*
* Runs the PPC FC reset validation path.
*
* \return fc_status_en Status of the PPC reset validation.
*
*******************************************************************************/
fc_status_en fc_run_ppc_reset_validation(void);

/*******************************************************************************
* Function Name: fc_run_ppc_dma_trigger_validation
********************************************************************************
*
* Runs the PPC FC DMA-trigger validation path.
*
* \return fc_status_en Status of the PPC DMA-trigger validation.
*
*******************************************************************************/
fc_status_en fc_run_ppc_dma_trigger_validation(void);

/*******************************************************************************
* Function Name: fc_run_ppc_validation
********************************************************************************
*
* Runs PPC FC interrupt validation followed by DMA-trigger and reset validation.
*
* \return fc_status_en Status of the PPC validation sequence.
*
*******************************************************************************/
fc_status_en fc_run_ppc_validation(void);

/*******************************************************************************
* Function Name: fc_run_sys_exception_interrupt_validation
********************************************************************************
*
* Runs the system-fault FC interrupt validation path.
*
* \return fc_status_en Status of the system-fault interrupt validation.
*
*******************************************************************************/
fc_status_en fc_run_sys_exception_interrupt_validation(void);

/*******************************************************************************
* Function Name: fc_run_sys_exception_dma_trigger_validation
********************************************************************************
*
* Runs the system-fault FC DMA-trigger validation path.
*
* \return fc_status_en Status of the system-fault DMA-trigger validation.
*
*******************************************************************************/
fc_status_en fc_run_sys_exception_dma_trigger_validation(void);

/*******************************************************************************
* Function Name: fc_run_sys_exception_reset_validation
********************************************************************************
*
* Runs the system-fault FC reset validation path.
*
* \return fc_status_en Status of the system-fault reset validation.
*
*******************************************************************************/
fc_status_en fc_run_sys_exception_reset_validation(void);

/*******************************************************************************
* Function Name: fc_run_sys_exception_validation
********************************************************************************
*
* Runs system-fault FC interrupt validation followed by reset validation.
*
* \return fc_status_en Status of the system-fault validation sequence.
*
*******************************************************************************/
fc_status_en fc_run_sys_exception_validation(void);

/*******************************************************************************
* Function Name: fc_sample_app_main
********************************************************************************
*
* Starts the FC sample application execution flow.
*
* \param arg Unused task argument.
*
* \return void
*
*******************************************************************************/
void fc_sample_app_main(void *arg);

#ifdef __cplusplus
}
#endif

#endif /* FC_SAMPLE_APP_H */
