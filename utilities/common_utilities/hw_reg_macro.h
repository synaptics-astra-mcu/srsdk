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
 * @brief	This file contains macros to access and manipulate peripheral registers
 *
 * @details
 */

#ifndef _HW_REG_MACRO_H_
#define _HW_REG_MACRO_H_

#include <stdint.h>

#define HW_CONCAT2(x, y)						x ## y
#define HW_CONCAT__2(x, y)						x ## __ ## y
#define HW_CONCAT(x, y)							HW_CONCAT2(x, y)

/**
 * \brief   Macros to read and write registers to memory
 */

/* Register read macro */
#define HW_REG_READ(addr) (*(volatile uint32_t *)(addr))

/* Register write macro */
#define HW_REG_WRITE(addr, value) (*(volatile uint32_t *)(addr) = (value))

/* Macro to set a specific field in a register */
#define REG_SET_FIELD(addr, offset, width, value) ({ \
    uint32_t _reg = HW_REG_READ(addr);               \
    uint32_t _mask = ((1U << (width)) - 1U) << (offset); \
    _reg = (_reg & ~_mask) | ((value << (offset)) & _mask); \
    HW_REG_WRITE(addr, _reg);                        \
})

/* Macro to get a specific bitfield from a register */
#define REG_GET_FIELD(addr, offset, width) ({              \
    uint32_t _reg = HW_REG_READ(addr);                     \
    uint32_t _mask = (1U << (width)) - 1U;                 \
    (_reg >> (offset)) & _mask;                            \
})
/**
 * @brief	Functions to read and write registers to memory
 */

static inline void hw_reg_write(uint32_t addr, uint32_t value)
{
#ifdef LOG_REGISTER_WRITE_ACCESS 
#endif 
	*(volatile uint32_t*)(addr) = value;
}

static inline uint32_t hw_reg_read(uint32_t addr)
{
#ifdef LOG_REGISTER_READ_ACCESS 
#endif 
	return *(volatile uint32_t*)(addr);
}



/**
 * @brief MACROS to manipulate peripheral registers
 */

/**
 * @brief	update field in register
 * @details	read register content
 *			clear the field in register
 *			write new field content
 */
#define HW_REG_FIELD_WRITE(base_addr, reg_name, field_name, value)		\
{																		\
	uint32_t temp;														\
																		\
	temp = hw_reg_read(base_addr + HW_CONCAT(reg_name, _OFFSET));		\
	temp &= HW_CONCAT(HW_CONCAT__2(reg_name, field_name), _CLEAR);		\
	temp |= HW_CONCAT(HW_CONCAT__2(reg_name, field_name), _SET(value));	\
	hw_reg_write(base_addr + HW_CONCAT(reg_name, _OFFSET), temp);		\
}

/**
 * @brief	read field in register
 * @details	read register content
 *			mask the field
 *			shift to lsb
 */
#define HW_REG_FIELD_READ(base_addr, reg_name, field_name)				\
	(((hw_reg_read(base_addr + HW_CONCAT(reg_name, _OFFSET))) & 		\
	   HW_CONCAT(HW_CONCAT__2(reg_name, field_name), _MASK)) >> 		\
	 HW_CONCAT(HW_CONCAT__2(reg_name, field_name), _POS))


/**
 * @brief	clear field in register
 * @details	read register content
 *			clear the field in register (field=0)
 *			write new register content
 */
#define HW_REG_FIELD_CLEAR(base_addr, reg_name, field_name) 			\
{ 																		\
	uint32_t temp;														\
																		\
	temp = hw_reg_read(base_addr + HW_CONCAT(reg_name, _OFFSET));		\
	temp &= HW_CONCAT(HW_CONCAT__2(reg_name, field_name), _CLEAR);		\
	hw_reg_write(base_addr + HW_CONCAT(reg_name, _OFFSET), temp);		\
}

/* Register write field macro */
#define SET_REG_FIELD(reg, pos, width, value) \
    do { \
        (reg) &= ~(((1U << (width)) - 1) << (pos)); /* Clear field */ \
        (reg) |= (((value) & ((1U << (width)) - 1)) << (pos)); /* Set new value */ \
    } while (0)

/* Register read field macro */
#define GET_REG_FIELD(reg, pos, width) \
    (((reg) >> (pos)) & ((1U << (width)) - 1))

#define I2C_GET_FIELD(val, reg, field) \
    (((val) & I2C_##reg##__##field##_MASK) >> I2C_##reg##__##field##_POS)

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
 * @brief    Set field value in a register
 *
 * @details  read register content
 *           clear the field in register
 *           write new field content
 *
 * @param    reg_addr -            register address
 * @param    field_offset -        offset of field in the register
 * @param    value -               field new value
 * @param    field_width_mask -    mask of field width positioned at offset 0
 */
static inline void hw_reg_write_field_mask(uint32_t reg_addr, int field_offset, uint32_t value, uint32_t field_width_mask)
{
    uint32_t temp_reg;

    temp_reg = hw_reg_read(reg_addr);                         // Read register
    temp_reg &= ~(field_width_mask << field_offset);         // Clear the field value
    temp_reg |= (value << field_offset);                     // Set the specified field value in the register
    hw_reg_write(reg_addr, temp_reg);                         // Write the updated value to the register
}

/**
 * @brief    Get field value in a register
 *
 * @details  read register content
 *           clear the field in register
 *           write new field content
 *
 * @param    reg_addr -            register address
 * @param    field_offset -        offset of field in the register
 * @param    field_width_mask -    mask of field width positioned at offset 0
 */
static inline uint32_t hw_reg_read_field_mask(uint32_t reg_addr, int field_offset, uint32_t field_width_mask)
{
    uint32_t temp_reg;

    temp_reg = hw_reg_read(reg_addr) >> field_offset;         // Read register
    temp_reg &= field_width_mask;                             // extract the field
    return temp_reg;
}


/**
 * @brief	Write values to specified bits in a register
 *
 * @details read register content
 *			clear the fields in register according to bit-mask
 *			write new fields content
 *
 * @param	reg_addr -			register address
 * @param	bit_mask -			bit-mask indicating which bits to modify
 * @param	value -				value to write to selected bits, located in the field position in the register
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


#define _VAL2FLD(field, value)    (((uint32_t)(value) << field ## _Pos) & field ## _Msk)

#define _FLD2VAL(field, value)    (((uint32_t)(value) & field ## _Msk) >> field ## _Pos)
/*******************************************************************************
 * Macro Name: _CLR_SET_FLD32U
 ***************************************************************************//**
 *
 *  The macro for setting a register with a name field and value for providing
 *  get-clear-modify-write operations.
 *  Returns a resulting value to be assigned to the register.
 *
 ******************************************************************************/
#define _CLR_SET_FLD32U(reg, field, value) \
    (((reg) & ((uint32_t)(~(field ## _Msk)))) | (_VAL2FLD(field, value)))


/*******************************************************************************
 * Macro Name: _CLR_SET_FLD16U
 ***************************************************************************//**
 *
 *  The macro for setting a 16-bit register with a name field and value for providing
 *  get-clear-modify-write operations.
 *  Returns a resulting value to be assigned to the 16-bit register.
 *
 ******************************************************************************/
#define _CLR_SET_FLD16U(reg, field, value) \
    ((uint16_t)(((reg) & ((uint16_t)(~(field ## _Msk)))) | ((uint16_t)_VAL2FLD(field, value))))


/*******************************************************************************
 * Macro Name: _CLR_SET_FLD8U
 ***************************************************************************//**
 *
 *  The macro for setting a 8-bit register with a name field and value for providing
 *  get-clear-modify-write operations.
 *  Returns a resulting value to be assigned to the 8-bit register.
 *
 ******************************************************************************/
#define _CLR_SET_FLD8U(reg, field, value) \
    ((uint8_t)(((reg) & ((uint8_t)(~(field ## _Msk)))) | ((uint8_t)_VAL2FLD(field, value))))


/*******************************************************************************
 * Macro Name: _BOOL2FLD
 ***************************************************************************//**
 *
 *  Returns a field mask if the value is not false.
 *  Returns 0, if the value is false.
 *
 ******************************************************************************/
#define _BOOL2FLD(field, value) (((value) != false) ? (field ## _Msk) : 0UL)


/*******************************************************************************
 * Macro Name: _FLD2BOOL
 ***************************************************************************//**
 *
 *  Returns true, if the value includes the field mask.
 *  Returns false, if the value doesn't include the field mask.
 *
 ******************************************************************************/
#define _FLD2BOOL(field, value) (((value) & (field ## _Msk)) != 0UL)

#endif // _HW_REG_MACRO_H_
