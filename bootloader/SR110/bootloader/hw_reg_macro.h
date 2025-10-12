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
 * @file	hw_reg_macro.h
 *
 * @brief	This file contains type definitions for SR100
 *
 * @details
 */

#ifndef INC_HW_REG_MACRO_H_
#define INC_HW_REG_MACRO_H_

#ifdef __cplusplus
extern "C" {
#endif

/*----------------------------------------------------------------------------
 Includes Files
 *---------------------------------------------------------------------------*/
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/*----------------------------------------------------------------------------
 Type Definitions
 *---------------------------------------------------------------------------*/
static inline void hw_reg_write(uint32_t addr, uint32_t value)
{
	*(volatile uint32_t*)(addr) = value;
}

static inline uint32_t hw_reg_read(uint32_t addr)
{
	return *(volatile uint32_t*)(addr);
}

#define HW_REG_FIELD_CLEAR(base_addr, reg_name, field_name) 	\
{ 																\
	uint32_t temp = hw_reg_read(base_addr+reg_name##_OFFSET); 	\
	temp &= reg_name##__##field_name##_CLEAR; 					\
	hw_reg_write(base_addr+reg_name##_OFFSET, temp);			\
}

/**
 * @brief MACROS to manipulate peripheral registers
 */


/**
 * @brief	Set field value in a register
 *
 * @details read register content
 *			clear the field in register
 *			write new field content
 *
 * @param	reg_addr -			register address
 * @param	field_offset -		offset of field in the register
 * @param	field_width -		field width (Number of bits)
 * @param	value -				field's new value
 */
static inline void hw_reg_write_field(uint32_t reg_addr, int field_offset, uint32_t field_width, uint32_t value)
{
	uint32_t temp_reg;
	uint32_t field_width_mask = (1 << field_width) - 1; // mask of the requested field bits

	temp_reg = hw_reg_read(reg_addr); 					// Read register
	temp_reg &= ~(field_width_mask << field_offset); 	// Clear the field value
	temp_reg |= (value << field_offset); 				// Set the specified field value in the register
	hw_reg_write(reg_addr, temp_reg); 					// Write the updated value to the register
}


/**
 * @brief	Get field value in a register
 *
 * @details read register content
 *			clear the field in register
 *			write new field content
 *
 * @param	reg_addr -			register address
 * @param	field_offset -		offset of field in the register
 * @param	field_width -		field width (Number of bits)
 */
static inline uint32_t hw_reg_read_field(uint32_t reg_addr, int field_offset, uint32_t field_width)
{
	uint32_t temp_reg, field_width_mask;

	field_width_mask = (1 << field_width) - 1; 			// mask of the requested field bits

	temp_reg = hw_reg_read(reg_addr) >> field_offset; 	// Read register
	temp_reg &= field_width_mask; 						// extract the field

	return temp_reg;
}

/**
 * @brief update field in register
 *
 * 		  read register content
 * 		  clear the field in register
 * 		  write new field content
 *
 */
#define HW_REG_FIELD_WRITE(base_addr, reg_name, field_name, value) \
{ \
	uint32_t volatile temp = hw_reg_read(base_addr+reg_name##_OFFSET); \
	temp &= reg_name##__##field_name##_CLEAR; \
	temp |= reg_name##__##field_name##_SET(value); \
	hw_reg_write(base_addr+reg_name##_OFFSET, temp);\
}

/**
 * @brief read field in register
 *
 * 		  read register content
 * 		  mask the field
 * 		  shift to lsb
 *
 */
#define HW_REG_FIELD_READ(base_addr, reg_name, field_name)	\
	    ( ( (hw_reg_read(base_addr+reg_name##_OFFSET)) & reg_name##__##field_name##_MASK) >> reg_name##__##field_name##_POS)

/**
 * @brief	Write values to specified bits in a register
 *
 * @details read register content
 *			clear the fields in register according to bit-mask
 *			write new fields content
 *
 * @param	reg_addr -			register address
 * @param	bit_mask -			Bit-mask indicating which bits to modify
 * @param	value -				Value to write to selected bits
 */
static inline void hw_reg_write_mask(uint32_t reg_addr, uint32_t bit_mask, uint32_t value)
{
	uint32_t temp_reg;

	// Read-modify-write the values of the selected bits
    temp_reg = hw_reg_read(reg_addr);
    temp_reg &= ~bit_mask;
    temp_reg |= (value & bit_mask);

    // Write the modified value back to the register
    hw_reg_write(reg_addr, temp_reg);

}

#ifdef __cplusplus
}
#endif

#endif /* INC_HW_REG_MACRO_H_ */
