;/*
; * Copyright (c) 2009-2023 Arm Limited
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

/*--------------------- Embedded RAM Mem Configuration ----------------------------
; <h> RAM Configuration
;   <o0> RAM Base Address    <0x30030000-0x30040000F:8>
;   <o1> RAM Size (in Bytes)
; </h>
-----------------------------------------------------------------------------*/
__RAM_BASE = 0x33E80000;
__RAM_SIZE = 0x00010000;

/*--------------------- Stack / Heap Configuration ----------------------------
; <h> Stack / Heap Configuration
;   <o0> Stack Size (in Bytes) <0x0-0xFFFFFFFF:8>
;   <o1> Heap Size (in Bytes) <0x0-0xFFFFFFFF:8>
; </h>
-----------------------------------------------------------------------------*/
__STACK_SIZE     = 0x00000800;
__HEAP_SIZE      = 0x00000100;

/*
; -------------------- <<< end of configuration section >>> -------------------
 */

MEMORY
{
    RAM     (rwx)    : ORIGIN = __RAM_BASE, LENGTH = __RAM_SIZE
}

__heap_size__       = __HEAP_SIZE;
__stack_size__      = __STACK_SIZE;

/* Library configurations */
GROUP(libgcc.a libc.a libm.a libnosys.a)

/* Linker script to place sections and symbol values. Should be used together
 * with other linker script that defines memory regions.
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
    .text : ALIGN(32)
    {
        KEEP(*(.vectors))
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

        *(.text .text.* .rodata.*)

        __exidx_start = .;
        *(.ARM.exidx* .gnu.linkonce.armexidx.*)
        __exidx_end = .;
        . = ALIGN(4);
        *(.ARM.extab* .gnu.linkonce.armextab.*)

        __copy_table_start__ = .;
        __copy_table_end__ = .;
        __zero_table_start__ = .;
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

    } > RAM

    .gnu.sgstubs : ALIGN(32)
    {
        *(.gnu.sgstubs*)
        . = ALIGN(32);
    } > RAM

    Image$$ER_CODE_CMSE_VENEER$$Base = ADDR(.gnu.sgstubs);
    Image$$ER_CODE_CMSE_VENEER$$Limit = .;
    Image$$ER_CODE_CMSE_VENEER$$Length = Image$$ER_CODE_CMSE_VENEER$$Limit - Image$$ER_CODE_CMSE_VENEER$$Base;

    .bss2 : ALIGN(4)
    {
        __bss2_start__ = .;
        . = ALIGN(4);
        __bss2_end__ = .;
    } > RAM AT > RAM

    bss2_size = __bss2_end__ - __bss2_start__;

    Image$$ER_DATA_ZI$$Base = .;

    .bss (NOLOAD) : ALIGN(4)
    {
        __bss_start__ = .;
        *(.bss)
        *(.bss.*)
        . = ALIGN(4);
        __bss_end__ = .;
    } > RAM AT > RAM

    Image$$DATA_ZI_WATERMARK$$Limit = .;

    /* CHR .heap : ALIGN(8)*/
    .heap (COPY) : ALIGN(8)
    {
        __end__ = .;
        PROVIDE(end = .);
        __HeapBase = .;
        PROVIDE(HeapBase = .);
        . += __HEAP_SIZE;
        __HeapLimit = .;
        /*  __heap_limit = .;  */ /* Add for _sbrk */
    } > RAM

    /*CHR .stack : ALIGN(32)*/
    .stack (ORIGIN(RAM) + LENGTH(RAM) - __STACK_SIZE) (COPY): ALIGN(4)
    {
        __StackLimit = .;
        KEEP(*(.stack*))
            . += __STACK_SIZE;
            __StackTop = .;
            __stack_base__ = .;
    } > RAM

    .msp_stack_seal_res :
    {
        . += 0x8;
    } > RAM
    __StackSeal = ADDR(.msp_stack_seal_res);

    __RAM_end = .;

    /* Set stack top to end of the used RAM section, and stack limit move down by
     * size of stack_dummy section */
    PROVIDE(__stack = __StackTop);

    /* Check if data + heap + stack exceeds RAM limit */
    ASSERT(__RAM_end <= (__RAM_BASE + __RAM_SIZE), "Secure RAM region overflowed")


/******************************************************   VM1   ***********************************************************/

/****************************************************** LP_MEMA ***********************************************************/

}
