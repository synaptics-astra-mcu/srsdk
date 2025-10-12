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
 * @file    watchdog.c
 *
 * @brief   This file contains the implementation of the Watchdog driver (currently only supports Secure System Watchdog)
 *
 * @details 
 */

//****************************** Include files *********************************

// #include "RTE_Components.h"
#include "syna_device.h"
#include "dev_common.h"
#include "Driver_Common.h"									// from CMSIS-Drivers pack
#include "syna_device.h"
#include "clk.h"
#include "uart.h"
#if CONFIG_MODULE_AON_ENABLED
#include "aon.h"
#endif
#include "watchdog.h"
#include "watchdog_internal.h"


//*************************** Variable Definitions *****************************

/**
 * Local variables
 */

/// Watchdog status internal variable
static en_watchdog_status watchdog_status = WATCHDOG_IDLE;

/**
 * Global variables
 */

//**************************** Function definitions ****************************

//******************************************************************************
//****************************** Internal functions ****************************
//******************************************************************************

void watchdog_init_syscounter(void)
{
	uint32_t syscounter_is_initialized;

	syscounter_is_initialized = HW_REG_FIELD_READ(SYSCOUNT_CTRL_S_BASE_ADDRESS, SYSCOUNT_CTRL_CNTCR, EN);	// Get the system counter enable value
	if (!syscounter_is_initialized)	// Check if the System Counter has already been initialized
	{
		watchdog_init_syscounter_register_sequence();
	}
}

void watchdog_init_syscounter_register_sequence(void)
{
	// Documentation @ https://developer.arm.com/documentation/101370/0000/System-time-components/System-Counter/Counter-operation?lang=en
	HW_REG_FIELD_WRITE(SYSCOUNT_CTRL_S_BASE_ADDRESS, SYSCOUNT_CTRL_CNTCR, EN, 0)				// Disable the system counter by clearing CNTCR.EN
	hw_reg_write(SYSCOUNT_CTRL_REG_ADDR_BY_BASE(SYSCOUNT_CTRL_S_BASE_ADDRESS, CNTCV_LOW), 0);	// Set counter value to zero by clearing CNTCV_LOW & CNTCV_HIGH
	hw_reg_write(SYSCOUNT_CTRL_REG_ADDR_BY_BASE(SYSCOUNT_CTRL_S_BASE_ADDRESS, CNTCV_HIGH), 0);	
	HW_REG_FIELD_WRITE(SYSCOUNT_CTRL_S_BASE_ADDRESS, SYSCOUNT_CTRL_CNTCR, INTRMASK, 0)			// Disable interrupt by clearing CNTCR.INTRCLR
	HW_REG_FIELD_WRITE(SYSCOUNT_CTRL_S_BASE_ADDRESS, SYSCOUNT_CTRL_CNTCR, SCEN, 0)				// Disable scale by clearing CNTCR.SCEN
	HW_REG_FIELD_WRITE(SYSCOUNT_CTRL_S_BASE_ADDRESS, SYSCOUNT_CTRL_CNTCR, EN, 1)				// Enable the counter by setting CNTCR.EN = 1
}

void NMI_Handler(void) // Called when watchdog timer expires the first time (NonMaskableInt_IRQn)
{
	volatile void* sp;

	/*
		The content of LR (link register / return address) is not preserved and is pushed onto the stack.
		Instead, it contains a special value known as EXC_RETURN which describes the current stack frame in use

		The possible values:
		0xFFFFFFF1	Handler Mode						MSP
		0xFFFFFFF9	Thread Mode							MSP
		0xFFFFFFFD	Thread Mode							PSP
		0xFFFFFFE1	Handler Mode (FPU Extended Frame)	MSP
		0xFFFFFFE9	Thread Mode (FPU Extended Frame)	MSP
		0xFFFFFFED	Thread Mode (FPU Extended Frame)	PSP

		We will check EXC_RETURN[2] specifically -
		* 0 -> active stack was the MSP 
		* 1 -> active stack was the PSP

		The following assembly routine does the following:
		* Checks EXC_RETURN[2] and sets condition flags
		* Moves the MSP into R0 if EXC_RETURN[2] == 0
		* Moves the PSP into R0 if EXC_RETURN[2] == 1
		* Moves the correct stack pointer from R0 to local variable sp which will be passed on to the watchdog_hook

		Within the original stack, the return address resides within sp[6] (sp + 0x18)
	*/
	
	__asm__ volatile(
		"TST LR, #4\n\t"
		"ITE EQ\n\t"
		"MRSEQ R0, MSP\n\t"
		"MRSNE R0, PSP\n\t"
		"MOV %0, R0" : "=r"(sp)
	);
	
	watchdog_hook((uint32_t*)sp);	// Run System Level Debug Hook (weak function)
}

ISR_CODE __attribute__((weak)) void watchdog_hook(uint32_t* sp)
{
	char watchdog_str[45];
	uint32_t temp_reg;
	void* r0;
	void* r1;
	void* r2;
	void* r3;
	void* r4;
	void* r5;
	void* r6;
	void* r7;
	void* r8;
	void* r9;
	void* r10;
	void* r11;
	void* r12;
	void* r13;
	void* r15;
	void* return_addr;

	__asm__("mov %0, r0" : "=r"(r0)); 
	__asm__("mov %0, r1" : "=r"(r1)); 
	__asm__("mov %0, r2" : "=r"(r2)); 
	__asm__("mov %0, r3" : "=r"(r3)); 
	__asm__("mov %0, r4" : "=r"(r4)); 
	__asm__("mov %0, r5" : "=r"(r5)); 
	__asm__("mov %0, r6" : "=r"(r6)); 
	__asm__("mov %0, r7" : "=r"(r7)); 
	__asm__("mov %0, r8" : "=r"(r8)); 
	__asm__("mov %0, r9" : "=r"(r9)); 
	__asm__("mov %0, r10" : "=r"(r10)); 
	__asm__("mov %0, r11" : "=r"(r11)); 
	__asm__("mov %0, r12" : "=r"(r12)); 
	__asm__("mov %0, r13" : "=r"(r13)); 
	__asm__("mov %0, r15" : "=r"(r15)); 

#if CONFIG_MODULE_UART_1_ENABLED					// TODO - handle all UART use cases
	// ------- UART1 disable ---------
	uart_deinit(UART1);

	// ------- UART1 enable ----------
	uart_init(UART1);

	uint32_t achieved_baudrate;

	uart_config_t config;

	config.baud_rate = WATCHDOG_HW_UART_BAUD_RATE;
	config.flow_control = 0;
	config.stop_bits = UART_STOP_BITS_ONE;
	config.parity = UART_PARITY_NONE;
	config.char_len = UART_CHAR_LEN_EIGHT;

	uart_set_configuration(UART1, &config, &achieved_baudrate);

	strcpy(watchdog_str, "Watchdog Expired!");
	uart_put_blocking(UART1, watchdog_str, WATCHDOG_HEADER_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, true);
	
	// Print Registers r0-r15
	strcpy(watchdog_str, "\nr0 : 0x");
	sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)r0);
	uart_put_blocking(UART1, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, true);

	strcpy(watchdog_str, "\nr1 : 0x");
	sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)r1);
	uart_put_blocking(UART1, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, true);

	strcpy(watchdog_str, "\nr2 : 0x");
	sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)r2);
	uart_put_blocking(UART1, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, true);

	strcpy(watchdog_str, "\nr3 : 0x");
	sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)r3);
	uart_put_blocking(UART1, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, true);

	strcpy(watchdog_str, "\nr4 : 0x");
	sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)r4);
	uart_put_blocking(UART1, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, true);

	strcpy(watchdog_str, "\nr5 : 0x");
	sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)r5);
	uart_put_blocking(UART1, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, true);

	strcpy(watchdog_str, "\nr6 : 0x");
	sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)r6);
	uart_put_blocking(UART1, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, true);

	strcpy(watchdog_str, "\nr7 : 0x");
	sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)r7);
	uart_put_blocking(UART1, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, true);

	strcpy(watchdog_str, "\nr8 : 0x");
	sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)r8);
	uart_put_blocking(UART1, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, true);

	strcpy(watchdog_str, "\nr9 : 0x");
	sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)r9);
	uart_put_blocking(UART1, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, true);

	strcpy(watchdog_str, "\nr10: 0x");
	sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)r10);
	uart_put_blocking(UART1, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, true);

	strcpy(watchdog_str, "\nr11: 0x");
	sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)r11);
	uart_put_blocking(UART1, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, true);

	strcpy(watchdog_str, "\nr12: 0x");
	sprintf(&watchdog_str[WATCHDOG_MSG1_PREFIX], "%08x", (unsigned int)r12);
	uart_put_blocking(UART1, watchdog_str, WATCHDOG_MSG1_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, true);

	strcpy(watchdog_str, "\nr13(SP): 0x"); // r13 = SP
	sprintf(&watchdog_str[WATCHDOG_MSG2_PREFIX], "%08x", (unsigned int)r13);
	uart_put_blocking(UART1, watchdog_str, WATCHDOG_MSG2_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, true);

	strcpy(watchdog_str, "\nr14(LR): 0x"); // r14 = LR
	return_addr = (void*)sp[6]; // Get original LR by getting SP[6], current LR is incorrect (more info within NMI_Handler)
	sprintf(&watchdog_str[WATCHDOG_MSG2_PREFIX], "%08x", (uint32_t)return_addr);
	uart_put_blocking(UART1, watchdog_str, WATCHDOG_MSG2_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, true);

	strcpy(watchdog_str, "\nr15(PC): 0x"); // r15 = PC
	sprintf(&watchdog_str[WATCHDOG_MSG2_PREFIX], "%08x", (unsigned int)r15);
	uart_put_blocking(UART1, watchdog_str, WATCHDOG_MSG2_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, true);

	// Global Register (0x58130000)

#if CONFIG_MODULE_AON_ENABLED
	aon_por_get_reset_cause(&temp_reg);
	strcpy(watchdog_str, "\nPOR_REGISTERS_POR_cause_events: 0x");
#endif

	sprintf(&watchdog_str[WATCHDOG_MSG3_PREFIX], "%08x", temp_reg);
	uart_put_blocking(UART1, watchdog_str, WATCHDOG_MSG3_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, true);
	
	strcpy(watchdog_str, "\nEnd of watchdog_hook\n");
	uart_put_blocking(UART1, watchdog_str, WATCHDOG_FOOTER_LENGTH*sizeof(char), WATCHDOG_UART_TX_TIMEOUT, true);
#endif // CONFIG_MODULE_UART_1_ENABLED

	while(1)
	{
		// Ensure that the watchdog reset happens here since we won't attempt recovery, only debug.
		// Otherwise, we will enter NMI again and again endlessly until reset
	}
}

//******************************************************************************
//****************************** API functions *********************************
//******************************************************************************

int32_t watchdog_start(uint32_t timeout_seconds)
{
	int32_t rc = ARM_DRIVER_OK;
	uint32_t timeout_ticks;
	uint32_t max_seconds;
	uint32_t clk_freq;
	uint32_t temp_reg;

	if (watchdog_status == WATCHDOG_RUNNING)	// Verify watchdog timer is idle
		return WATCHDOG_ERROR_BUSY; 
	
	rc = clk_get_rate(CPU_CNT_CLK, &clk_freq);	// Get current clock rate
	if (rc != ARM_DRIVER_OK)
		return WATCHDOG_ERROR_CLK;
	
	max_seconds = MAX_DELAY_SECONDS(clk_freq); // Calculate max timeout in seconds according to the clock source

	if ((timeout_seconds < WATCHDOG_MIN_SECONDS) || (timeout_seconds > max_seconds))	// Verify timeout is valid
		return WATCHDOG_ERROR_INVALID_TIMEOUT;

	timeout_ticks = SECONDS_TO_TICKS(timeout_seconds, clk_freq);	// Convert timeout from seconds to clock ticks

	watchdog_init_syscounter();	// Initialize the System Counter if it hasn't been already
	
	// enable watchdog reset
#if CONFIG_MODULE_AON_ENABLED
	aon_por_get_reset_events(&temp_reg);
	aon_por_set_reset_events(temp_reg | AON_POR_RST_EVENT_M55_WATCHDOG_MASK);
#endif

	hw_reg_write(WATCHDOG_CTRL_REG_ADDR_BY_BASE(WATCHDOG_CTRL_BASE_ADDRESS, WOR), timeout_ticks);	// Set timeout value

	HW_REG_FIELD_WRITE(WATCHDOG_CTRL_BASE_ADDRESS, WATCHDOG_CTRL_WCS, Enable, 1)	// Enable & Start the watchdog timer

	watchdog_status = WATCHDOG_RUNNING;

	/*	Notes for B0:
		Secure System Watchdog:
			* First timeout (INT0)		- Triggers NonMaskableInt_IRQn (which cannot be enabled/disabled 
										  so there is no need for NVIC_ClearPendingIRQ() or NVIC_EnableIRQ())
			* Second timeout (INT1)		- Triggers immediate reset and masked using the global register @ 0x58130610
		Non Secure System Watchdog:
			* First timeout (INT0)		- Triggers NONSEC_WATCHDOG_IRQn
			* Seconds timeout (INT1)	- Triggers NONSEC_WATCHDOG_RESET_REQ_IRQn
	*/

	return rc;
}

int32_t watchdog_stop(void)
{
	int32_t rc = ARM_DRIVER_OK;
	uint32_t temp_reg;

	if (watchdog_status == WATCHDOG_IDLE)	// Verify watchdog timer is running
		return WATCHDOG_ERROR_NOT_RUNNING; 

	HW_REG_FIELD_WRITE(WATCHDOG_CTRL_BASE_ADDRESS, WATCHDOG_CTRL_WCS, Enable, 0)	// Disable & Stop the watchdog timer

	// disable watchdog reset
#if CONFIG_MODULE_AON_ENABLED
	aon_por_get_reset_events(&temp_reg);
	aon_por_set_reset_events(temp_reg & ~AON_POR_RST_EVENT_M55_WATCHDOG_MASK);
#endif

	watchdog_status = WATCHDOG_IDLE;

	return rc;
}

int32_t watchdog_get_status(en_watchdog_status* p_watchdog_status)
{
	*p_watchdog_status = watchdog_status;
	return ARM_DRIVER_OK;
}

int32_t watchdog_refresh(void)
{
	if (watchdog_status == WATCHDOG_IDLE)	// Verify watchdog timer is running
		return WATCHDOG_ERROR_NOT_RUNNING; 
	
	hw_reg_write(WATCHDOG_REF_REG_ADDR_BY_BASE(WATCHDOG_REF_BASE_ADDRESS, WRR), 1);	// Refresh watchdog by writing any value to this register

	return ARM_DRIVER_OK;
}
