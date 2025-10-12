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
 * @file	lp_sense_test.h
 *
 * @brief	This file contains exported definitions and function declarations
 * 		 	of the lp sense driver test
 *
 * @details
 *
 */

#ifndef _LP_SENSE_TEST_H_
#define _LP_SENSE_TEST_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************

#include "sense_data_flow.h"
#include "imgl_src_config.h"

//**************************** Macro definitions *******************************

enum lp_sense_test_rc
{
    LP_SENSE_TEST_RC_OK = 0,
    LP_SENSE_TEST_RC_FAIL = 1
};


//***************************** Type definitions *******************************


//*************************** Variable declarations ****************************


//*************************** Function declarations ****************************



/**
 * @brief	CSI RX to LP Sense memory test
 *
 * @details	CSI HOST RX to LP Sense memory
 * 			Initialize with Zero FMIN and DMA Destination buffer
 *
 * @return	LP_SENSE_TEST_RC_OK/FAIL
 */
uint32_t 	lp_sense_test_hostrx_to_sense_df(bool is_dma, mipi_proc_sense_config_t *p_src_config, uint8_t sensor);

/**
 * @brief	IIF Parallel to LP Sense memory test
 *
 * @details	IIF Parallel to LP Sense memory
 *
 * 			FMIN - Uses RAW here, only 1 buffer
 * 			Initialize with Zero FMIN and DMA Destination buffer
 * 			Using k251_parallel_sensor_e sensor
 *
 * @return	LP_SENSE_TEST_RC_OK/FAIL
 */
uint32_t 	lp_sense_test_iif_parallel_to_sense_df(bool is_dma, mipi_proc_sense_config_t *p_src_config, uint8_t sensor);

/**
 * @brief	IIF Parallel -> WB -> Demosaic -> RGB2YUV -> LP Sense memory test
 *
 * @details	IIF Parallel to RGB2YUV
 *
 * 			FMIN - Uses RAW here, only 1 buffer
 * 			Initialize with Zero FMIN and DMA Destination buffer
 * 			Using k251_parallel_sensor_e sensor
 *
 * @return	LP_SENSE_TEST_RC_OK/FAIL
 */
uint32_t 	lp_sense_test_iif_parallel_to_sense_wb_rgb2yuv_df(bool is_dma, mipi_proc_sense_config_t *p_src_config, uint8_t sensor);

/**
 * @brief	CSI RX to LP Sense memory +CDM test
 *
 * @details	CSI HOST RX to LP Sense memory
 * 			Initialize with Zero FMIN and DMA Destination buffer
 *
 * @return	LP_SENSE_TEST_RC_OK/FAIL
 */
uint32_t 	lp_sense_test_hostrx_to_sense_cdm_df(bool is_dma, mipi_proc_sense_config_t *p_src_config, uint8_t sensor);


/**
 * @brief	CSI RX to LP Sense memory
 *
 * @details	CSI HOST RX to LP Sense memory
 * 			Raw frame from 2x2 to FMIN0
 *			Demosaic output (r-g-b) to FMIN1
 * @return	LP_SENSE_TEST_RC_OK/FAIL
 */
uint32_t lp_sense_test_hostrx_to_sense_G3_df(bool is_dma, mipi_proc_sense_config_t *p_src_config, uint8_t sensor);

/**
 * @brief	Image PROC to LP Sense memory test
 *
 * @details	Image proc to FMIN1
 * 			Initialize with Zero FMIN and DMA Destination buffer
 *
 * @return	LP_SENSE_TEST_RC_OK/FAIL
 */
uint32_t 	lp_sense_test_imgaproc_sense_df(bool is_dma, mipi_proc_sense_config_t *p_src_config);


/**
 * @brief	Run LP Sense LOOP Data flow
 *
 * @return	LP_SENSE_TEST_RC_OK/LP_SENSE_TEST_RC_FAIL status
 */
uint32_t	lp_sense_test_loop_df(bool is_dma);

/**
 * @brief	CSI RX to LP Sense Statistics test
 *
 * @details	CSI HOST RX to LP Sense memory
 *
  * @return	LP_SENSE_TEST_RC_OK/FAIL
 */
uint32_t 	lp_sense_test_hostrx_to_sense_statistics_df(mipi_proc_sense_config_t *p_src_config, uint8_t sensor);

/**
 * @brief	LP SEnse Stop data flow and UN  Init LP Sense
 *
 * @return	LP_SENSE_TEST_RC_OK/LP_SENSE_TEST_RC_FAIL status
 */
uint32_t lp_sense_test_df_close(void);

/**
 * @brief	helper to get status indication received from
 * 			LPS and DMA callbacks
 */
void lp_sense_test_get_cb_status(uint32_t *lps_status, uint32_t *dma_status, uint32_t *fvf_status1);

/**
 * @brief	Clear recent status indications
 */
void		lp_sense_test_clr_cb_status(void);

/**
 * @brief	Verify programmer initialize correct according to
 * 			entries written to memory
 */
uint32_t 	lp_sense_test_programmer_df(void);


/**
 * @brief	helper function
 */
void		lp_sense_test_loop_df_print_out(int width, int height);

/**
 * @brief	compare dma and out loop
 */
int32_t 	lp_sense_test_loop_df_compare_out(void);

uint32_t lp_sense_test_start_sensor(uint8_t sensor);

/**
 * @brief	validate programmer memory boundary
 */
uint32_t lp_sense_test_prog_mem_test(uint32_t offset, uint32_t size);

/**
 * @brief	validate cdm memory boundary
 */
uint32_t lp_sense_test_cdm_mem_test(uint32_t offset, uint32_t size);

/**
 * @brief	validate programmer and cdm memory boundary
 */
uint32_t lp_sense_test_prog_cdm_mem_test(uint32_t offset, uint32_t size);


#ifdef __cplusplus
}
#endif

#endif	// _LP_SENSE_TEST_H_
