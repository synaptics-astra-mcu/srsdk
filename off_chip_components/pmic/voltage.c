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

#include "logger.h"
#include "voltage.h"
#include "i2c.h"

int evk_pmic_type = -1;

static LIST_HEAD(s_voltage_list);

/**
 * \brief Allocates and initializes a new voltage_t structure.
 *
 * This function allocates memory for a voltage_t structure, initializes it to zero,
 * and returns a pointer to it. If memory allocation fails, it logs an error and returns NULL.
 *
 * \return Pointer to the allocated voltage_t structure on success, NULL on failure.
 */
voltage_t * voltage_alloc(void)
{
    voltage_t *p;

    p = malloc(sizeof(*p));

    if(p == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s: No memory available\n", __func__);
        return NULL;
    }

    memset(p, 0, sizeof(*p));

    return p;
}

/**
 * \brief Finds a voltage domain by its name.
 *
 * This function searches the list of voltage domains for one matching the given domain name.
 *
 * \param domain The name of the voltage domain to find.
 * \return Pointer to the voltage_t structure if found, NULL otherwise.
 */
voltage_t * find_voltage(const char *domain)
{
    voltage_t *p = NULL;

    list_for_each_entry(p, &s_voltage_list, list) {
        if (strcmp(p->domain, domain) == 0) {
            return p;
        }
    }

    return NULL;
}

/**
 * \brief Lists all voltage domains.
 *
 * This function iterates through the list of voltage domains and logs information about each one,
 * including domain name, current voltage, PMIC name, bulk index, I2C bus, and address.
 */
void list_voltage(void)
{
    voltage_t *p = NULL;
    unsigned int i;

    list_for_each_entry(p, &s_voltage_list, list) {
        LOG_INFO(LOG_MOD_GENERIC, "voltage_domain:%s, %d mv, with pmic:%s, bulk:%d, i2c_bus:%d i2c_addr:0x%x \n",
            p->domain,
            p->cur_voltage,
            p->pmic_name,
            p->p_bulk->i_bulk,
            p->hw.u.i2c.bus,
            p->hw.u.i2c.addr
            );
    }
}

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
    unsigned int bulk)
{
    char * domain = "VCORE";
    char * pmic_name= "SY8827N";
    voltage_t *p;
    bulk_info_t *p_bulk;
    voltage_t *p_temp;
    pmic_t * p_pmic = NULL;
    unsigned int f_new = 0;
    int ret = 0;

    p = find_voltage(domain);
    if (p == NULL) {
        p = voltage_alloc();
        if (p == NULL) {
            ret = -1;
        }
        f_new = 1;
    } else {
        list_del(&p->list);
    }

    memset(p, 0, sizeof(*p));

    p_pmic = find_pmic(pmic_name);
    if (p_pmic == NULL) {
        ret = -1;
    }

    p_bulk = find_bulk(p_pmic->p_bulk, bulk);
    if (p_bulk == NULL) {
        ret = -1;
    }

    p->hw.u.i2c.bus = i2c_bus;
    p->hw.u.i2c.addr = i2c_addr;
    ret = p_pmic->p_ops->init(&p->hw);

    if ((p_bulk != NULL) && (ret == 0)) {
        strcpy(p->domain, domain);
        p->pmic_name = p_pmic->name;
        p->p_ops = p_pmic->p_ops;
        p->p_bulk = p_bulk;
        if (f_new)
            list_add(&p->list, &s_voltage_list);
    }

    if (ret != 0) {
        if (p != NULL) {
            memset(p, 0, sizeof(*p));
            free(p);
            p = NULL;
        }
    }

    return ret;
}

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
int get_voltage(const char * domain, unsigned int unit)
{
    int ret = 0;
    voltage_t *p = NULL;
    unsigned int voltage;

    p = find_voltage(domain);

    if (p == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s not availalbe, please initial it first\n", domain);
        return -1;
    }

    if (p->p_ops->get_vol != NULL) {
        ret = p->p_ops->get_vol(&p->hw, p->p_bulk, &voltage);
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "PMIC %s do not support reading voltage\n", p->pmic_name);
    }

    if (ret == 0) {
        p->cur_voltage = voltage;
    }

    if (unit == MILLI_VOLTS)
        return p->cur_voltage/1000;
    else
        return p->cur_voltage;
}

/**
 * \brief Sets the voltage for a specified domain.
 *
 * This function sets the target voltage for the given domain using the PMIC.
 * It supports different units and modes (step or direct tuning).
 *
 * \param domain The name of the voltage domain.
 * \param target The target voltage value.
 * \param mode The tuning mode (0 for direct, non-zero for step).
 * \param unit The unit of the target voltage (MILLI_VOLTS or MICRO_VOLTS).
 * \return 0 on success, -1 on failure.
 */
int set_voltage(const char * domain, unsigned int target, unsigned int mode, unsigned int unit)
{
    int ret = 0;
    voltage_t *p = NULL;

    p = find_voltage(domain);

    if (p == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s not availalbe, please initial it first\n", domain);
        return -1;
    }

    if (unit >= MICRO_VOLTS)
        unit = MICRO_VOLTS;

    if (unit == MILLI_VOLTS)
        target *= 1000;

    if (valid_voltage(p->p_bulk, target) != 0) {
        return -1;
    }
    if (mode)
        mode = TUNE_VOLTAGE_STEP;
    else
        mode = TUNE_VOLTAGE_DIRECT;

    if (p->p_ops->set_vol != NULL) {
        ret = p->p_ops->set_vol(&p->hw, p->p_bulk, target, mode);
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "PMIC %s do not support set voltage\n", p->pmic_name);
        ret = -1;
    }

    if (ret == 0) {
        p->cur_voltage = target;
    }

    if (unit == MILLI_VOLTS) {
        LOG_INFO(LOG_MOD_GENERIC, "[%s] set voltage to %d.%03d mV: %s\n",
                domain, target/1000,  target%1000, (ret == 0)?"PASS":"FAIL");
    } else {
        LOG_INFO(LOG_MOD_GENERIC, "[%s] set voltage to %d uV: %s\n",
                domain, target, (ret == 0)?"PASS":"FAIL");
    }

    return ret;
}

/**
 * \brief Turns the voltage regulator on or off for a specified domain.
 *
 * This function enables or disables the voltage regulator for the given domain using the PMIC.
 *
 * \param domain The name of the voltage domain.
 * \param on True to turn on, false to turn off.
 * \return 0 on success, -1 on failure.
 */
int vcore_on(const char * domain, bool on)
{
    int ret = 0;
    voltage_t *p = NULL;

    p = find_voltage(domain);

    if (p == NULL) {
        LOG_ERROR(LOG_MOD_GENERIC, "%s not availalbe, please initial it first\n", domain);
        return -1;
    }

    if (p->p_ops->reg_on != NULL) {
        ret = p->p_ops->reg_on(&p->hw, p->p_bulk, on);
    } else {
        LOG_ERROR(LOG_MOD_GENERIC, "PMIC %s do not support on/off\n", p->pmic_name);
        ret = -1;
    }
    return ret;
}

/**
 * \brief Pauses or resumes PWM output for PWM PMICs.
 *
 * This function pauses or resumes the PWM output for the specified domain if it's a PWM PMIC.
 * It first checks if the board is a PWM PMIC EVK.
 *
 * \param domain The name of the voltage domain.
 * \param is_pause 1 to pause, 0 to resume.
 */
void pause_pmic_pwm_output(const char * domain, unsigned int is_pause)
{
    int ret = 0;
    voltage_t *p = NULL;
    unsigned int voltage;

    if(evk_pmic_type != -1) {
        LOG_INFO(LOG_MOD_GENERIC, "not a PWM PMIC EVK, skip output pause procedure.\n");
        return;
    }

    p = find_voltage(domain);
    if (p == NULL) {
        LOG_INFO(LOG_MOD_GENERIC, "%s not availalbe, please initial it first\n", domain);
        return;
    }

    if (p->p_ops->pause_pwm_output != NULL) {
        ret = p->p_ops->pause_pwm_output(&p->hw, is_pause);
    } else {
        LOG_INFO(LOG_MOD_GENERIC, "PMIC %s is not PWM PMIC\n", p->pmic_name);
    }
}
