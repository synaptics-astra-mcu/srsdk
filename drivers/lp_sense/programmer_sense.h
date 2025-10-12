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
 * @file	programmer_sense.h
 *
 * @brief	This file contains part of the the programmer sense driver
 *
 * @details
 */

#ifndef _PROGRAMMER_SENSE_H_
#define _PROGRAMMER_SENSE_H_

#ifdef __cplusplus
extern "C" {
#endif


//****************************** Include files *********************************
#include <stdint.h>
#include <stdbool.h>
#include "dev_common.h"
#include "hal_common.h"
#include "lp_sense.h"



//**************************** Macro definitions *******************************


//***************************** Type definitions *******************************
/**
 * @brief Programmer record types
 */
typedef enum programmer_record_type{
	PROGRAMMER_RECORD_END 	 			= 0,			///< Operation: The programmer asserts copy_done indication and change state to WAIT_FOR_START. Copy operation is conclud
	PROGRAMMER_RECORD_CONFIGURATION		= 1,			///< Operation: The programmer copies the LEN values Reg(0) � Reg(LEN-1) to AHB memory locations starting at address DADR
	PROGRAMMER_RECORD_NULL 	 			= 2,			///< Operation: The programmer ignores the configuration body and skips to the next record. No copy operation is done
	PROGRAMMER_RECORD_DELAY	 			= 3,			///< Operation: The programmer implements a delay of DLY_LEN LP operational clock cycles
}en_lp_sense_programmer_record_type;


/**
 * @brief Configuration Record Header
 */
typedef union programmer_record_header{
    struct config_bits {
    	uint32_t	dadr :18;	// Bits 0-17:   DADR Destination address in AHB address space
    	uint32_t	len  :10;	// Number of configurations
    	uint32_t	type :4;	// TYPE = 1 / 2 for null
    }config_header;

    struct delay_bits {
    	uint32_t	dly_len :28;	//the length of the delay in LP sense operational clock cycles.
    	uint32_t	type 	:4;		//TYPE = 3
    }delay_header;

    struct end_bits {
    	uint32_t	unused  :28;	// unused
    	uint32_t	type 	:4;		// TYPE = 0
    }end_header;

    uint32_t header_value;
} un_programmer_record_header;





//*************************** Function Declarations ****************************

/**
 * @brief	lp_sense_programmer_init
 *
 * @details Initialize programmer: read all registers values (to be copied by programmer) into programmer memory
 * 			Organize them in Configuration records and finish with END record
 *			Complete list of registers that should be restored by Programmer are in structure:
 *			st_lp_sense_programmer_record programmer_record[]
 * @param	none
 *
 * @return	none
 */
void lp_sense_programmer_init(void);

/**
 * @brief	lp_sense_programmer_SW_trigger
 *
 * @details Triggers Programmer (by SW)
 *			Write 1 to start configuration copy
 *
 * @param	none
 *
 * @return	none
 */
void lp_sense_programmer_SW_trigger(void);



 /* @brief	Get Programmer Table Size.
 *
 * @details	Return size of programmer table
 * 
 * @param	none
 *
 * @return	Programmer size in 64-bit memory entries
 *
 */
uint32_t lp_sense_programmer_size(void);


/* @brief	Set default programmer
 *
 */
void lp_sense_programmer_set_def(void);

#ifdef __cplusplus
}
#endif

#endif	//_PROGRAMMER_SENSE_H_
