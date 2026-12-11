;/*
; * Copyright (c) 2009-2025 Arm Limited
; *
; * Licensed under the Apache License, Version 2.0 (the "License");
; * you may not use this file except in compliance with the License.
; * You may obtain a copy of the License at
; *
; *     http://www.apache.org/licenses/LICENSE-2.0
; *
; * Unless required by applicable law or agreed to in writing, software
; * distributed under the License is distributed on an "AS IS" BASIS,
; * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
; * See the License for the specific language governing permissions and
; * limitations under the License.
; */

/* Linker script to configure memory regions. */
/* This file will be run trough the pre-processor. */

/*--------------------- Embedded DTCM Data Configuration ----------------------------
; <h> DTCM Configuration
;   <o0> DTCM Base Address    <0x30020000-0x30040000F:8>
;   <o1> DTCM Size (in Bytes)
; </h>
 -----------------------------------------------------------------------------*/
__RAM_BASE = 0x30020000;
__RAM_SIZE = 0x00020000;

/*--------------------- Stack / Heap Configuration ----------------------------
; <h> Stack / Heap Configuration
;   <o0> Stack Size (in Bytes) <0x0-0xFFFFFFFF:8>
;   <o1> Heap Size (in Bytes) <0x0-0xFFFFFFFF:8>
; </h>
  -----------------------------------------------------------------------------*/
__STACK_SIZE     = 0x00001000;
__HEAP_SIZE      = 0x00004000;

/*
; -------------------- <<< end of configuration section >>> -------------------
 */

MEMORY
{
    DTCM     (rwx)    : ORIGIN = __RAM_BASE, LENGTH = __RAM_SIZE
}

/* Library configurations */
GROUP(libgcc.a libc.a libm.a libnosys.a)

/* Linker script to place sections and symbol values. Should be used together
 * with other linker script that defines memory regions SRAM and DTCM.
 * It references following symbols, which must be defined in code:
 *   Reset_Handler : Entry of reset handler
 *
 * It defines following symbols, which code can use without definition:
 *   __exidx_start
 *   __exidx_end
 *   __copy_table_start__
 *   __copy_table_end__
 *   __zero_table_start__
 *   __zero_table_end__
 *   __etext
 *   __data_start__
 *   __preinit_array_start
 *   __preinit_array_end
 *   __init_array_start
 *   __init_array_end
 *   __fini_array_start
 *   __fini_array_end
 *   __data_end__
 *   __bss_start__
 *   __bss_end__
 *   __end__
 *   end
 *   __HeapBase
 *   __HeapLimit
 *   __StackLimit
 *   __StackTop
 *   __stack
 *   __Vectors_End
 *   __Vectors_Size
 */
ENTRY(Reset_Handler)

SECTIONS
{
    __preload_buf_start = 0xB4800000;
    __preload_buf_end = 0xB4900000;
    __img_buff_start = 0xB4A00000;

    __ddr_settings_saved__ = 0x30000400;

    ER_S_ITCM_START : ALIGN(32)
    {
        *(.vectors)
        *(.text*)
        *(isr_code .isr_code.*)
        *(init_code)
        *(.text*)

        KEEP(*(.init))
        KEEP(*(.fini))

        /* .ctors */
        *crtbegin.o(.ctors)
        *crtbegin?.o(.ctors)
        *(EXCLUDE_FILE(*crtend?.o *crtend.o) .ctors)
        *(SORT(.ctors.*))
        *(.ctors)

        /* .dtors */
         *crtbegin.o(.dtors)
         *crtbegin?.o(.dtors)
         *(EXCLUDE_FILE(*crtend?.o *crtend.o) .dtors)
         *(SORT(.dtors.*))
         *(.dtors)
        *(.rodata*)

        KEEP(*(.eh_frame*))

        *(.ARM.extab* .gnu.linkonce.armextab.*)
        __exidx_start = .;
        *(.ARM.exidx* .gnu.linkonce.armexidx.*)
        __exidx_end = .;
        *(.gnu.sgstubs*)

        . = ALIGN(4);
        __copy_table_start__ = .;
        __copy_table_end__ = .;

        __zero_table_start__ = .;
            LONG (ADDR(.bss))
        LONG (SIZEOF(.bss) / 4)
        __zero_table_end__ = .;

        __etext = ALIGN(4);
        __data_start__ = .;
        *(vtable)
        *(.data)
        *(.data.*)

        . = ALIGN(4);
        /* preinit data */
        PROVIDE_HIDDEN (__preinit_array_start = .);
        KEEP(*(.preinit_array))
        PROVIDE_HIDDEN (__preinit_array_end = .);

        . = ALIGN(4);
        /* init data */
        PROVIDE_HIDDEN (__init_array_start = .);
        KEEP(*(SORT(.init_array.*)))
        KEEP(*(.init_array))
        PROVIDE_HIDDEN (__init_array_end = .);


        . = ALIGN(4);
        /* finit data */
        PROVIDE_HIDDEN (__fini_array_start = .);
        KEEP(*(SORT(.fini_array.*)))
        KEEP(*(.fini_array))
        PROVIDE_HIDDEN (__fini_array_end = .);

        KEEP(*(.jcr*))
        . = ALIGN(4);
        /* All data end */
        __data_end__ = .;

    } > DTCM

    .gnu.sgstubs : ALIGN(32)
    {
        *(.gnu.sgstubs*)
        . = ALIGN(32);
    } > DTCM

    Image$$ER_CODE_CMSE_VENEER$$Base = ADDR(.gnu.sgstubs);
    Image$$ER_CODE_CMSE_VENEER$$Limit = .;
    Image$$ER_CODE_CMSE_VENEER$$Length = Image$$ER_CODE_CMSE_VENEER$$Limit - Image$$ER_CODE_CMSE_VENEER$$Base;

    .bss2 (NOLOAD) : ALIGN(4)
    {
        __bss2_start__ = .;
        . = ALIGN(4);
        __bss2_end__ = .;
    } > DTCM AT > DTCM

    bss2_size = __bss2_end__ - __bss2_start__;

    .bss (NOLOAD) : ALIGN(4)
    {
        __bss_start__ = .;
        *(.bss)
        *(.bss.*)
        . = ALIGN(4);
        __bss_end__ = .;
    } > DTCM AT > DTCM

    /* CHR .heap : ALIGN(8)*/
    .heap (NOLOAD) : ALIGN(8)
    {
        __end__ = .;
        PROVIDE(end = .);
        __HeapBase = .;
        PROVIDE(HeapBase = .);
        . += __HEAP_SIZE;
        __HeapLimit = .;
        /*  __heap_limit = .;  */ /* Add for _sbrk */
    } > DTCM

    /*CHR .stack : ALIGN(32)*/
    .stack   (NOLOAD) : ALIGN(8)
    {
        __StackLimit = .;
        KEEP(*(.stack*))
        . += __STACK_SIZE;
        __StackTop = .;
        __stack_base__ = .;
    } > DTCM

    .msp_stack_seal_res :
    {
        . += 0x8;
    } > DTCM
    __StackSeal = ADDR(.msp_stack_seal_res);

    __DTCM_end = .;

    /* Set stack top to end of the used DTCM section, and stack limit move down by
     * size of stack_dummy section */
    PROVIDE(__stack = __StackTop);

    /* Check if data + heap + stack exceeds DTCM limit */
    ASSERT(__DTCM_end <= (__RAM_BASE + __RAM_SIZE), "Secure DTCM2 region overflowed")

  /* Check if data + heap + stack exceeds RAM limit */
  ASSERT(__StackLimit >= __HeapLimit, "region RAM overflowed with stack")

}
