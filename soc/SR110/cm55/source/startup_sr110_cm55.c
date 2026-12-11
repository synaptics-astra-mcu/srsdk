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

#include <stdint.h>
#if DISABLE_SCATTER_LOADING
	#include <string.h>
#endif
#include "syna_device.h"
#include "dmem.h"

/*----------------------------------------------------------------------------
  Exception / Interrupt Handler Function Prototype
 *----------------------------------------------------------------------------*/
typedef void( *pFunc )( void );

/*----------------------------------------------------------------------------
 Enables initialization after __rt_lib_init
 *----------------------------------------------------------------------------*/
void _platform_post_lib_init(void)
{
	//dmem_init();
}

/*----------------------------------------------------------------------------
 Enables initialization after stack initialization
 *----------------------------------------------------------------------------*/
void _platform_post_stackheap_init(void)
{
#if CONFIG_INFRA_DMEM_ENABLED
	dmem_init();
#endif
}

#if defined(__GNUC__) && !defined(__CC_ARM)
	void (*pre_init_function)(void) __attribute__((section(".preinit_array"))) = _platform_post_stackheap_init;
#endif

#if defined(__clang__)  && !defined(__ARMCC_VERSION) && !defined(__set_MSPLIM)
	__attribute__((always_inline))
	static inline void __set_MSPLIM(uint32_t topOfMainStackLimit) {
		__asm volatile ("msr msplim, %0" : : "r" (topOfMainStackLimit) : );
	}
#endif
/*----------------------------------------------------------------------------
  External References
 *----------------------------------------------------------------------------*/
extern uint32_t __INITIAL_SP;
extern uint32_t __STACK_LIMIT;

#if DISABLE_SCATTER_LOADING
	extern uint32_t	Image$$ER_DATA_ZI$$Base;		 // start of ZI section address
	extern uint32_t	Image$$DATA_ZI_WATERMARK$$Limit; // limiter address just after ZI section
#endif

extern void __PROGRAM_START(void) __NO_RETURN;

/*----------------------------------------------------------------------------
  Internal References
 *----------------------------------------------------------------------------*/
void Reset_Handler  (void) __NO_RETURN;

/*----------------------------------------------------------------------------
  Exception / Interrupt Handler
 *----------------------------------------------------------------------------*/
#define ISR_CODE      __attribute__( ( section( "isr_code" ) ) )

#define DEFAULT_IRQ_HANDLER(handler_name)					\
	ISR_CODE void __WEAK __NO_RETURN handler_name(void);	\
	void handler_name(void)									\
	{														\
		while(1);											\
	}

/* Exceptions */
DEFAULT_IRQ_HANDLER(NMI_Handler)
DEFAULT_IRQ_HANDLER(HardFault_Handler)
DEFAULT_IRQ_HANDLER(MemManage_Handler)
DEFAULT_IRQ_HANDLER(BusFault_Handler)
DEFAULT_IRQ_HANDLER(UsageFault_Handler)
DEFAULT_IRQ_HANDLER(SecureFault_Handler)
DEFAULT_IRQ_HANDLER(SVC_Handler)
DEFAULT_IRQ_HANDLER(DebugMon_Handler)
DEFAULT_IRQ_HANDLER(PendSV_Handler)
DEFAULT_IRQ_HANDLER(SysTick_Handler)

DEFAULT_IRQ_HANDLER(NONSEC_WATCHDOG_RESET_Handler)
DEFAULT_IRQ_HANDLER(NONSEC_WATCHDOG_Handler)
DEFAULT_IRQ_HANDLER(SLOWCLK_Timer_Handler)
DEFAULT_IRQ_HANDLER(TIMER0_Handler)
DEFAULT_IRQ_HANDLER(TIMER1_Handler)
DEFAULT_IRQ_HANDLER(TIMER2_Handler)
DEFAULT_IRQ_HANDLER(MPC_Handler)
DEFAULT_IRQ_HANDLER(PPC_Handler)
DEFAULT_IRQ_HANDLER(MSC_Handler)
DEFAULT_IRQ_HANDLER(BRIDGE_ERROR_Handler)
DEFAULT_IRQ_HANDLER(MGMT_PPU_Handler)
DEFAULT_IRQ_HANDLER(SYS_PPU_Handler)
DEFAULT_IRQ_HANDLER(CPU0_PPU_Handler)
DEFAULT_IRQ_HANDLER(DEBUG_PPU_Handler)
DEFAULT_IRQ_HANDLER(TIMER3_Handler)
DEFAULT_IRQ_HANDLER(CTI_REQ0_IRQHandler)
DEFAULT_IRQ_HANDLER(CTI_REQ1_IRQHandler)

DEFAULT_IRQ_HANDLER(System_Counter_Handler)
DEFAULT_IRQ_HANDLER(DMA0_Channel0_Handler)
DEFAULT_IRQ_HANDLER(DMA0_Channel1_Handler)
DEFAULT_IRQ_HANDLER(DMA0_Channel2_Handler)
DEFAULT_IRQ_HANDLER(DMA0_Channel3_Handler)
DEFAULT_IRQ_HANDLER(DMA0_Channel4_Handler)
DEFAULT_IRQ_HANDLER(DMA0_Channel5_Handler)
DEFAULT_IRQ_HANDLER(DMA0_Channel6_Handler)
DEFAULT_IRQ_HANDLER(DMA0_Channel7_Handler)
DEFAULT_IRQ_HANDLER(DMA0_Combined_NoSec_Handler)
DEFAULT_IRQ_HANDLER(DMA0_Combined_Sec_Handler)
DEFAULT_IRQ_HANDLER(DMA0_Sec_Viol_Err_Handler)

DEFAULT_IRQ_HANDLER(DMA1_Channel0_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel1_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel2_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel3_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel4_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel5_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel6_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel7_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Combined_NoSec_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Combined_Sec_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Sec_Viol_Err_Handler)

DEFAULT_IRQ_HANDLER(ETHOS_U55_Handler)
DEFAULT_IRQ_HANDLER(IMAGE_PROC_DHUB0_Handler)
DEFAULT_IRQ_HANDLER(IMAGE_PROC_DHUB1_Handler)
DEFAULT_IRQ_HANDLER(IMAGE_PROC_DHUB2_Handler)
DEFAULT_IRQ_HANDLER(PERIF_USB_Handler)
DEFAULT_IRQ_HANDLER(PERIF_XSPI_Handler)
DEFAULT_IRQ_HANDLER(PERIF_GPIO0_Handler)
DEFAULT_IRQ_HANDLER(PERIF_GPIO1_Handler)
DEFAULT_IRQ_HANDLER(PERIF_I2C0_Handler)
DEFAULT_IRQ_HANDLER(PERIF_I2C1_Handler)
DEFAULT_IRQ_HANDLER(PERIF_I2C2_Handler)
DEFAULT_IRQ_HANDLER(PERIF_SSI_SPIM_Handler)
DEFAULT_IRQ_HANDLER(PERIF_SSI_SPIS_Handler)
DEFAULT_IRQ_HANDLER(PERIF_UART0_Handler)
DEFAULT_IRQ_HANDLER(PERIF_UART1_Handler)
DEFAULT_IRQ_HANDLER(LPP_UART2_Handler)
DEFAULT_IRQ_HANDLER(IPC_M4_TRIGGER_0_Handler)		
DEFAULT_IRQ_HANDLER(IPC_M4_TRIGGER_1_Handler)
DEFAULT_IRQ_HANDLER(IPC_M4_TRIGGER_2_Handler)
DEFAULT_IRQ_HANDLER(IPC_M4_TRIGGER_3_Handler)
DEFAULT_IRQ_HANDLER(IPC_M4_TRIGGER_4_Handler)
DEFAULT_IRQ_HANDLER(IPC_M4_TRIGGER_5_Handler)
DEFAULT_IRQ_HANDLER(IPC_M4_TRIGGER_6_Handler)
DEFAULT_IRQ_HANDLER(IPC_M4_TRIGGER_7_Handler)
DEFAULT_IRQ_HANDLER(IPC_LX7_TRIGGER_0_Handler)
DEFAULT_IRQ_HANDLER(IPC_LX7_TRIGGER_1_Handler)
DEFAULT_IRQ_HANDLER(IPC_LX7_TRIGGER_2_Handler)
DEFAULT_IRQ_HANDLER(IPC_LX7_TRIGGER_3_Handler)
DEFAULT_IRQ_HANDLER(IPC_LX7_TRIGGER_4_Handler)
DEFAULT_IRQ_HANDLER(IPC_LX7_TRIGGER_5_Handler)
DEFAULT_IRQ_HANDLER(IPC_LX7_TRIGGER_6_Handler)
DEFAULT_IRQ_HANDLER(IPC_LX7_TRIGGER_7_Handler)
DEFAULT_IRQ_HANDLER(PERIF_I3C0_Handler)
DEFAULT_IRQ_HANDLER(PERIF_I3C1_Handler)
DEFAULT_IRQ_HANDLER(PERIF_SDIO0_Handler)
DEFAULT_IRQ_HANDLER(PERIF_SDIO1_Handler)
DEFAULT_IRQ_HANDLER(OTP_Handler)
DEFAULT_IRQ_HANDLER(PERIF_I2S_Handler)
DEFAULT_IRQ_HANDLER(LPSENSE_frm_prcssing_done_Handler)
DEFAULT_IRQ_HANDLER(LPSENSE_fmin1_frm_stored_Handler)
DEFAULT_IRQ_HANDLER(LPSENSE_amin_threshold_ind_Handler)
DEFAULT_IRQ_HANDLER(LPSENSE_amin_block_rdy_Handler)
DEFAULT_IRQ_HANDLER(LPSENSE_imag_chng_dtct_Handler)
DEFAULT_IRQ_HANDLER(LPSENSE_voice_activity_Handler)
DEFAULT_IRQ_HANDLER(LPSENSE_csi_Handler)
DEFAULT_IRQ_HANDLER(LPSENSE_c0_Handler)


/*----------------------------------------------------------------------------
  Exception / Interrupt Vector table
 *----------------------------------------------------------------------------*/

#if defined ( __GNUC__ )
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
#endif

const pFunc __VECTOR_TABLE[128] __VECTOR_TABLE_ATTRIBUTE =
{
	(pFunc)(&__INITIAL_SP),           /*      Initial Stack Pointer */
	Reset_Handler,                    /*      Reset Handler */
	NMI_Handler,                      /* -14: NMI Handler */
	HardFault_Handler,                /* -13: Hard Fault Handler */
	MemManage_Handler,                /* -12: MPU Fault Handler */
	BusFault_Handler,                 /* -11: Bus Fault Handler */
	UsageFault_Handler,               /* -10: Usage Fault Handler */
	SecureFault_Handler,              /*  -9: Secure Fault Handler */
	0,                                /*      Reserved */
	0,                                /*      Reserved */
	0,                                /*      Reserved */
	SVC_Handler,                      /*  -5: SVCall Handler */
	DebugMon_Handler,                 /*  -4: Debug Monitor Handler */
	0,                                /*      Reserved */
	PendSV_Handler,                   /*  -2: PendSV Handler */
	SysTick_Handler,                  /*  -1: SysTick Handler */

	NONSEC_WATCHDOG_RESET_Handler,    /*   0: Non-Secure Watchdog Reset Handler */
	NONSEC_WATCHDOG_Handler,          /*   1: Non-Secure Watchdog Handler */
	SLOWCLK_Timer_Handler,            /*   2: SLOWCLK Timer Handler */
	TIMER0_Handler,                   /*   3: TIMER 0 Handler */
	TIMER1_Handler,                   /*   4: TIMER 1 Handler */
	TIMER2_Handler,                   /*   5: TIMER 2 Handler */
	0,                                /*   6: Reserved */
	0,                                /*   7: Reserved */
	0,                                /*   8: Reserved */
	MPC_Handler,                      /*   9: MPC Combined (Secure) Handler */
	PPC_Handler,                      /*  10: PPC Combined (Secure) Handler */
	MSC_Handler,                      /*  11: MSC Combined (Secure) Handler */
	BRIDGE_ERROR_Handler,             /*  12: Bridge Error (Secure) Handler */
	0,                                /*  13: Reserved */
	MGMT_PPU_Handler,                 /*  14: MGMT PPU Handler */
	SYS_PPU_Handler,                  /*  15: SYS PPU Handler */
	CPU0_PPU_Handler,                 /*  16: CPU0 PPU Handler */
	0,                                /*  17: Reserved */
	0,                                /*  18: Reserved */
	0,                                /*  19: Reserved */
	0,                                /*  20: Reserved */
	0,                                /*  21: Reserved */
	0,                                /*  22: Reserved */
	0,                                /*  23: Reserved */
	0,                                /*  24: Reserved */
	0,                                /*  25: Reserved */
	DEBUG_PPU_Handler,                /*  26: DEBUG PPU Handler */
	TIMER3_Handler,                   /*  27: TIMER 3 Handler */
	CTI_REQ0_IRQHandler,              /*  28: CTI request 0 IRQ Handler */
	CTI_REQ1_IRQHandler,              /*  29: CTI request 1 IRQ Handler */
	0,                                /*  30: Reserved */
	0,                                /*  31: Reserved */

	/* External interrupts */
	System_Counter_Handler,           /*  32: System  counter Handler */
	DMA0_Channel0_Handler,            /*  33: DMA0 channel 0 Handler */
	DMA0_Channel1_Handler,            /*  34: DMA0 channel 1 Handler */
	DMA0_Channel2_Handler,            /*  35: DMA0 channel 2 Handler */
	DMA0_Channel3_Handler,            /*  36: DMA0 channel 3 Handler */
	DMA0_Channel4_Handler,            /*  37: DMA0 channel 4 Handler */
	DMA0_Channel5_Handler,            /*  38: DMA0 channel 5 Handler */
	DMA0_Channel6_Handler,            /*  39: DMA0 channel 6 Handler */
	DMA0_Channel7_Handler,            /*  40: DMA0 channel 7 Handler */
	DMA0_Combined_NoSec_Handler,      /*  41: DMA00 Combined NS Handler */
	DMA0_Combined_Sec_Handler,        /*  42: DMA00 Combined Handler */
	DMA0_Sec_Viol_Err_Handler,        /*  43: DMA00 secure violation error Handler */
	ETHOS_U55_Handler,                /*  44: Ethos-U55 Handler */
	IMAGE_PROC_DHUB0_Handler,         /*  45: Image Proc DHUB 0 Handler */
	IMAGE_PROC_DHUB1_Handler,         /*  46: Image Proc DHUB 1 Handler */
	IMAGE_PROC_DHUB2_Handler,         /*  47: Image Proc DHUB 2 Handler */
	PERIF_USB_Handler,                /*  48: USB Handler */
	PERIF_XSPI_Handler,               /*  49: XSPI Handler */
	PERIF_GPIO0_Handler,              /*  50: GPIO0 Handler */
	PERIF_GPIO1_Handler,              /*  51: GPIO1 Handler */
	PERIF_I2C0_Handler,               /*  52: I2C 0 Master Handler */
	PERIF_I2C1_Handler,               /*  53: I2C 1 Master Handler */
	PERIF_I2C2_Handler,               /*  54: I2C Slave Handler */
	PERIF_SSI_SPIM_Handler,           /*  55: SPI Master Handler */
	PERIF_SSI_SPIS_Handler,           /*  56: SPI Slave Handler */
	PERIF_UART0_Handler,              /*  57: UART 0 Handler */
	PERIF_UART1_Handler,              /*  58: UART 1 Handler */
	PERIF_I3C0_Handler,               /*  59: I3C 0 Handler */
	PERIF_I3C1_Handler,               /*  60: I3C 1 Handler */
	PERIF_SDIO0_Handler,              /*  61: SDIO 0 Handler */
	PERIF_SDIO1_Handler,              /*  62: SDIO 1 Handler */
	OTP_Handler,                      /*  63: OTP Handler */
	0,								  /*  64: Reserved */
	PERIF_I2S_Handler,                /*  65: I2S Handler */

	DMA1_Channel0_Handler,            /*  66: DMA0 channel 0 Handler */
	DMA1_Channel1_Handler,            /*  67: DMA0 channel 1 Handler */
	DMA1_Channel2_Handler,            /*  68: DMA0 channel 2 Handler */
	DMA1_Channel3_Handler,            /*  69: DMA0 channel 3 Handler */
	DMA1_Channel4_Handler,            /*  70: DMA0 channel 4 Handler */
	DMA1_Channel5_Handler,            /*  71: DMA0 channel 5 Handler */
	DMA1_Channel6_Handler,            /*  72: DMA0 channel 6 Handler */
	DMA1_Channel7_Handler,            /*  73: DMA0 channel 7 Handler */
	DMA1_Combined_NoSec_Handler,      /*  74: DMA00 Combined NS Handler */
	DMA1_Combined_Sec_Handler,        /*  75 :DMA00 Combined Handler */
	DMA1_Sec_Viol_Err_Handler,        /*  76: DMA00 secure violation error Handler */

	0,								  /*  77: Reserved */
	0,								  /*  78: Reserved */
	0,								  /*  79: Reserved */
	0,								  /*  80: Reserved */
	LPP_UART2_Handler,				  /*  81: UART LP Interrupt */
	0,								  /*  82: Reserved */
	0,								  /*  83: Reserved */
	0,								  /*  84: Reserved */
	0,								  /*  85: Reserved */
	IPC_M4_TRIGGER_0_Handler,		  /*  86: Trigger : from M4 event 0 -  Regular event*/
	IPC_M4_TRIGGER_1_Handler,		  /*  87: Trigger : from M4 event 1 -  Regular event */
	IPC_M4_TRIGGER_2_Handler,		  /*  88: Trigger : from M4 event 2 -  Regular event */
	IPC_M4_TRIGGER_3_Handler,		  /*  89: Trigger : from M4 event 3 -  Regular event */
	IPC_M4_TRIGGER_4_Handler,		  /*  90: Trigger : from M4 event 4 -  Error event */
	IPC_M4_TRIGGER_5_Handler,		  /*  91: Trigger : from M4 event 5 -  Error  event */
	IPC_M4_TRIGGER_6_Handler,		  /*  92: Trigger : from M4 event 6 -  Error  event */
	IPC_M4_TRIGGER_7_Handler,		  /*  93: Trigger : from M4 event 7 -  Error  event */
	IPC_LX7_TRIGGER_0_Handler,		  /*  94: Trigger : from M4 event 8 -  Regular event */
	IPC_LX7_TRIGGER_1_Handler,		  /*  95: Trigger : from M4 event 9 -  Regular event */
	IPC_LX7_TRIGGER_2_Handler,	      /*  96: Trigger : from M4 event 10 - Regular event */
	IPC_LX7_TRIGGER_3_Handler,	      /*  97: Trigger : from M4 event 11 - Regular event */
	IPC_LX7_TRIGGER_4_Handler,	      /*  98: Trigger : from M4 event 12 - Error event */
	IPC_LX7_TRIGGER_5_Handler,		  /*  99: Trigger : from M4 event 13 - Error  event */
	IPC_LX7_TRIGGER_6_Handler,		  /* 100: Trigger : from M4 event 14 - Error  event */
	IPC_LX7_TRIGGER_7_Handler,		  /* 101: Trigger : from M4 event 15 - Error  event */

	LPSENSE_frm_prcssing_done_Handler,/* 102: Reserved */
	LPSENSE_fmin1_frm_stored_Handler, /* 103: Reserved */
	LPSENSE_amin_threshold_ind_Handler, /* 104: Reserved */
	LPSENSE_amin_block_rdy_Handler,	  /* 105: Reserved */
	LPSENSE_imag_chng_dtct_Handler,	  /* 106: Reserved */
	LPSENSE_voice_activity_Handler,	  /* 107: Reserved */
	LPSENSE_csi_Handler,			  /* 108: Reserved */
	LPSENSE_c0_Handler,				  /* 109: Reserved */

};


#if defined ( __GNUC__ )
#pragma GCC diagnostic pop
#endif

/*----------------------------------------------------------------------------
  Reset Handler called on controller reset
 *----------------------------------------------------------------------------*/
void Reset_Handler(void)
{
	__set_MSP((uint32_t)(&__INITIAL_SP)); 	   /* Set Stack Pointer */
	__set_MSPLIM((uint32_t)(&__STACK_LIMIT));  /* Set Stack Limit */

#if DISABLE_SCATTER_LOADING
	uint32_t zi_section_len;
	uint32_t *start_address =  &(Image$$ER_DATA_ZI$$Base);
	uint32_t *limit_address =  &(Image$$DATA_ZI_WATERMARK$$Limit);

	// clear ZI section, zi_section_len in uint32_t
	zi_section_len = limit_address - start_address;
	memset(start_address, 0x0, zi_section_len << 2);
#endif

	SystemInit();                              /* CMSIS System Initialization */
  __PROGRAM_START();                           /* Enter PreMain (C library entry point) */
}

#if defined(__clang__)  && !defined(__ARMCC_VERSION)
/*----------------------------------------------------------------------------
  _start function for LLVM/Clang with -nostdlib
  This function is called by __cmsis_start after proper initialization
 *----------------------------------------------------------------------------*/
extern int main(void);
extern void exit(int status) __NO_RETURN;

void _start(void) __NO_RETURN;
void _start(void)
{
	int result = main();
	exit(result);
}

/*----------------------------------------------------------------------------
  exit function for -nostdlib compatibility
 *----------------------------------------------------------------------------*/
void exit(int status)
{
	(void)status;
	while(1) {
		__asm volatile("wfi");
	}
}
#endif

