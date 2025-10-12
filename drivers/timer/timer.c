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
 * @file    timer.c
 *
 * @brief   This file contains the implementation of the Timer driver
 *
 * @details 
 */

//****************************** Include files *********************************

#include "timer.h"
#include "timer_internal.h"
#include "clk.h"
#include "dev_common.h"
#include "hw_reg_macro.h"
#include "hardware_reg.h"
#include "syna_device.h"
#define	GPIO_DEB		0
#define GPIO_NUM 		3
#if GPIO_DEB
	#include "gpio.h"
	#include "sr110_device.h"
	#include "pinmux.h"
#endif

//*************************** Variable Definitions *****************************

/**
 * Local variables
 */

/// Timer Driver main initialization flag
static bool timer_driver_is_initialized = false;

/// System Counter Initialization flag
static bool timer_syscounter_is_initialized = false;

/// Counter for how many times all timers were busy upon a start/wait request
static uint16_t timer_all_busy_count = 0;

/// List of interrupts for each timer on Vector Table
static const uint32_t timer_int_arr[TIMER_MAX_NUM_TIMERS] = 
{
	TIMER0_IRQn, 
	TIMER1_IRQn, 
	TIMER2_IRQn, 
	TIMER3_AON_IRQn, 
	SLOWCLK_TIMER_IRQn
};

/// Array of all timers with internal fields
/// Each timer contains: status, usage_count, event, callback
static timer_configuration_t timer_configuration[TIMER_MAX_NUM_TIMERS] = 
{
	[TIMER0].status			= TIMER_UNINITIALIZED,
	[TIMER1].status			= TIMER_UNINITIALIZED,
	[TIMER2].status			= TIMER_UNINITIALIZED,
	[TIMER3].status			= TIMER_UNINITIALIZED,
	[TIMER_SLOWCLK].status	= TIMER_UNINITIALIZED
};

/**
 * Global variables
 */

//************************ Local function declarations *************************

//**************************** Function definitions ****************************

static void		timer_init_timer_configuration(en_timer_id timer_id);
static int32_t	timer_init_system_timers(void);
static int32_t	timer_init_syscounter(void);
static void		timer_init_syscounter_register_sequence(void);
static int32_t	timer_init_systimer(en_timer_id timer_id);
static int32_t	timer_init_systimer_register_sequence(en_timer_id timer_id, uint32_t clk_freq);
static int32_t	timer_init_cmsdk_timers(void);
static void		timer_init_cmsdk_timers_register_sequence(void);
static int32_t	timer_get_idle_timer(en_timer_id* p_timer_id);
static int32_t	timer_prepare(uint32_t* p_timeout_ticks, pf_timer_cb callback_func, en_timer_id* p_timer_id);
static void		timer_disable_interrupt_register_sequence(en_timer_id timer_id);
static int32_t	timer_start_register_sequence(en_timer_id timer_id, uint32_t timeout_ticks);
static int32_t	timer_stop_register_sequence(en_timer_id timer_id);
static int32_t	timer_get_remaining_ticks_register_sequence(en_timer_id timer_id, uint32_t* p_remaining_ticks);

//******************************************************************************
//****************************** Internal functions ****************************
//******************************************************************************

/**
 * @brief	Initialize a timer configuration
 * @param	timer_id - timer identification value
 * @return	none
 */
static void timer_init_timer_configuration(en_timer_id timer_id)
{
	timer_configuration[timer_id].status		= TIMER_IDLE;
	timer_configuration[timer_id].usage_count	= 0;
	timer_configuration[timer_id].event			= TIMER_EXPIRED;
	timer_configuration[timer_id].callback		= NULL;
}

/**
 * @brief	Initialization of all system timers
 * @param	none
 * @return	Success/error code
 */
static int32_t timer_init_system_timers(void)
{
	uint32_t i;
	int32_t rc = ARM_DRIVER_OK;
	en_timer_id timer_id = TIMER0;
	
	rc = timer_init_syscounter();	// Initialize the System Counter
	if (rc != ARM_DRIVER_OK)
		return rc;

	for (i = TIMER0; i < TIMER_NUM_SYSTEM_TIMERS; i++)	// Initialize all of the system timers
	{
		rc = timer_init_systimer(timer_id);
		if (rc != ARM_DRIVER_OK)
			return rc;
		timer_id++;
	}

	return rc;
}

/**
 * @brief	Initialization of the system counter
 * @param	none
 * @return	Success/error code
 */
static int32_t timer_init_syscounter(void)
{
	timer_syscounter_is_initialized = HW_REG_FIELD_READ(SYSCOUNT_CTRL_S_BASE_ADDRESS, SYSCOUNT_CTRL_CNTCR, EN);	// Get the system counter enable value
	if (!timer_syscounter_is_initialized)	// Check if the System Counter has already been initialized
	{
		timer_init_syscounter_register_sequence();
		timer_syscounter_is_initialized = true;
	}
	return ARM_DRIVER_OK;
}

/**
 * @brief	System Counter initialization register sequence
 * @param	none
 * @return	none
 */
static void timer_init_syscounter_register_sequence(void)
{
	// Documentation @ https://developer.arm.com/documentation/101370/0000/System-time-components/System-Counter/Counter-operation?lang=en
	HW_REG_FIELD_WRITE(SYSCOUNT_CTRL_S_BASE_ADDRESS, SYSCOUNT_CTRL_CNTCR, EN, 0)				// Disable the system counter by clearing CNTCR.EN
	hw_reg_write(SYSCOUNT_CTRL_REG_ADDR_BY_BASE(SYSCOUNT_CTRL_S_BASE_ADDRESS, CNTCV_LOW), 0);	// Set counter value to zero by clearing CNTCV_LOW & CNTCV_HIGH
	hw_reg_write(SYSCOUNT_CTRL_REG_ADDR_BY_BASE(SYSCOUNT_CTRL_S_BASE_ADDRESS, CNTCV_HIGH), 0);	
	HW_REG_FIELD_WRITE(SYSCOUNT_CTRL_S_BASE_ADDRESS, SYSCOUNT_CTRL_CNTCR, INTRMASK, 0)			// Disable interrupt by clearing CNTCR.INTRCLR
	HW_REG_FIELD_WRITE(SYSCOUNT_CTRL_S_BASE_ADDRESS, SYSCOUNT_CTRL_CNTCR, SCEN, 0)				// Disable scale by clearing CNTCR.SCEN
	HW_REG_FIELD_WRITE(SYSCOUNT_CTRL_S_BASE_ADDRESS, SYSCOUNT_CTRL_CNTCR, EN, 1)				// Enable the counter by setting CNTCR.EN = 1
}

/**
 * @brief	Initialization of a system timer by id
 * @param	timer_id - timer identification value
 * @return	Success/error code
 */
static int32_t timer_init_systimer(en_timer_id timer_id)
{
	int32_t rc = ARM_DRIVER_OK;
	uint32_t clk_freq;

	if (timer_id >= TIMER_NUM_SYSTEM_TIMERS)
		return TIMER_ERROR_INVALID_ID;

	if (timer_configuration[timer_id].status == TIMER_UNINITIALIZED)
	{
		rc = clk_get_rate(CPU_CNT_CLK, &clk_freq);
		if (rc != ARM_DRIVER_OK)
			return TIMER_ERROR_CLK;

		NVIC_DisableIRQ(timer_int_arr[timer_id]);

		rc = timer_init_systimer_register_sequence(timer_id, clk_freq);
		if (rc != ARM_DRIVER_OK)
			return rc;

		timer_init_timer_configuration(timer_id);
	}

	return rc;
}

/**
 * @brief	System timer initialization register sequence
 * @param	timer_id - timer identification value
 * @param	clk_freq - clock frequency value
 * @return	Success/error code
 */
static int32_t timer_init_systimer_register_sequence(en_timer_id timer_id, uint32_t clk_freq)
{
	// Documentation @ https://developer.arm.com/documentation/101370/0000/System-time-components/System-Timer/System-Timer-operation?lang=en
	switch(timer_id)
	{
		case TIMER0:
			HW_REG_FIELD_WRITE(TIMER_BASE_ADDR_BY_NUM(0), TIMER0_CNTP_CTL, IMASK, 1)	// Disable interrupt by setting CNTP_CTL.IMASK = 1 (IMPORTANT - otherwise the interrupt will constantly trigger)
			HW_REG_FIELD_WRITE(TIMER_BASE_ADDR_BY_NUM(0), TIMER0_CNTP_AIVAL_CTL, EN, 0)	// Disable autoinc by clearing CNTP_AIVAL_CTL.EN
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(0, CNTFRQ), clk_freq);					// Set counter frequency by setting CNTFRQ with a Hz value (does not actually affect the timer)
			HW_REG_FIELD_WRITE(TIMER_BASE_ADDR_BY_NUM(0), TIMER0_CNTP_CTL, ENABLE, 1)	// Enable timer by setting CNTP_CTL.ENABLE = 1
			break;
		case TIMER1:
			HW_REG_FIELD_WRITE(TIMER_BASE_ADDR_BY_NUM(1), TIMER1_CNTP_CTL, IMASK, 1)
			HW_REG_FIELD_WRITE(TIMER_BASE_ADDR_BY_NUM(1), TIMER1_CNTP_AIVAL_CTL, EN, 0)
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(1, CNTFRQ), clk_freq);
			HW_REG_FIELD_WRITE(TIMER_BASE_ADDR_BY_NUM(1), TIMER1_CNTP_CTL, ENABLE, 1)
			break;
		case TIMER2:
			HW_REG_FIELD_WRITE(TIMER_BASE_ADDR_BY_NUM(2), TIMER2_CNTP_CTL, IMASK, 1)
			HW_REG_FIELD_WRITE(TIMER_BASE_ADDR_BY_NUM(2), TIMER2_CNTP_AIVAL_CTL, EN, 0)
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(2, CNTFRQ), clk_freq);
			HW_REG_FIELD_WRITE(TIMER_BASE_ADDR_BY_NUM(2), TIMER2_CNTP_CTL, ENABLE, 1)
			break;
		case TIMER3:
			HW_REG_FIELD_WRITE(TIMER_BASE_ADDR_BY_NUM(3), TIMER3_CNTP_CTL, IMASK, 1)
			HW_REG_FIELD_WRITE(TIMER_BASE_ADDR_BY_NUM(3), TIMER3_CNTP_AIVAL_CTL, EN, 0)
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(3, CNTFRQ), clk_freq);
			HW_REG_FIELD_WRITE(TIMER_BASE_ADDR_BY_NUM(3), TIMER3_CNTP_CTL, ENABLE, 1)
			break;
		default:
			return TIMER_ERROR_INVALID_ID;
	}
	return ARM_DRIVER_OK;
}

/**
 * @brief	Initialization of the cmsdk timers
 * @param	none
 * @return	Success/error code
 */
static int32_t timer_init_cmsdk_timers(void)
{
	if (timer_configuration[TIMER_SLOWCLK].status == TIMER_UNINITIALIZED)
	{
		timer_init_cmsdk_timers_register_sequence();
		timer_init_timer_configuration(TIMER_SLOWCLK);
		NVIC_DisableIRQ(timer_int_arr[TIMER_SLOWCLK]);
	}

	return ARM_DRIVER_OK;
}

/**
 * @brief	Cmsdk timer initialization register sequence
 * @param	none
 * @return	Success/error code
 */
static void timer_init_cmsdk_timers_register_sequence(void)
{
	hw_reg_write(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_CTRL_OFFSET, 0);		// CTRL - reset (disables interrupt as well)
	hw_reg_write(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_VALUE_OFFSET, 0);		// VALUE - reset
	hw_reg_write(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_RELOAD_OFFSET, 0);		// RELOAD - reset
	hw_reg_write(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_INTCLEAR_OFFSET, 1);	// INTCLEAR - Timer interrupt. Write one to clear.
}

/**
 * @brief		Gets an idle timer if there is one available
 * @param[OUT]	p_timer_id - pointer to timer identification value
 * @return		Success/error code
 */
static int32_t timer_get_idle_timer(en_timer_id* p_timer_id)	// Thread Safe
{
	en_timer_id timer_id;

	vTaskSuspendAll();	// Enter critical section
	for (timer_id = TIMER0; timer_id < TIMER_MAX_NUM_TIMERS; timer_id++)
	{
		if (timer_configuration[timer_id].status == TIMER_IDLE)
		{
			timer_configuration[timer_id].status = TIMER_RUNNING;	// Found available timer, changing status to running
			*p_timer_id = timer_id;
			xTaskResumeAll();	// Exit critical section
			return ARM_DRIVER_OK;
		}
	}
	xTaskResumeAll();	// Exit critical section
	timer_all_busy_count++;
	
	return TIMER_ERROR_TIMER_BUSY;
}


static int32_t timer_prepare_valid_params(uint32_t* p_timeout_ticks)
{
	int32_t rc;
	uint32_t min_timeout_ticks, max_timeout_ticks;

	if (!timer_driver_is_initialized)
		return TIMER_ERROR_NOT_INITIALIZED;

	rc = timer_get_timeout_range_ticks(&min_timeout_ticks, &max_timeout_ticks);
	if (rc != ARM_DRIVER_OK)
		return rc;

	if ((*p_timeout_ticks < min_timeout_ticks) || (*p_timeout_ticks > max_timeout_ticks))
		return TIMER_ERROR_INVALID_TIMEOUT;

	return ARM_DRIVER_OK;
}

/**
 * @brief		Prepare timer for activation
 * @details     Verify initialization & timeout range, get an idle timer, assign callback and increment usage count
 * @param[OUT]	p_timeout_ticks - pointer to timeout value in clock ticks, will also get updated
 * @param       callback_func - supplied cb function
 * @param[OUT]	p_timer_id - pointer to timer identification
 * @return		Success/error code
 */
static int32_t timer_prepare(uint32_t* p_timeout_ticks, pf_timer_cb callback_func, en_timer_id* p_timer_id)
{
	int32_t rc = ARM_DRIVER_OK;

	rc = timer_prepare_valid_params(p_timeout_ticks);
	if (rc != ARM_DRIVER_OK)
		return rc;

	rc = timer_get_idle_timer(p_timer_id);
	if (rc != ARM_DRIVER_OK)
		return rc;

	if (*p_timer_id < TIMER_SLOWCLK)
	{
		*p_timeout_ticks = *p_timeout_ticks - TIMER_OVERHEAD_TICKS; // For timers 0-3 Reduce the number of ticks needed accordingly
	}
	
	timer_configuration[*p_timer_id].callback = callback_func;
	timer_configuration[*p_timer_id].usage_count++;

	return rc;
}

/**
 * @brief		Prepare slock clock timer for activation
 * @details     Verify initialization & timeout range, mark time is running
 * 				assign callback and increment usage count
 * @param[OUT]	p_timeout_ticks - pointer to timeout value in clock ticks, will also get updated
 * @param       callback_func - supplied cb function
 * @return		Success/error code
 */
static int32_t timer_prepare_slowclk(uint32_t* p_timeout_ticks, pf_timer_cb callback_func)
{
	int32_t rc = ARM_DRIVER_OK;

	rc = timer_prepare_valid_params(p_timeout_ticks);
	if (rc != ARM_DRIVER_OK)
		return rc;

	if (timer_configuration[TIMER_SLOWCLK].status == TIMER_IDLE)
		timer_configuration[TIMER_SLOWCLK].status = TIMER_RUNNING;
	else
		return ARM_DRIVER_ERROR;

	timer_configuration[TIMER_SLOWCLK].callback = callback_func;
	timer_configuration[TIMER_SLOWCLK].usage_count++;

	return rc;
}


/**
 * @brief	Disable timer interrupt register sequence
 * @param	timer_id - timer identification value
 * @return	Success/error code
 */
ISR_CODE static void timer_disable_interrupt_register_sequence(en_timer_id timer_id)
{
	switch(timer_id)
	{
		case TIMER0:	// System timers need to be reset after every timeout (or else they raise interrupt flag immediately next time)
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(0, CNTP_CTL), TIMER_SYSTEM_TIMER_DISABLE); // CNTP_CTL.IMASK = 1 & CNTP_CTL.ENABLE = 0
			__ISB();
			__DSB();
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(0, CNTP_CTL), TIMER_SYSTEM_TIMER_ENABLE_IMASK);
			break;
		case TIMER1:
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(1, CNTP_CTL), TIMER_SYSTEM_TIMER_DISABLE);
			__ISB();
			__DSB();
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(1, CNTP_CTL), TIMER_SYSTEM_TIMER_ENABLE_IMASK);
			break;
		case TIMER2:
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(2, CNTP_CTL), TIMER_SYSTEM_TIMER_DISABLE);
			__ISB();
			__DSB();
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(2, CNTP_CTL), TIMER_SYSTEM_TIMER_ENABLE_IMASK);
			break;
		case TIMER3:
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(3, CNTP_CTL), TIMER_SYSTEM_TIMER_DISABLE);
			__ISB();
			__DSB();
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(3, CNTP_CTL), TIMER_SYSTEM_TIMER_ENABLE_IMASK);
			break;
		case TIMER_SLOWCLK:
			hw_reg_write(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_INTCLEAR_OFFSET, 1);	// INTCLEAR - Timer interrupt. Write one to clear.
			__ISB();
			__DSB();
			hw_reg_write(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_CTRL_OFFSET, 0);		// CTRL - reset (disables interrupt as well)
			break;
		default:
			break;
	}
}

/**
 * @brief	Start timer register sequence
 * @param	timer_id - timer identification value
 * @param	timeout_ticks - timeout value in clock ticks
 * @return	Success/error code
 */
static int32_t timer_start_register_sequence(en_timer_id timer_id, uint32_t timeout_ticks)
{
	// Note: For TIMER0:3, it is important to clear the interrupt mask last since the interrupt flag is raised while idle
	switch(timer_id)
	{
		case TIMER0:
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(0, CNTP_TVAL), timeout_ticks);						// Set timeout value in clock ticks by setting CNTP_TVAL
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(0, CNTP_CTL), TIMER_SYSTEM_TIMER_DISABLE_IMASK);			
			break;
		case TIMER1:
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(1, CNTP_TVAL), timeout_ticks);
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(1, CNTP_CTL), TIMER_SYSTEM_TIMER_DISABLE_IMASK);
			break;
		case TIMER2:
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(2, CNTP_TVAL), timeout_ticks);
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(2, CNTP_CTL), TIMER_SYSTEM_TIMER_DISABLE_IMASK);
			break;
		case TIMER3:
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(3, CNTP_TVAL), timeout_ticks);
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(3, CNTP_CTL), TIMER_SYSTEM_TIMER_DISABLE_IMASK);
			break;
		case TIMER_SLOWCLK:
			hw_reg_write(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_VALUE_OFFSET, timeout_ticks);	// Set value to same as reload
			hw_reg_write(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_RELOAD_OFFSET, timeout_ticks);	// Program reload to the same value as value before starting the timer
			HW_REG_FIELD_WRITE(TIMER_SLOWCLK_BASE_ADDRESS, TIMER_SLOWCLK_CTRL, TimerIntEn, 1)		// Enable interrupt by setting TimerIntEn
			NVIC_EnableIRQ(SLOWCLK_TIMER_IRQn);														// Set interrupt priority to level 0
			HW_REG_FIELD_WRITE(TIMER_SLOWCLK_BASE_ADDRESS, TIMER_SLOWCLK_CTRL, Enable, 1)			// Enable timer by setting Enable
			break;
		default:
			return TIMER_ERROR_INVALID_ID;
	}
	return ARM_DRIVER_OK;
}

/**
 * @brief	Stop timer register sequence
 * @param	timer_id - timer identification value
 * @return	Success/error code
 */
static int32_t timer_stop_register_sequence(en_timer_id timer_id)
{
	switch(timer_id)
	{
		case TIMER0:
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(0, CNTP_TVAL), 0);	// Set timeout value in clock ticks by setting CNTP_TVAL
			break;
		case TIMER1:
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(1, CNTP_TVAL), 0);
			break;
		case TIMER2:
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(2, CNTP_TVAL), 0);
			break;
		case TIMER3:
			hw_reg_write(TIMER_REG_ADDR_BY_NUM(3, CNTP_TVAL), 0);
			break;
		case TIMER_SLOWCLK:
			hw_reg_write(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_VALUE_OFFSET, 1);	// Set timeout
			break;
		default:
			return TIMER_ERROR_INVALID_ID;
	}
	return ARM_DRIVER_OK;
}

/**
 * @brief		Get remaining clock ticks from a timer register sequence
 * @param		timer_id - timer identification value
 * @param[OUT]	p_remaining_ticks - pointer to remaining clock ticks
 * @return		Success/error code
 */
static int32_t timer_get_remaining_ticks_register_sequence(en_timer_id timer_id, uint32_t* p_remaining_ticks)
{
	switch(timer_id)
	{
		case TIMER0:
			*p_remaining_ticks = hw_reg_read(TIMER_REG_ADDR_BY_NUM(0, CNTP_TVAL));						// Get remaining timeout value in clock ticks by getting CNTP_TVAL
			break;
		case TIMER1:
			*p_remaining_ticks = hw_reg_read(TIMER_REG_ADDR_BY_NUM(1, CNTP_TVAL));
			break;
		case TIMER2:
			*p_remaining_ticks = hw_reg_read(TIMER_REG_ADDR_BY_NUM(2, CNTP_TVAL));
			break;
		case TIMER3:
			*p_remaining_ticks = hw_reg_read(TIMER_REG_ADDR_BY_NUM(3, CNTP_TVAL));
			break;
		case TIMER_SLOWCLK:
			*p_remaining_ticks = hw_reg_read(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_VALUE_OFFSET);	// Get remaining timeout value in clock ticks by getting VALUE
			break;
		default:
			return TIMER_ERROR_INVALID_ID;
	}
	return ARM_DRIVER_OK;
}

ISR_CODE void timer_handler_main(en_timer_id timer_id)
{
	NVIC_DisableIRQ(timer_int_arr[timer_id]);
	if (timer_configuration[timer_id].callback)
	{
		(timer_configuration[timer_id].callback)(timer_id, timer_configuration[timer_id].event);
		timer_configuration[timer_id].callback = NULL;
	}
	timer_disable_interrupt_register_sequence(timer_id);
	timer_configuration[timer_id].event = TIMER_EXPIRED;
	timer_configuration[timer_id].status = TIMER_IDLE;	// Change status last since timer_get_idle_timer checks for it
}

void TIMER0_Handler(void)
{
	timer_handler_main(TIMER0);
}

void TIMER1_Handler(void)
{
	timer_handler_main(TIMER1);
}

void TIMER2_Handler(void)
{
	timer_handler_main(TIMER2);
}

void TIMER3_Handler(void)
{
	timer_handler_main(TIMER3);
}

#if GPIO_DEB

#define i_gpio_0_DW_apb_gpio_addr_block_BaseAddress 		MEMMAP_GPIO0_BASE_ADDRESS
#define i_gpio_0_GPIO_SWPORTA_DR							(i_gpio_0_DW_apb_gpio_addr_block_BaseAddress + 0x0)
#define i_gpio_0_GPIO_SWPORTA_DDR							(i_gpio_0_DW_apb_gpio_addr_block_BaseAddress + 0x4)

void enable_GPIO(uint32_t gpio_num)
{
	uint32_t reg_value = *(uint32_t*)i_gpio_0_GPIO_SWPORTA_DDR;

	*(uint32_t*)i_gpio_0_GPIO_SWPORTA_DDR = reg_value | (1 << gpio_num);      //0x1 (OUT): Output Direction
}

void toggle_GPIO(uint32_t gpio_num)
{
	uint32_t reg_value = *(uint32_t*)i_gpio_0_GPIO_SWPORTA_DR;

	reg_value ^= 1 << gpio_num;
	*(uint32_t*)i_gpio_0_GPIO_SWPORTA_DR = reg_value;
}
#endif

void SLOWCLK_Timer_Handler(void)
{
#if	CONFIG_MODULE_USE_SLOWCLK_TIMER_AS_SYSTICK
	uint32_t ulPreviousMask;

    ulPreviousMask = portSET_INTERRUPT_MASK_FROM_ISR();
    {
        /* Increment the RTOS tick. */
        if( xTaskIncrementTick() != pdFALSE )
        {
            /* Pend a context switch. */
            portNVIC_INT_CTRL_REG = portNVIC_PENDSVSET_BIT;
        }
    }

#if GPIO_DEB
    toggle_GPIO(GPIO_NUM);
    toggle_GPIO(GPIO_NUM);
#endif

    // Acl Slow timer interrupt at APB
    hw_reg_write(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_INTCLEAR_OFFSET, 1);

    // Clear Pendind in IRQ
    NVIC_ClearPendingIRQ(SLOWCLK_TIMER_IRQn);

    // Clear mask interrupt
    portCLEAR_INTERRUPT_MASK_FROM_ISR( ulPreviousMask );


#elif	CONFIG_MODULE_DEBUG_SLOWCLK_TIMER
	//	timer_handler_main(TIMER_SLOWCLK);
	if (timer_configuration[TIMER_SLOWCLK].callback)
	{
		(timer_configuration[TIMER_SLOWCLK].callback)(TIMER_SLOWCLK, timer_configuration[TIMER_SLOWCLK].event);
	}
	// Clear interrupt pending bit
	while (hw_reg_read(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_INTCLEAR_OFFSET))
	{
		hw_reg_write(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_INTCLEAR_OFFSET, 1);			// This caused double interrupt (don't know why...).
	}

#else
	timer_handler_main(TIMER_SLOWCLK);
#endif
}

//******************************************************************************
//****************************** API functions *********************************
//******************************************************************************

//*******************************************************************************//

#if ( configUSE_TICKLESS_IDLE == 2 )

#define portMISSED_COUNTS_FACTOR    					( 94UL )				// Used the same value Free RTOS is using + 10 cycles
#define portMAX_24_BIT_NUMBER       					( 0xffffffffUL )		// https://developer.arm.com/documentation/ddi0479/d/apb-components/apb-timer/programmers-model?lang=en


/**
 * @brief The number of SysTick increments that make up one tick period.
 */
    PRIVILEGED_DATA static uint32_t ulTimerCountsForOneTick = 0;

/**
 * @brief The maximum number of tick periods that can be suppressed is
 * limited by the 32 bit resolution of the Slow Timer timer.
 */
    PRIVILEGED_DATA static uint32_t xMaximumPossibleSuppressedTicks = 0;

/**
 * @brief Compensate for the CPU cycles that pass while the SysTick is
 * stopped (low power functionality only).
 */
    PRIVILEGED_DATA static uint32_t ulStoppedTimerCompensation = 0;
#endif /* configUSE_TICKLESS_IDLE */

 /*****************************************************************************************************/


#if	(CONFIG_MODULE_USE_SLOWCLK_TIMER_AS_SYSTICK)
INIT_CODE int32_t timer_start_slow_clk_timer_as_systick(void)
{
	int32_t rc = ARM_DRIVER_OK;
    /* Calculate the constants required to configure the tick interrupt. */
    #if ( configUSE_TICKLESS_IDLE == 2 )
    {
        ulTimerCountsForOneTick = ( configSYSTICK_CLOCK_HZ / configTICK_RATE_HZ );
        xMaximumPossibleSuppressedTicks = portMAX_24_BIT_NUMBER / ulTimerCountsForOneTick;
        ulStoppedTimerCompensation = portMISSED_COUNTS_FACTOR / ( configCPU_CLOCK_HZ / configSYSTICK_CLOCK_HZ );
    }
    #endif /* configUSE_TICKLESS_IDLE */

	// Start slow clock timer with 1mSec counting for SysTick
	rc = timer_start_ticks_slowclk(((configSYSTICK_CLOCK_HZ/configTICK_RATE_HZ) - 1UL), NULL);

	return rc;
}

#if ( configUSE_TICKLESS_IDLE == 2 )
    __attribute__( ( weak ) ) void vPortSuppressTicksAndSleep(uint32_t xExpectedIdleTime )
    {
        uint32_t ulReloadValue, ulCompleteTickPeriods, ulCompletedSysTickDecrements, ulSysTickDecrementsLeft;
        TickType_t xModifiableIdleTime;
        uint8_t counted_to_zero;
#if	1
        /* Make sure the SysTick reload value does not overflow the counter. */
        if( xExpectedIdleTime > xMaximumPossibleSuppressedTicks )
        {
            xExpectedIdleTime = xMaximumPossibleSuppressedTicks;
        }

        /* Enter a critical section but don't use the taskENTER_CRITICAL()
         * method as that will mask interrupts that should exit sleep mode. */
        __asm volatile ( "cpsid i" ::: "memory" );
        __asm volatile ( "dsb" );
        __asm volatile ( "isb" );

        /* If a context switch is pending or a task is waiting for the scheduler
         * to be unsuspended then abandon the low power entry. */
        if( eTaskConfirmSleepModeStatus() == eAbortSleep )
        {
            /* Re-enable interrupts - see comments above the cpsid instruction
             * above. */
            __asm volatile ( "cpsie i" ::: "memory" );
        }
        else
        {
            /* Stop the SysTick momentarily.  The time the SysTick is stopped for
             * is accounted for as best it can be, but using the tickless mode will
             * inevitably result in some tiny drift of the time maintained by the
             * kernel with respect to calendar time. */
            //portNVIC_SYSTICK_CTRL_REG = ( portNVIC_SYSTICK_CLK_BIT_CONFIG | portNVIC_SYSTICK_INT_BIT );
        	HW_REG_FIELD_WRITE(TIMER_SLOWCLK_BASE_ADDRESS, TIMER_SLOWCLK_CTRL, Enable, 0);

            /* Use the SysTick current-value register to determine the number of
             * SysTick decrements remaining until the next tick interrupt.  If the
             * current-value register is zero, then there are actually
             * ulTimerCountsForOneTick decrements remaining, not zero, because the
             * SysTick requests the interrupt when decrementing from 1 to 0. */
            //ulSysTickDecrementsLeft = portNVIC_SYSTICK_CURRENT_VALUE_REG;
			ulSysTickDecrementsLeft = hw_reg_read(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_VALUE_OFFSET);

            if( ulSysTickDecrementsLeft == 0 )
            {
                ulSysTickDecrementsLeft = ulTimerCountsForOneTick;
            }

            /* Calculate the reload value required to wait xExpectedIdleTime
             * tick periods.  -1 is used because this code normally executes part
             * way through the first tick period.  But if the SysTick IRQ is now
             * pending, then clear the IRQ, suppressing the first tick, and correct
             * the reload value to reflect that the second tick period is already
             * underway.  The expected idle time is always at least two ticks. */
            ulReloadValue = ulSysTickDecrementsLeft + ( ulTimerCountsForOneTick * ( xExpectedIdleTime - 1UL ) );

            //if( ( portNVIC_INT_CTRL_REG & portNVIC_PEND_SYSTICK_SET_BIT ) != 0 )
            if ( (NVIC_GetPendingIRQ(SLOWCLK_TIMER_IRQn) ) != 0 )
            {
                //portNVIC_INT_CTRL_REG = portNVIC_PEND_SYSTICK_CLEAR_BIT;
                NVIC_ClearPendingIRQ(SLOWCLK_TIMER_IRQn);

                ulReloadValue -= ulTimerCountsForOneTick;
            }

            if( ulReloadValue > ulStoppedTimerCompensation )
            {
                ulReloadValue -= ulStoppedTimerCompensation;
            }

            /* Set the new reload value. */
            //portNVIC_SYSTICK_LOAD_REG = ulReloadValue;
            hw_reg_write(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_RELOAD_OFFSET, ulReloadValue);	// Program reload to the same value as value before starting the timer


            /* Clear the SysTick count flag and set the count value back to
             * zero. */
            //portNVIC_SYSTICK_CURRENT_VALUE_REG = 0UL;
            hw_reg_write(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_VALUE_OFFSET, ulReloadValue);	// Set value to same as reload (must for Free running)


            /* Restart SysTick. */
            //portNVIC_SYSTICK_CTRL_REG |= portNVIC_SYSTICK_ENABLE_BIT;
            HW_REG_FIELD_WRITE(TIMER_SLOWCLK_BASE_ADDRESS, TIMER_SLOWCLK_CTRL, Enable, 1);

            /* Sleep until something happens.  configPRE_SLEEP_PROCESSING() can
             * set its parameter to 0 to indicate that its implementation contains
             * its own wait for interrupt or wait for event instruction, and so wfi
             * should not be executed again.  However, the original expected idle
             * time variable must remain unmodified, so a copy is taken. */
            xModifiableIdleTime = xExpectedIdleTime;
            configPRE_SLEEP_PROCESSING( xModifiableIdleTime );

            if( xModifiableIdleTime > 0 )
            {
                __asm volatile ( "dsb" ::: "memory" );
                __asm volatile ( "wfi" );
                __asm volatile ( "isb" );
            }

            configPOST_SLEEP_PROCESSING( xExpectedIdleTime );

            // Read and save INT pending bit (if any), if it is "1" ISR will clear it, but we must know if counter passed "0" later when TimeTick is update with time passed
            counted_to_zero = hw_reg_read(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_INTCLEAR_OFFSET);

            /* Re-enable interrupts to allow the interrupt that brought the MCU
             * out of sleep mode to execute immediately.  See comments above
             * the cpsid instruction above. */
            __asm volatile ( "cpsie i" ::: "memory" );
            __asm volatile ( "dsb" );
            __asm volatile ( "isb" );

            /* Disable interrupts again because the clock is about to be stopped
             * and interrupts that execute while the clock is stopped will increase
             * any slippage between the time maintained by the RTOS and calendar
             * time. */
            __asm volatile ( "cpsid i" ::: "memory" );
            __asm volatile ( "dsb" );
            __asm volatile ( "isb" );

            /* Disable the SysTick clock without reading the
             * portNVIC_SYSTICK_CTRL_REG register to ensure the
             * portNVIC_SYSTICK_COUNT_FLAG_BIT is not cleared if it is set.  Again,
             * the time the SysTick is stopped for is accounted for as best it can
             * be, but using the tickless mode will inevitably result in some tiny
             * drift of the time maintained by the kernel with respect to calendar
             * time*/
            //portNVIC_SYSTICK_CTRL_REG = ( portNVIC_SYSTICK_CLK_BIT_CONFIG | portNVIC_SYSTICK_INT_BIT );
            HW_REG_FIELD_WRITE(TIMER_SLOWCLK_BASE_ADDRESS, TIMER_SLOWCLK_CTRL, Enable, 0);

            /* Determine whether the SysTick has already counted to zero. */
            //if( ( portNVIC_SYSTICK_CTRL_REG & portNVIC_SYSTICK_COUNT_FLAG_BIT ) != 0 )
            if ( counted_to_zero != 0 )
            {
                uint32_t ulCalculatedLoadValue;

                /* The tick interrupt ended the sleep (or is now pending), and
                 * a new tick period has started.  Reset portNVIC_SYSTICK_LOAD_REG
                 * with whatever remains of the new tick period. */
                ulCalculatedLoadValue = ( ulTimerCountsForOneTick - 1UL ) - ( ulReloadValue - hw_reg_read(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_VALUE_OFFSET) );

                /* Don't allow a tiny value, or values that have somehow
                 * underflowed because the post sleep hook did something
                 * that took too long or because the SysTick current-value register
                 * is zero. */
                if( ( ulCalculatedLoadValue <= ulStoppedTimerCompensation ) || ( ulCalculatedLoadValue > ulTimerCountsForOneTick ) )
                {
                    ulCalculatedLoadValue = ( ulTimerCountsForOneTick - 1UL );
                }

                //portNVIC_SYSTICK_LOAD_REG = ulCalculatedLoadValue;
                hw_reg_write(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_RELOAD_OFFSET, ulCalculatedLoadValue);	// Program reload to the same value as value before starting the timer
                hw_reg_write(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_VALUE_OFFSET, ulCalculatedLoadValue);	// Set value to same as reload


                /* As the pending tick will be processed as soon as this
                 * function exits, the tick value maintained by the tick is stepped
                 * forward by one less than the time spent waiting. */
                ulCompleteTickPeriods = xExpectedIdleTime - 1UL;
            }
            else
            {
            	uint32_t ulCalculatedLoadValue;
            	/* Something other than the tick interrupt ended the sleep. */

                /* Use the SysTick current-value register to determine the
                 * number of SysTick decrements remaining until the expected idle
                 * time would have ended. */
                //ulSysTickDecrementsLeft = portNVIC_SYSTICK_CURRENT_VALUE_REG;
            	ulSysTickDecrementsLeft = hw_reg_read(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_VALUE_OFFSET);
                #if ( portNVIC_SYSTICK_CLK_BIT_CONFIG != portNVIC_SYSTICK_CLK_BIT )
                {
                    /* If the SysTick is not using the core clock, the current-
                     * value register might still be zero here.  In that case, the
                     * SysTick didn't load from the reload register, and there are
                     * ulReloadValue decrements remaining in the expected idle
                     * time, not zero. */
                    if( ulSysTickDecrementsLeft == 0 )
                    {
                        ulSysTickDecrementsLeft = ulReloadValue;
                    }
                }
                #endif /* portNVIC_SYSTICK_CLK_BIT_CONFIG */

                /* Work out how long the sleep lasted rounded to complete tick
                 * periods (not the ulReload value which accounted for part
                 * ticks). */
                ulCompletedSysTickDecrements = ( xExpectedIdleTime * ulTimerCountsForOneTick ) - ulSysTickDecrementsLeft;

                /* How many complete tick periods passed while the processor
                 * was waiting? */
                ulCompleteTickPeriods = ulCompletedSysTickDecrements / ulTimerCountsForOneTick;

                /* The reload value is set to whatever fraction of a single tick
                 * period remains. */
                //portNVIC_SYSTICK_LOAD_REG = ( ( ulCompleteTickPeriods + 1UL ) * ulTimerCountsForOneTick ) - ulCompletedSysTickDecrements;
                ulCalculatedLoadValue =  ( ( ulCompleteTickPeriods + 1UL ) * ulTimerCountsForOneTick ) - ulCompletedSysTickDecrements;

                hw_reg_write(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_RELOAD_OFFSET, ulCalculatedLoadValue);	// Program reload to the same value as value before starting the timer
                hw_reg_write(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_VALUE_OFFSET, ulCalculatedLoadValue);	// Set value to same as reload

            }

            /* Restart SysTick so it runs from portNVIC_SYSTICK_LOAD_REG again,
             * then set portNVIC_SYSTICK_LOAD_REG back to its standard value.  If
             * the SysTick is not using the core clock, temporarily configure it to
             * use the core clock.  This configuration forces the SysTick to load
             * from portNVIC_SYSTICK_LOAD_REG immediately instead of at the next
             * cycle of the other clock.  Then portNVIC_SYSTICK_LOAD_REG is ready
             * to receive the standard value immediately. */
            //portNVIC_SYSTICK_CURRENT_VALUE_REG = 0UL;
            //portNVIC_SYSTICK_CTRL_REG = portNVIC_SYSTICK_CLK_BIT | portNVIC_SYSTICK_INT_BIT | portNVIC_SYSTICK_ENABLE_BIT;
            HW_REG_FIELD_WRITE(TIMER_SLOWCLK_BASE_ADDRESS, TIMER_SLOWCLK_CTRL, Enable, 1);

            #if ( portNVIC_SYSTICK_CLK_BIT_CONFIG == portNVIC_SYSTICK_CLK_BIT )
            {
                //portNVIC_SYSTICK_LOAD_REG = ulTimerCountsForOneTick - 1UL;
                hw_reg_write(TIMER_SLOWCLK_BASE_ADDRESS + TIMER_SLOWCLK_RELOAD_OFFSET, ulTimerCountsForOneTick - 1UL);
            }
            #else
            {
                /* The temporary usage of the core clock has served its purpose,
                 * as described above.  Resume usage of the other clock. */
                portNVIC_SYSTICK_CTRL_REG = portNVIC_SYSTICK_CLK_BIT | portNVIC_SYSTICK_INT_BIT;

                if( ( portNVIC_SYSTICK_CTRL_REG & portNVIC_SYSTICK_COUNT_FLAG_BIT ) != 0 )
                {
                    /* The partial tick period already ended.  Be sure the SysTick
                     * counts it only once. */
                    portNVIC_SYSTICK_CURRENT_VALUE_REG = 0;
                }

                portNVIC_SYSTICK_LOAD_REG = ulTimerCountsForOneTick - 1UL;
                portNVIC_SYSTICK_CTRL_REG = portNVIC_SYSTICK_CLK_BIT_CONFIG | portNVIC_SYSTICK_INT_BIT | portNVIC_SYSTICK_ENABLE_BIT;
            }
            #endif /* portNVIC_SYSTICK_CLK_BIT_CONFIG */

            /* Step the tick to account for any tick periods that elapsed. */
            vTaskStepTick( ulCompleteTickPeriods );

            /* Exit with interrupts enabled. */
            __asm volatile ( "cpsie i" ::: "memory" );
        }
#endif
    }
#endif /* configUSE_TICKLESS_IDLE */





//******************************************************************************//
#endif


INIT_CODE int32_t timer_init(void)
{
	int32_t rc = ARM_DRIVER_OK;

	rc = timer_init_system_timers();	// Initialize all of the System Timers
	if (rc != ARM_DRIVER_OK)
		return rc;

	rc = timer_init_cmsdk_timers();	// Initialize all of the CMSDK Timers
	if (rc != ARM_DRIVER_OK)
		return rc;

	timer_driver_is_initialized = true;

	return rc;
}

int32_t timer_start_ticks(uint32_t timeout_ticks, pf_timer_cb callback_func, en_timer_id* p_timer_id)
{
	int32_t rc = ARM_DRIVER_OK;

	rc = timer_prepare(&timeout_ticks, callback_func, p_timer_id);
	if (rc != ARM_DRIVER_OK)
		return rc;

	rc = timer_start_register_sequence(*p_timer_id, timeout_ticks);
	if (rc != ARM_DRIVER_OK)
		return rc;
	
	NVIC_EnableIRQ(timer_int_arr[*p_timer_id]);
	return rc;
}

int32_t timer_start_ticks_slowclk(uint32_t timeout_ticks, pf_timer_cb callback_func)
{
	int32_t rc = ARM_DRIVER_OK;

	rc = timer_prepare_slowclk(&timeout_ticks, callback_func);
	if (rc != ARM_DRIVER_OK)
		return rc;

	rc = timer_start_register_sequence(TIMER_SLOWCLK, timeout_ticks);
	if (rc != ARM_DRIVER_OK)
		return rc;

	NVIC_EnableIRQ(timer_int_arr[TIMER_SLOWCLK]);
	return rc;


}

int32_t timer_start_us(uint32_t timeout_us, pf_timer_cb callback_func, en_timer_id* p_timer_id)
{
	uint32_t timeout_ticks;
	uint32_t clk_freq;

	if (clk_get_rate(CPU_CNT_CLK, &clk_freq) != ARM_DRIVER_OK)
		return TIMER_ERROR_CLK;

	timeout_ticks = US_TO_TICK(timeout_us, clk_freq);	// Convert from us to ticks
	return timer_start_ticks(timeout_ticks, callback_func, p_timer_id);
}

int32_t timer_wait_ticks(uint32_t timeout_ticks)
{
	int32_t rc = ARM_DRIVER_OK;
	en_timer_id timer_id;
	uint32_t syscount_low_start, syscount_high_start;
	uint32_t syscount_low_end, syscount_high_end;

	rc = timer_prepare(&timeout_ticks, NULL, &timer_id);	// Not providing callback function since we don't need one
	if (rc != ARM_DRIVER_OK)
		return rc;

	timer_start_register_sequence(timer_id, timeout_ticks);
	NVIC_EnableIRQ(timer_int_arr[timer_id]);

	timer_get_system_count(&syscount_low_start, &syscount_high_start);
	while (timer_configuration[timer_id].status == TIMER_RUNNING)	// Block using while loop until timer expires
	{
		timer_get_system_count(&syscount_low_end, &syscount_high_end);
		if ((syscount_high_end - syscount_high_start) > TIMER_MAX_WAIT) 
		{
			break;	// Stop blocking in case we loop around the low syscount twice
		}
	}

	return rc;
}

int32_t timer_wait_us(uint32_t timeout_us)
{
	uint32_t timeout_ticks;
	uint32_t clk_freq;

	if (clk_get_rate(CPU_CNT_CLK, &clk_freq) != ARM_DRIVER_OK) 
		return TIMER_ERROR_CLK;

	timeout_ticks = US_TO_TICK(timeout_us, clk_freq);
	return timer_wait_ticks(timeout_ticks);
}

int32_t timer_stop(en_timer_id timer_id)
{
	if ((timer_id < TIMER0) || (timer_id > TIMER_SLOWCLK))
		return TIMER_ERROR_INVALID_ID;

	if (timer_configuration[timer_id].status == TIMER_UNINITIALIZED) 
		return TIMER_ERROR_NOT_INITIALIZED;

	timer_configuration[timer_id].event = TIMER_CANCELED;

	return timer_stop_register_sequence(timer_id);
}

int32_t timer_get_status(en_timer_id timer_id, en_timer_status* p_timer_status)
{
	if ((timer_id < TIMER0) || (timer_id > TIMER_SLOWCLK)) // Check for valid timer_id
		return TIMER_ERROR_INVALID_ID;
	
	*p_timer_status = timer_configuration[timer_id].status;
	return ARM_DRIVER_OK;
}

int32_t timer_get_remaining_ticks(en_timer_id timer_id, int32_t* p_remaining_ticks)
{
	if ((timer_id < TIMER0) || (timer_id > TIMER_SLOWCLK)) // Check for valid timer_id
		return TIMER_ERROR_INVALID_ID;

	if (timer_configuration[timer_id].status == TIMER_UNINITIALIZED) 
		return TIMER_ERROR_NOT_INITIALIZED;
	
	return timer_get_remaining_ticks_register_sequence(timer_id, (uint32_t*)p_remaining_ticks);
}

int32_t timer_get_timeout_range_ticks(uint32_t* p_min_timeout_ticks, uint32_t* p_max_timeout_ticks)
{
	uint32_t clk_freq;

	if (!timer_driver_is_initialized) 
		return TIMER_ERROR_NOT_INITIALIZED;

	if (clk_get_rate(CPU_CNT_CLK, &clk_freq) != ARM_DRIVER_OK)
		return TIMER_ERROR_CLK;

	*p_max_timeout_ticks = TIMER_MAX_TICKS;
	*p_min_timeout_ticks = US_TO_TICK(TIMER_MIN_US, clk_freq);

	return ARM_DRIVER_OK;
}

int32_t timer_get_timeout_range_us(uint32_t* p_min_timeout_us, uint32_t* p_max_timeout_us)
{
	uint32_t clk_freq;

	if (!timer_driver_is_initialized) 
		return TIMER_ERROR_NOT_INITIALIZED;

	if (clk_get_rate(CPU_CNT_CLK, &clk_freq) != ARM_DRIVER_OK)
		return TIMER_ERROR_CLK;

	*p_max_timeout_us = MAX_DELAY_US(clk_freq);
	*p_min_timeout_us = TIMER_MIN_US;

	return ARM_DRIVER_OK;
}

int32_t timer_get_statistics(uint16_t* p_busy_count, uint32_t* p_count_0, uint32_t* p_count_1, uint32_t* p_count_2, uint32_t* p_count_3, uint32_t* p_count_4)
{
	*p_busy_count = timer_all_busy_count;
	*p_count_0 = timer_configuration[TIMER0].usage_count;
	*p_count_1 = timer_configuration[TIMER1].usage_count;
	*p_count_2 = timer_configuration[TIMER2].usage_count;
	*p_count_3 = timer_configuration[TIMER3].usage_count;
	*p_count_4 = timer_configuration[TIMER_SLOWCLK].usage_count;
	return ARM_DRIVER_OK;
}

int32_t timer_clear_statistics(void)
{
	timer_all_busy_count = 0;
	timer_configuration[TIMER0].usage_count = 0;
	timer_configuration[TIMER1].usage_count = 0;
	timer_configuration[TIMER2].usage_count = 0;
	timer_configuration[TIMER3].usage_count = 0;
	timer_configuration[TIMER_SLOWCLK].usage_count = 0;
	return ARM_DRIVER_OK;
}

int32_t timer_get_system_count(uint32_t* p_syscount_low, uint32_t* p_syscount_high)
{
	if (!timer_syscounter_is_initialized) 
		return TIMER_ERROR_NOT_INITIALIZED;

	*p_syscount_low = hw_reg_read(SYSCOUNT_CTRL_S_BASE_ADDRESS + SYSCOUNT_CTRL_CNTCV_LOW_OFFSET);
	*p_syscount_high = hw_reg_read(SYSCOUNT_CTRL_S_BASE_ADDRESS + SYSCOUNT_CTRL_CNTCV_HIGH_OFFSET);
	
	return ARM_DRIVER_OK;
}
