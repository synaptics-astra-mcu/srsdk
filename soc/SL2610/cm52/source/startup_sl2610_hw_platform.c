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
#include "stdio.h"
#include <string.h>
#include "syna_device.h"
#if CONFIG_INFRA_DMEM_ENABLED
#include "dmem.h"
#endif
#include "logger.h"

/*----------------------------------------------------------------------------
  Exception / Interrupt Handler Function Prototype
 *----------------------------------------------------------------------------*/
typedef void( *pFunc )( void );

/*----------------------------------------------------------------------------
 Enables initialization after __rt_lib_init
 *----------------------------------------------------------------------------*/
void _platform_post_lib_init(void)
{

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
/*----------------------------------------------------------------------------
  External References
 *----------------------------------------------------------------------------*/
extern uint32_t __INITIAL_SP;
extern uint32_t __STACK_LIMIT;

#if DISABLE_SCATTER_LOADING
    extern uint32_t    Image$$ER_DATA_ZI$$Base;         // start of ZI section address
    extern uint32_t    Image$$DATA_ZI_WATERMARK$$Limit; // limiter address just after ZI section
#endif

extern void __PROGRAM_START(void) __NO_RETURN;

/*----------------------------------------------------------------------------
  Internal References
 *----------------------------------------------------------------------------*/
void Reset_Handler  (void) __NO_RETURN;

/*----------------------------------------------------------------------------
  Exception / Interrupt Handler
 *----------------------------------------------------------------------------*/
#define ISR_CODE  __attribute__( ( section( "isr_code" ) ) )

#define DEFAULT_IRQ_HANDLER(handler_name)                    \
    ISR_CODE void __WEAK __NO_RETURN handler_name(void);    \
    void handler_name(void)                                    \
    {                                                        \
        while(1);                                            \
    }

void HardFault_Handler(void);
void MemManage_Handler(void);

/* Exceptions */
DEFAULT_IRQ_HANDLER(NMI_Handler)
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
DEFAULT_IRQ_HANDLER(WATCHDOG_SLWCLK_Handler)
DEFAULT_IRQ_HANDLER(WATCHDOG_SLWCLK_Rst_Handler)
DEFAULT_IRQ_HANDLER(WATCHDOG0_Handler)
DEFAULT_IRQ_HANDLER(WATCHDOG0_Rst_Handler)
DEFAULT_IRQ_HANDLER(WATCHDOG1_Handler)
DEFAULT_IRQ_HANDLER(WATCHDOG1_Rst_Handler)
DEFAULT_IRQ_HANDLER(WATCHDOG2_Handler)
DEFAULT_IRQ_HANDLER(WATCHDOG2_Rst_Handler)
DEFAULT_IRQ_HANDLER(PERIF_XSPI_Handler)
DEFAULT_IRQ_HANDLER(PERIF_UART0_Handler)
DEFAULT_IRQ_HANDLER(PERIF_UART1_Handler)
DEFAULT_IRQ_HANDLER(PERIF_UART2_Handler)
DEFAULT_IRQ_HANDLER(PERIF_UART3_Handler)
DEFAULT_IRQ_HANDLER(PERIF_GPIO0_Handler)
DEFAULT_IRQ_HANDLER(PERIF_GPIO1_Handler)
DEFAULT_IRQ_HANDLER(PERIF_GPIO2_Handler)
DEFAULT_IRQ_HANDLER(PERIF_GPIO3_Handler)
DEFAULT_IRQ_HANDLER(PERIF_DMIC_Handler)
DEFAULT_IRQ_HANDLER(PERIF_I2C0_Handler)
DEFAULT_IRQ_HANDLER(PERIF_I2C1_Handler)
DEFAULT_IRQ_HANDLER(PERIF_SPI_M_Handler)
DEFAULT_IRQ_HANDLER(PERIF_SPI_S_Handler)
DEFAULT_IRQ_HANDLER(PERIF_ADC_Handler)
DEFAULT_IRQ_HANDLER(PERIF_IPC_IRQ_MB0_IRQHandler)
DEFAULT_IRQ_HANDLER(PERIF_IPC_IRQ_MB1_IRQHandler)
DEFAULT_IRQ_HANDLER(PERIF_IPC_IRQ_MB2_IRQHandler)
DEFAULT_IRQ_HANDLER(PERIF_IPC_IRQ_MB3_IRQHandler)
DEFAULT_IRQ_HANDLER(PERIF_IPC_IRQ_LOCK_IRQHandler)

DEFAULT_IRQ_HANDLER(DMA0_Channel0_Handler)
DEFAULT_IRQ_HANDLER(DMA0_Channel1_Handler)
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
DEFAULT_IRQ_HANDLER(DMA1_Channel8_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel9_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel10_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel11_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel12_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel13_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel14_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel15_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel16_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel17_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel18_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel19_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel20_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel21_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel22_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel23_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel24_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel25_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel26_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel27_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel28_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel29_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel30_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Channel31_Handler)

DEFAULT_IRQ_HANDLER(DMA1_Combined_NoSec_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Combined_Sec_Handler)
DEFAULT_IRQ_HANDLER(DMA1_Sec_Viol_Err_Handler)
DEFAULT_IRQ_HANDLER(FC_INTR0_Handler)
DEFAULT_IRQ_HANDLER(FC_INTR1_Handler)
DEFAULT_IRQ_HANDLER(FC_INTR2_Handler)
DEFAULT_IRQ_HANDLER(FC_INTR3_Handler)
DEFAULT_IRQ_HANDLER(FC_INTR4_Handler)
DEFAULT_IRQ_HANDLER(FC_INTR5_Handler)
DEFAULT_IRQ_HANDLER(FC_INTR6_Handler)
DEFAULT_IRQ_HANDLER(FC_INTR7_Handler)
DEFAULT_IRQ_HANDLER(FC_INTR8_Handler)
DEFAULT_IRQ_HANDLER(FC_INTR9_Handler)
DEFAULT_IRQ_HANDLER(FC_INTR10_Handler)
DEFAULT_IRQ_HANDLER(FC_INTR11_Handler)
DEFAULT_IRQ_HANDLER(FC_INTR12_Handler)
DEFAULT_IRQ_HANDLER(FC_INTR13_Handler)
DEFAULT_IRQ_HANDLER(FC_INTR14_Handler)
DEFAULT_IRQ_HANDLER(FC_INTR15_Handler)
DEFAULT_IRQ_HANDLER(PERIF_EMMC_Handler)
DEFAULT_IRQ_HANDLER(PERIF_ppc_Hanler)

DEFAULT_IRQ_HANDLER(PERIF_CAN0_Handler)
DEFAULT_IRQ_HANDLER(PERIF_CAN1_Handler)

DEFAULT_IRQ_HANDLER(PERIF_PWM0_Handler)
DEFAULT_IRQ_HANDLER(PERIF_PWM1_Handler)
DEFAULT_IRQ_HANDLER(PERIF_PWM2_Handler)
DEFAULT_IRQ_HANDLER(PERIF_PWM3_Handler)
DEFAULT_IRQ_HANDLER(PERIF_PWM4_Handler)
DEFAULT_IRQ_HANDLER(PERIF_PWM5_Handler)
DEFAULT_IRQ_HANDLER(PERIF_PWM6_Handler)
DEFAULT_IRQ_HANDLER(PERIF_PWM7_Handler)
DEFAULT_IRQ_HANDLER(PERIF_PWM8_Handler)
DEFAULT_IRQ_HANDLER(PERIF_PWM9_Handler)
DEFAULT_IRQ_HANDLER(PERIF_PWM10_Handler)
DEFAULT_IRQ_HANDLER(PERIF_PWM11_Handler)
DEFAULT_IRQ_HANDLER(PERIF_PWM12_Handler)
DEFAULT_IRQ_HANDLER(PERIF_PWM13_Handler)
DEFAULT_IRQ_HANDLER(PERIF_PWM14_Handler)
DEFAULT_IRQ_HANDLER(PERIF_USB_Handler)
DEFAULT_IRQ_HANDLER(PERIF_I3C_Handler)
DEFAULT_IRQ_HANDLER(PERIF_DISP_IRQ_Handler)
DEFAULT_IRQ_HANDLER(PERIF_DHUB_AVIO1_0_Handler)
DEFAULT_IRQ_HANDLER(PERIF_DHUB_AVIO1_1_Handler)
DEFAULT_IRQ_HANDLER(PERIF_DHUB_AVIO2_0_Handler)
DEFAULT_IRQ_HANDLER(PERIF_DHUB_AVIO2_1_Handler)

DEFAULT_IRQ_HANDLER(GPIO_0_WAKEUP_Handler)
DEFAULT_IRQ_HANDLER(GPIO_1_WAKEUP_Handler)
DEFAULT_IRQ_HANDLER(GPIO_2_WAKEUP_Handler)
DEFAULT_IRQ_HANDLER(GPIO_3_WAKEUP_Handler)
DEFAULT_IRQ_HANDLER(GPIO_4_WAKEUP_Handler)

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

    GPIO_0_WAKEUP_Handler,            /*   0: GPIO 0 Wakeup Handler */
    GPIO_1_WAKEUP_Handler,            /*   1: GPIO 1 Wakeup Handler */
    GPIO_2_WAKEUP_Handler,            /*   2: GPIO 2 Wakeup Handler */
    GPIO_3_WAKEUP_Handler,            /*   3: GPIO 3 Wakeup Handler */
    GPIO_4_WAKEUP_Handler,            /*   4: GPIO 4 Wakeup Handler */
    WATCHDOG_SLWCLK_Handler,          /*   5: WatchDog Slow Clock Handler */
    WATCHDOG_SLWCLK_Rst_Handler,      /*   6: WatchDog Slow Clock reset Handler */
    SLOWCLK_Timer_Handler,            /*   7: CMSDK Slow clock timer */
    0,                                /*   8: Reserved */
    0,                                /*   9: Reserved */
    0,                                /*  10: Reserved */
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
    DMA1_Channel0_Handler,            /*  33: DMA1 channel 0 Handler */
    DMA1_Channel1_Handler,            /*  34: DMA1 channel 1 Handler */
    DMA1_Channel2_Handler,            /*  35: DMA1 channel 2 Handler */
    DMA1_Channel3_Handler,            /*  36: DMA1 channel 3 Handler */
    DMA1_Channel4_Handler,            /*  37: DMA1 channel 4 Handler */
    DMA1_Channel5_Handler,            /*  38: DMA1 channel 5 Handler */
    DMA1_Channel6_Handler,            /*  39: DMA1 channel 6 Handler */
    DMA1_Channel7_Handler,            /*  40: DMA1 channel 7 Handler */
    DMA1_Channel8_Handler,            /*  41: DMA1 channel 8 Handler */
    DMA1_Channel9_Handler,            /*  42: DMA1 channel 9 Handler */
    DMA1_Channel10_Handler,           /*  43: DMA1 channel 10 Handler */
    DMA1_Channel11_Handler,           /*  44: DMA1 channel 11 Handler */
    DMA1_Channel12_Handler,           /*  45: DMA1 channel 12 Handler */
    DMA1_Channel13_Handler,           /*  46: DMA1 channel 13 Handler */
    DMA1_Channel14_Handler,           /*  47: DMA1 channel 14 Handler */
    DMA1_Channel15_Handler,           /*  48: DMA1 channel 15 Handler */
    DMA1_Channel16_Handler,           /*  49: DMA1 channel 16 Handler */
    DMA1_Channel17_Handler,           /*  50: DMA1 channel 17 Handler */
    DMA1_Channel18_Handler,           /*  51: DMA1 channel 18 Handler */
    DMA1_Channel19_Handler,           /*  52: DMA1 channel 19 Handler */
    DMA1_Channel20_Handler,           /*  53: DMA1 channel 20 Handler */
    DMA1_Channel21_Handler,           /*  54: DMA1 channel 21 Handler */
    DMA1_Channel22_Handler,           /*  55: DMA1 channel 22 Handler */
    DMA1_Channel23_Handler,           /*  56: DMA1 channel 23 Handler */
    DMA1_Channel24_Handler,           /*  57: DMA1 channel 24 Handler */
    DMA1_Channel25_Handler,           /*  58: DMA1 channel 25 Handler */
    DMA1_Channel26_Handler,           /*  59: DMA1 channel 26 Handler */
    DMA1_Channel27_Handler,           /*  60: DMA1 channel 27 Handler */
    DMA1_Channel28_Handler,           /*  61: DMA1 channel 28 Handler */
    DMA1_Channel29_Handler,           /*  62: DMA1 channel 29 Handler */
    DMA1_Channel30_Handler,           /*  63: DMA1 channel 30 Handler */
    DMA1_Channel31_Handler,           /*  64: DMA1 channel 31 Handler */
    DMA1_Combined_NoSec_Handler,      /*  65: DMA1 Combined NS Handler */
    DMA1_Combined_Sec_Handler,        /*  66: DMA1 Combined Handler */
    DMA1_Sec_Viol_Err_Handler,        /*  67: DMA1 secure violation error Handler */
    FC_INTR0_Handler,                 /*  68: FC interrupt 0 Handler */
    FC_INTR1_Handler,                 /*  69: FC interrupt 1 Handler */
    FC_INTR2_Handler,                 /*  70: FC interrupt 2 Handler */
    FC_INTR3_Handler,                 /*  71: FC interrupt 3 Handler */
    FC_INTR4_Handler,                 /*  72: FC interrupt 4 Handler */
    FC_INTR5_Handler,                 /*  73: FC interrupt 5 Handler */
    FC_INTR6_Handler,                 /*  74: FC interrupt 6 Handler */
    FC_INTR7_Handler,                 /*  75: FC interrupt 7 Handler */
    FC_INTR8_Handler,                 /*  76: FC interrupt 8 Handler */
    FC_INTR9_Handler,                 /*  77: FC interrupt 9 Handler */
    FC_INTR10_Handler,                /*  78: FC interrupt 10 Handler */
    FC_INTR11_Handler,                /*  79: FC interrupt 11 Handler */
    FC_INTR12_Handler,                /*  80: FC interrupt 12 Handler */
    FC_INTR13_Handler,                /*  81: FC interrupt 13 Handler */
    FC_INTR14_Handler,                /*  82: FC interrupt 14 Handler */
    FC_INTR15_Handler,                /*  83: FC interrupt 15 Handler */
    PERIF_I3C_Handler,                /*  84: Reserved */
    PERIF_UART0_Handler,              /*  85: UART 0 Handler */
    PERIF_UART1_Handler,              /*  86: UART 1 Handler */
    PERIF_UART2_Handler,              /*  87: UART 2 Handler */
    PERIF_UART3_Handler,              /*  88: UART 3 Handler */
    PERIF_SPI_M_Handler,              /*  89: SPI_M Handler */
    PERIF_I2C0_Handler,              /*  90: I2C0 Interrupt */
    PERIF_I2C1_Handler,              /*  91: I2C1 Interrupt */
    PERIF_GPIO0_Handler,              /*  92: GPIO0 Interrupt */
    PERIF_GPIO1_Handler,              /*  93: GPIO1 Interrupt */
    PERIF_GPIO2_Handler,              /*  94: GPIO2 Interrupt */
    PERIF_GPIO3_Handler,              /*  95: GPIO3 Interrupt */
    PERIF_DMIC_Handler,               /*  96: PDM DMIC Interrupt */
    PERIF_SPI_S_Handler,              /*  97: SPI_S_Handler */
    PERIF_ADC_Handler,                /*  98: SAR ADC Handler - verify IRQ# from SL2610 TRM */
    PERIF_XSPI_Handler,               /*  99: XSPI Handler */
    PERIF_CAN0_Handler,               /* 100: CAN0 Handler */
    PERIF_CAN1_Handler,               /* 101: CAN1 Handler */
    PERIF_PWM0_Handler,               /* 102: Reserved */
    PERIF_PWM1_Handler,               /* 103: Reserved */
    PERIF_PWM2_Handler,               /* 104: Reserved */
    PERIF_PWM3_Handler,               /* 105: Reserved */
    PERIF_PWM4_Handler,               /* 106: Reserved */
    PERIF_PWM5_Handler,               /* 107: Reserved */
    PERIF_PWM6_Handler,               /* 108: Reserved */
    PERIF_PWM7_Handler,               /* 109: Reserved */
    PERIF_PWM8_Handler,               /* 110: Reserved */
    PERIF_PWM9_Handler,               /* 111: Reserved */
    PERIF_PWM10_Handler,              /* 112: Reserved */
    PERIF_PWM11_Handler,              /* 113: Reserved */
    PERIF_PWM12_Handler,              /* 114: Reserved */
    PERIF_PWM13_Handler,              /* 115: Reserved */
    PERIF_PWM14_Handler,              /* 116: Reserved */
    0,                                /* 117: Reserved */
    0,                                /* 118: Reserved */
    0,                                /* 119: Reserved */
    0,                                /* 120: Reserved */
    PERIF_ppc_Hanler,                   /* 121: Reserved */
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
    0,                                /* 163: Reserved */
    PERIF_USB_Handler,                /* 164: USB_Handler */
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
    PERIF_IPC_IRQ_LOCK_IRQHandler,    /* 178: IPC LOCK Interrupt */
    PERIF_IPC_IRQ_MB0_IRQHandler,     /* 179: IPC MB0 Interrupt */
    PERIF_IPC_IRQ_MB1_IRQHandler,     /* 180: IPC MB1 Interrupt */
    PERIF_IPC_IRQ_MB2_IRQHandler,     /* 181: IPC MB2 Interrupt */
    PERIF_IPC_IRQ_MB3_IRQHandler,     /* 182: IPC MB3 Interrupt */
    0,                                /* 183: Reserved */
    0,                                /* 184: Reserved */
    0,                                /* 185: Reserved */
    0,                                /* 186: Reserved */
    0,                                /* 187: Reserved */
    PERIF_DISP_IRQ_Handler,           /* 188: DHUB_AVIO0_0_Handler */
    PERIF_DHUB_AVIO1_0_Handler,       /* 189: DHUB_AVIO1_0_Handler */
    PERIF_DHUB_AVIO1_1_Handler,       /* 190: DHUB_AVIO1_1_Handler */
    PERIF_DHUB_AVIO2_0_Handler,       /* 191: DHUB_AVIO2_0_Handler */
    PERIF_DHUB_AVIO2_1_Handler,       /* 192: DHUB_AVIO2_1_Handler */
    0,                                /* 193: Reserved */
    0,                                /* 194: Reserved */
    0,                                /* 195: Reserved */
    0,                                /* 196: Reserved */

};


#if defined ( __GNUC__ )
#pragma GCC diagnostic pop
#endif

void MemManage_Handler(void)
{
    while(1);
}

/*----------------------------------------------------------------------------
  Hard Fault Handler
 *----------------------------------------------------------------------------*/
void HardFault_Handler(void) __attribute__((naked));
void HardFault_Handler(void) {
    __asm volatile (
        "TST lr, #4        \n" // Check which stack (MSP or PSP)
        "ITE EQ            \n"
        "MRSEQ r0, MSP     \n"
        "MRSNE r0, PSP     \n"
        "B hard_fault_handler_c \n"
    );
}

void hard_fault_handler_c(uint32_t *stack_address) {
    LOG_INFO(LOG_MOD_SYSTEM, "\n*** HardFault Detected ***\n");

    // Print CPU registers
    LOG_INFO(LOG_MOD_SYSTEM, "R0  = 0x%08lX\n", stack_address[0]);
    LOG_INFO(LOG_MOD_SYSTEM, "R1  = 0x%08lX\n", stack_address[1]);
    LOG_INFO(LOG_MOD_SYSTEM, "R2  = 0x%08lX\n", stack_address[2]);
    LOG_INFO(LOG_MOD_SYSTEM, "R3  = 0x%08lX\n", stack_address[3]);
    LOG_INFO(LOG_MOD_SYSTEM, "R12 = 0x%08lX\n", stack_address[4]);
    LOG_INFO(LOG_MOD_SYSTEM, "LR  = 0x%08lX\n", stack_address[5]);
    LOG_INFO(LOG_MOD_SYSTEM, "PC  = 0x%08lX\n", stack_address[6]);
    LOG_INFO(LOG_MOD_SYSTEM, "xPSR= 0x%08lX\n", stack_address[7]);

    // // Print fault status registers
    LOG_INFO(LOG_MOD_SYSTEM, "CFSR = 0x%08lX\n", SCB->CFSR);
    LOG_INFO(LOG_MOD_SYSTEM, "HFSR = 0x%08lX\n", SCB->HFSR);
    LOG_INFO(LOG_MOD_SYSTEM, "MMFAR= 0x%08lX\n", SCB->MMFAR);
    LOG_INFO(LOG_MOD_SYSTEM, "BFAR = 0x%08lX\n", SCB->BFAR);

    // Print FreeRTOS task details
    TaskStatus_t *pxTaskStatusArray;
    volatile UBaseType_t uxArraySize, x;
    uxArraySize = uxTaskGetNumberOfTasks();
    LOG_INFO(LOG_MOD_SYSTEM, "NumberOfTasks = 0x%08lX\n", uxArraySize);
    pxTaskStatusArray = pvPortMalloc(uxArraySize * sizeof(TaskStatus_t));

    if(pxTaskStatusArray != NULL) {
        uxArraySize = uxTaskGetSystemState(pxTaskStatusArray, uxArraySize, NULL);
        LOG_INFO(LOG_MOD_SYSTEM, "\nTask List:\n");
        for(x = 0; x < uxArraySize; x++) {
            LOG_INFO(LOG_MOD_SYSTEM, "Task: %s | State: %lu | Stack High Water: %u\n",
                   pxTaskStatusArray[x].pcTaskName,
                   (unsigned long)pxTaskStatusArray[x].eCurrentState,
                   pxTaskStatusArray[x].usStackHighWaterMark);
        }
        vPortFree(pxTaskStatusArray);
    }

    // Print heap usage
    LOG_INFO(LOG_MOD_SYSTEM, "Free Heap: %u bytes\n", xPortGetFreeHeapSize());
    LOG_INFO(LOG_MOD_SYSTEM, "Min Ever Free Heap: %u bytes\n", xPortGetMinimumEverFreeHeapSize());

    while(1); // Halt system
}

/*----------------------------------------------------------------------------
  Default Handler for Exceptions / Interrupts
 *----------------------------------------------------------------------------*/
void Default_Handler(void) {
    while (1); // Loop forever
}



/*----------------------------------------------------------------------------
  Reset Handler called on controller reset
 *----------------------------------------------------------------------------*/
void Reset_Handler(void)
{
    __set_MSP((uint32_t)(&__INITIAL_SP));        /* Set Stack Pointer */
    __set_MSPLIM((uint32_t)(&__STACK_LIMIT));  /* Set Stack Limit */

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

    extern uint32_t _SramHeapBase_;
    extern uint32_t _SramHeapEnd_;
    /* Clear Heap sections */
    heap_ptr = &_SramHeapBase_;
    while (heap_ptr < &_SramHeapEnd_) {
        *heap_ptr++ = 0;
    }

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
