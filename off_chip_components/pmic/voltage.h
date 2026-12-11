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

#ifndef __VOLTAGE__
#define __VOLTAGE__

#include "list_.h"
#include <stddef.h>
#include "syna_device.h"
#include "clk.h"
/****************************************************************************
macro define
****************************************************************************/
enum {
    TUNE_VOLTAGE_DIRECT = 0,
    TUNE_VOLTAGE_STEP = 1,
};

enum {
    MILLI_VOLTS = 0,
    MICRO_VOLTS = 1,
};

typedef struct{
    unsigned int i_bulk;
    unsigned int min_uv;
    unsigned int max_uv;
    unsigned int step_uv;
    unsigned int cfg;
} bulk_info_t;

#define DUMMY_DATA   (0xdeadbeef)
#define DUMMY_BULK {DUMMY_DATA, 0, 0, 0, 0,}

typedef struct {
    unsigned int type;
    union {
        struct {
            unsigned int bus;
            unsigned int addr;
        } i2c;
    }u;
} hw_info_t;

typedef struct pmic_ops{
    int (*init)(hw_info_t *p_hw);
    int (*get_vol)(hw_info_t *p_hw, bulk_info_t *bulk, unsigned int *p_voltage);
    int (*set_vol)(hw_info_t *p_hw, bulk_info_t *bulk, unsigned int voltage, unsigned int direct);
    int (*pause_pwm_output)(hw_info_t *p_hw, unsigned int is_pause);
    int (*reg_on)(hw_info_t *p_hw, bulk_info_t *bulk, bool on);
}pmic_ops_t;

typedef struct {
    const char * name;
    pmic_ops_t *p_ops;
    bulk_info_t *p_bulk;
} pmic_t;
/****************************************************************************
data structure
****************************************************************************/
typedef struct {
    char domain[30];
    unsigned int cur_voltage;
    struct list_head_st list;
    hw_info_t hw;
    const char * pmic_name;
    pmic_ops_t * p_ops;
    bulk_info_t * p_bulk;
}voltage_t;

typedef struct
{
    int vcore_or_vcpu_id;  //0 for vcore, 1 for vcpu
    int pwm_ch;      //pwm channel #
    int pin_domain;  //which domain is this pwm pin (soc/sm)
    int pinmux_id;   //what is the pinmux id (pinmux index)
    int pinmux_gpio; //what is the GPIO mode pinmux num
    int pinmux_pwm;  //what is the PWM mode pinmux num
    int pin_gpio_id; //what is the GPIO ID of this pin
} pmic_pwm_pin_info_t;


#define delay_1ms(ms) delay_us((ms) * 1000)
#define ARRAY_NUM(a)                (sizeof(a)/sizeof(a[0]))

/**
 * \brief Initializes a voltage domain with PMIC and bulk information.
 *
 * This function sets up a voltage domain for "VCORE" using the SY8827N PMIC.
 * It allocates or reuses a voltage_t structure, finds the PMIC and bulk info,
 * initializes the hardware, and adds it to the list if successful.
 *
 * \param i2c_bus The I2C bus number.
 * \param i2c_addr The I2C address.
 * \param bulk The bulk index.
 * \return 0 on success, -1 on failure.
 */
int init_voltage(
    unsigned int i2c_bus,
    unsigned int i2c_addr,
    unsigned int bulk);

/**
 * \brief Lists all voltage domains.
 *
 * This function iterates through the list of voltage domains and logs information about each one,
 * including domain name, current voltage, PMIC name, bulk index, I2C bus, and address.
 */
void list_voltage(void);

/**
 * \brief Gets the current voltage for a specified domain.
 *
 * This function retrieves the current voltage from the PMIC for the given domain.
 * The voltage can be returned in microvolts or millivolts based on the unit parameter.
 *
 * \param domain The name of the voltage domain.
 * \param unit The unit for the returned voltage (MILLI_VOLTS or MICRO_VOLTS).
 * \return The current voltage in the specified unit, or -1 on error.
 */
int get_voltage(const char * domain, unsigned int unit);

/**
 * \brief Sets the voltage for a specified domain.
 *
 * This function sets the target voltage for the given domain using the PMIC.
 * It supports different units and modes (step or direct tuning).
 *
 * \param domain The name of the voltage domain.
 * \param voltage The target voltage value.
 * \param mode The tuning mode (0 for direct, non-zero for step).
 * \param unit The unit of the target voltage (MILLI_VOLTS or MICRO_VOLTS).
 * \return 0 on success, -1 on failure.
 */
int set_voltage(const char * domain, unsigned int voltage, unsigned int mode, unsigned int unit);

/**
 * \brief Turns the voltage regulator on or off for a specified domain.
 *
 * This function enables or disables the voltage regulator for the given domain using the PMIC.
 *
 * \param domain The name of the voltage domain.
 * \param on True to turn on, false to turn off.
 * \return 0 on success, -1 on failure.
 */
int vcore_on(const char * domain, bool on);
/**
 * \brief Finds a voltage domain by its name.
 *
 * This function searches the list of voltage domains for one matching the given domain name.
 *
 * \param domain The name of the voltage domain to find.
 * \return Pointer to the voltage_t structure if found, NULL otherwise.
 */
voltage_t * find_voltage(const char *domain);

/**
 * \brief Finds a PMIC by its name.
 *
 * This function searches for a PMIC structure matching the given name.
 *
 * \param name The name of the PMIC to find.
 * \return Pointer to the pmic_t structure if found, NULL otherwise.
 */
pmic_t * find_pmic(const char *name);

/**
 * \brief Read a single PMIC register over I2C.
 *
 * \param p_hw Hardware descriptor containing I2C bus and address.
 * \param reg Register index to read.
 * \param p_val Pointer to store the read value.
 * \returns `I2C_OK` on success or an error code from the I2C layer.
 */
int pmic_reg_rd(hw_info_t *p_hw, unsigned int reg, unsigned int * p_val);

/**
 * \brief Write a PMIC register
 *
 * \param p_pmic Pointer to the PMIC device (also contains bus/address)
 * \param reg    Register index to write
 * \param val    Value to write
 * \returns 0 on success, non-zero on I2C transport error or mismatch
 */
int pmic_write(hw_info_t *p_hw, unsigned int reg, unsigned int val);

/**
 * \brief Find a bulk regulator entry by index.
 *
 * \param bulk Pointer to the first element of a `bulk_info_t` array.
 * \param i_bulk Index of the bulk regulator to find.
 * \returns Pointer to matching `bulk_info_t` or NULL if not found.
 */
bulk_info_t * find_bulk(bulk_info_t *bulk, unsigned int i_bulk);

/**
 * \brief Validate a requested bulk regulator voltage.
 *
 * \param p_bulk Pointer to the bulk regulator descriptor.
 * \param voltage Requested voltage in microvolts.
 * \returns 0 if valid; non-zero bitmask describing validation failures.
 */
int valid_voltage(bulk_info_t *p_bulk, unsigned int voltage);

#endif /*  __VOLTAGE__*/
