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

#include "syna_device.h"
#include "string.h"
#include "utils.h"

/*----------------------------------------------------------------------------
  Exception / Interrupt Handler Function Prototype
 *----------------------------------------------------------------------------*/
typedef void( *pFunc )( void );

/*----------------------------------------------------------------------------
  External References

 *----------------------------------------------------------------------------*/
extern uint32_t __INITIAL_SP;
extern uint32_t __STACK_LIMIT;
extern void __PROGRAM_START(void) __NO_RETURN;

/*----------------------------------------------------------------------------
  Internal References
 *----------------------------------------------------------------------------*/
void Reset_Handler  (void) __NO_RETURN;

/*----------------------------------------------------------------------------
  Exception / Interrupt Handler
 *----------------------------------------------------------------------------*/
#define ISR_CODE      __attribute__( ( section( "isr_code" ) ) )

#define DEFAULT_IRQ_HANDLER(handler_name)                    \
    ISR_CODE void __WEAK __NO_RETURN handler_name(void);    \
    void handler_name(void)                                    \
    {                                                        \
        while(1);                                            \
    }

/* Exceptions */
DEFAULT_IRQ_HANDLER(HardFault_Handler)
DEFAULT_IRQ_HANDLER(NMI_Handler)
DEFAULT_IRQ_HANDLER(MemManage_Handler)
DEFAULT_IRQ_HANDLER(BusFault_Handler)
DEFAULT_IRQ_HANDLER(UsageFault_Handler)
DEFAULT_IRQ_HANDLER(SecureFault_Handler)
DEFAULT_IRQ_HANDLER(SVC_Handler)
DEFAULT_IRQ_HANDLER(DebugMon_Handler)
DEFAULT_IRQ_HANDLER(PendSV_Handler)
DEFAULT_IRQ_HANDLER(SysTick_Handler)

DEFAULT_IRQ_HANDLER(SLOWCLK_Timer_Handler)
DEFAULT_IRQ_HANDLER(TIMER0_Handler)
DEFAULT_IRQ_HANDLER(TIMER1_Handler)
DEFAULT_IRQ_HANDLER(TIMER2_Handler)
DEFAULT_IRQ_HANDLER(TIMER3_Handler)
DEFAULT_IRQ_HANDLER(TIMER4_Handler)
DEFAULT_IRQ_HANDLER(WATCHDOG0_Handler)
DEFAULT_IRQ_HANDLER(WATCHDOG0_Rst_Handler)
DEFAULT_IRQ_HANDLER(WATCHDOG1_Handler)
DEFAULT_IRQ_HANDLER(WATCHDOG1_Rst_Handler)
DEFAULT_IRQ_HANDLER(WATCHDOG2_Handler)
DEFAULT_IRQ_HANDLER(WATCHDOG2_Rst_Handler)
DEFAULT_IRQ_HANDLER(PERIF_XSPI_Handler)
DEFAULT_IRQ_HANDLER(PERIF_UART0_Handler)
DEFAULT_IRQ_HANDLER(PERIF_UART1_Handler)
DEFAULT_IRQ_HANDLER(DMA0_Channel0_Handler)
DEFAULT_IRQ_HANDLER(DMA0_Channel1_Handler)
DEFAULT_IRQ_HANDLER(DMA0_Combined_NoSec_Handler)
DEFAULT_IRQ_HANDLER(DMA0_Combined_Sec_Handler)
DEFAULT_IRQ_HANDLER(DMA0_Sec_Viol_Err_Handler)
DEFAULT_IRQ_HANDLER(PERIF_EMMC_Handler)
DEFAULT_IRQ_HANDLER(PERIF_USB_Handler)
/*----------------------------------------------------------------------------
  Exception / Interrupt Vector table
 *----------------------------------------------------------------------------*/

#if defined ( __GNUC__ )
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
#endif

const pFunc __VECTOR_TABLE[] __VECTOR_TABLE_ATTRIBUTE =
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

    0,                                /*   0: Reserved */
    0,                                /*   1: Reserved */
    0,                                /*   2: Reserved */
    0,                                /*   3: Reserved */
    0,                                /*   4: Reserved */
    0,                                /*   5: Reserved */
    SLOWCLK_Timer_Handler,            /*   6: CMSDK Slow clock timer */
    0,                                 /*   7: Reserved */
    0,                                 /*   8: Reserved */
    0,                                  /*   9: Reserved */
    0,                                 /*  10: Reserved */
    0,                                /*  11: Reserved */
    0,                                /*  12: Reserved */
    0,                                /*  13: Reserved */
    0,                                /*  14: Reserved */
    0,                                /*  15: Reserved */
    DMA0_Channel0_Handler,            /*  16: DMA0 channel 0 Handler */
    DMA0_Channel1_Handler,            /*  17: DMA0 channel 1 Handler */
    DMA0_Combined_NoSec_Handler,      /*  18: DMA0 Combined NS Handler */
    DMA0_Combined_Sec_Handler,        /*  19: DMA0 Combined Handler */
    DMA0_Sec_Viol_Err_Handler,        /*  20: DMA0 secure violation error Handler */
    0,                                /*  21: Reserved */
    TIMER0_Handler,                   /*  22: TIMER 0 Handler */
    TIMER1_Handler,                   /*  23: TIMER 1 Handler */
    TIMER2_Handler,                   /*  24: TIMER 2 Handler */
    TIMER3_Handler,                   /*  25: TIMER 3 Handler */
    TIMER4_Handler,                   /*  26: TIMER 4 Handler */
    WATCHDOG0_Handler,                /*  27: WatchDog 0 Handler */
    WATCHDOG0_Rst_Handler,            /*  28: WatchDog 0 reset Handler*/
    WATCHDOG1_Handler,                /*  29: WatchDog 1 Handler */
    WATCHDOG1_Rst_Handler,            /*  30: WatchDog 1 reset Handler*/
    WATCHDOG2_Handler,                /*  31: WatchDog 2 Handler */
    WATCHDOG2_Rst_Handler,            /*  32: WatchDog 2 reset Handler*/
    0,                                /*  33: DMA1 channel 0 Handler */
    0,                                /*  34: DMA1 channel 1 Handler */
    0,                                /*  35: DMA1 channel 2 Handler */
    0,                                /*  36: DMA1 channel 3 Handler */
    0,                                /*  37: DMA1 channel 4 Handler */
    0,                                /*  38: DMA1 channel 5 Handler */
    0,                                /*  39: DMA1 channel 6 Handler */
    0,                                /*  40: DMA1 channel 7 Handler */
    0,                                /*  41: DMA1 channel 8 Handler */
    0,                                /*  42: DMA1 channel 9 Handler */
    0,                                /*  43: DMA1 channel 10 Handler */
    0,                                /*  44: DMA1 channel 11 Handler */
    0,                                /*  45: DMA1 channel 12 Handler */
    0,                                /*  46: DMA1 channel 13 Handler */
    0,                                /*  47: DMA1 channel 14 Handler */
    0,                                /*  48: DMA1 channel 15 Handler */
    0,                                /*  49: DMA1 channel 16 Handler */
    0,                                /*  50: DMA1 channel 17 Handler */
    0,                                /*  51: DMA1 channel 18 Handler */
    0,                                /*  52: DMA1 channel 19 Handler */
    0,                                /*  53: DMA1 channel 20 Handler */
    0,                                /*  54: DMA1 channel 21 Handler */
    0,                                /*  55: DMA1 channel 22 Handler */
    0,                                /*  56: DMA1 channel 23 Handler */
    0,                                /*  57: DMA1 channel 24 Handler */
    0,                                /*  58: DMA1 channel 25 Handler */
    0,                                /*  59: DMA1 channel 26 Handler */
    0,                                /*  60: DMA1 channel 27 Handler */
    0,                                /*  61: DMA1 channel 28 Handler */
    0,                                /*  62: DMA1 channel 29 Handler */
    0,                                /*  63: DMA1 channel 30 Handler */
    0,                                /*  64: DMA1 channel 31 Handler */
    0,                                /*  65: DMA1 Combined NS Handler */
    0,                                /*  66: DMA1 Combined Handler */
    0,                                /*  67: DMA1 secure violation error Handler */
    0,                                /*  68: Reserved */
    0,                                /*  69: Reserved */
    0,                                /*  70: Reserved */
    0,                                /*  71: Reserved */
    0,                                /*  72: Reserved */
    0,                                /*  73: Reserved */
    0,                                /*  74: Reserved */
    0,                                /*  75: Reserved */
    0,                                /*  76: Reserved */
    0,                                /*  77: Reserved */
    0,                                /*  78: Reserved */
    0,                                /*  79: Reserved */
    0,                                /*  80: Reserved */
    0,                                /*  81: Reserved */
    0,                                /*  82: Reserved */
    0,                                /*  83: Reserved */
    0,                                /*  84: Reserved */
    0,                                /*  85: UART 0 Handler */
    0,                                /*  86: UART 1 Handler */
    0,                                /*  87: Reserved */
    0,                                /*  88: Reserved */
    0,                                /*  89: Reserved */
    0,                                /*  90: Reserved */
    0,                                /*  91: Reserved */
    0,                                /*  92: Reserved */
    0,                                /*  93: Reserved */
    0,                                /*  94: Reserved */
    0,                                /*  95: Reserved */
    0,                                /*  96: Reserved */
    0,                                /*  97: Reserved */
    0,                                /*  98: Reserved */
    0,                                /*  99: XSPI Handler */
    0,                                /* 100: Reserved */
    0,                                /* 101: Reserved */
    0,                                /* 102: Reserved */
    0,                                /* 103: Reserved */
    0,                                /* 104: Reserved */
    0,                                /* 105: Reserved */
    0,                                /* 106: Reserved */
    0,                                /* 107: Reserved */
    0,                                /* 108: Reserved */
    0,                                /* 109: Reserved */
    0,                                /* 110: Reserved */
    0,                                /* 111: Reserved */
    0,                                /* 112: Reserved */
    0,                                /* 113: Reserved */
    0,                                /* 114: Reserved */
    0,                                /* 115: Reserved */
    0,                                /* 116: Reserved */
    0,                                /* 117: Reserved */
    0,                                /* 118: Reserved */
    0,                                /* 119: Reserved */
    0,                                /* 120: Reserved */
    0,                                /* 121: Reserved */
    0,                                /* 122: Reserved */
    0,                                /* 123: Reserved */
    0,                                /* 124: Reserved */
    0,                                /* 125: Reserved */
    0,                                /* 126: Reserved */
    0,                                /* 127: Reserved */
    0,                                /* 128: Reserved */
    0,                                /* 129: Reserved */
    0,                                /* 130: Reserved */
    0,                                /* 131: Reserved */
    0,                                /* 132: Reserved */
    0,                                /* 133: Reserved */
    0,                                /* 134: Reserved */
    0,                                /* 135: Reserved */
    0,                                /* 136: Reserved */
    0,                                /* 137: Reserved */
    0,                                /* 138: Reserved */
    0,                                /* 139: Reserved */
    0,                                /* 140: Reserved */
    0,                                /* 141: Reserved */
    0,                                /* 142: Reserved */
    0,                                /* 143: Reserved */
    0,                                /* 144: Reserved */
    0,                                /* 145: Reserved */
    0,                                /* 146: Reserved */
    0,                                /* 147: Reserved */
    0,                                /* 148: Reserved */
    0,                                /* 149: Reserved */
    0,                                /* 150: Reserved */
    0,                                /* 151: Reserved */
    0,                                /* 152: Reserved */
    0,                                /* 153: Reserved */
    0,                                /* 154: Reserved */
    0,                                /* 155: Reserved */
    0,                                /* 156: Reserved */
    0,                                /* 157: Reserved */
    0,                                /* 158: Reserved */
    0,                                /* 159: Reserved */
    0,                                /* 160: Reserved */
    0,                                /* 161: Reserved */
    0,                                /* 162: Reserved */
    0,                                /* 163: USB_Handler */
    PERIF_USB_Handler,                /* 164: Reserved */
    0,                                /* 165: Reserved */
    0,                                /* 166: Reserved */
    0,                                /* 167: Reserved */
    0,                                /* 168: Reserved */
    0,                                /* 169: Reserved */
    PERIF_EMMC_Handler,               /* 170: Reserved */
    0,                                /* 171: Reserved */
    0,                                /* 172: Reserved */
    0,                                /* 173: Reserved */
    0,                                /* 174: Reserved */
    0,                                /* 175: Reserved */
    0,                                /* 176: Reserved */
    0,                                /* 177: Reserved */
    0,                                /* 178: Reserved */
    0,                                /* 179: Reserved */
    0,                                /* 180: Reserved */
    0,                                /* 181: Reserved */
    0,                                /* 182: Reserved */
    0,                                /* 183: Reserved */
    0,                                /* 184: Reserved */
    0,                                /* 185: Reserved */
    0,                                /* 186: Reserved */
    0,                                /* 187: Reserved */
    0,                                /* 188: Reserved */
    0,                                /* 189: Reserved */
    0,                                /* 190: Reserved */
    0,                                /* 191: Reserved */
    0,                                /* 192: Reserved */
    0,                                /* 193: Reserved */
    0,                                /* 194: Reserved */
    0,                                /* 195: Reserved */
    0,                                /* 196: Reserved */
};

#if defined ( __GNUC__ )
#pragma GCC diagnostic pop
#endif

/*----------------------------------------------------------------------------
  Reset Handler called on controller reset
 *----------------------------------------------------------------------------*/

void Reset_Handler(void)
{
    __set_MSP((uint32_t)(&__INITIAL_SP));        /* Set Stack Pointer */
    __set_MSPLIM((uint32_t)(&__STACK_LIMIT));  /* Set Stack Limit */
    __set_CONTROL(0);

    /* Clear Stack sections */
    volatile uint32_t *stack_ptr = &__STACK_LIMIT;
    while (stack_ptr < &__INITIAL_SP) {
        *stack_ptr++ = 0;
    }

    extern uint32_t __HeapBase;
    extern uint32_t __HeapLimit;
    /* Clear Heap sections */
    volatile uint32_t *heap_ptr = &__HeapBase;
    while (heap_ptr < &__HeapLimit) {
        *heap_ptr++ = 0;
    }

    //sau_init();
    SystemInit();                             /* CMSIS System Initialization */
  __PROGRAM_START();                        /* Enter PreMain (C library entry point) */
}

