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


/*--------------------- Embedded ITCM Configuration ----------------------------
; <h> ITCM Configuration
;   <o0> ITCM Base Address    <0x10000000-0x10020000:8>
;   <o1> ITCM Size (in Bytes)
; </h>
 -----------------------------------------------------------------------------*/
__ROM_BASE = 0x10000000;
__ROM_SIZE = 0x00020000;

/*--------------------- Embedded DTCM Configuration ----------------------------
; <h> DTCM Configuration
;   <o0> DTCM Base Address    <0x30000000-0x30020000F:8>
;   <o1> DTCM Size (in Bytes)
; </h>
 -----------------------------------------------------------------------------*/
__RAM_BASE = 0x30000000;
__RAM_SIZE = 0x00020000;

/*---------------------- SRAM Configuration ----------------------------------
; <h> SRAM Configuration
;   <o0> SRAM Base Address <0x33e80000-0x33F00000:8>
;   <o1> SRAM Size (in Bytes)
; </h>
  -----------------------------------------------------------------------------*/
__VM0_BASE = 0x33e93000;            /* start address is S_VM0_ALIAS + BOOTLOADER_CODE_SIZE + BOOTLOADER_DATA_SIZE */
__VM0_SIZE = 0x0006D000;

/*----------------------  VM1  Configuration ----------------------------------

; <h> Stack / Heap Configuration
;   <o0> VM1 Size (in Bytes) <0x33F00000-0x34000000:8>
;   <o1> VM1 Size (in Bytes)
; </h>
  -----------------------------------------------------------------------------*/
__VM1_BASE = 0x33F00000;
__VM1_SIZE = 0x00100000;

/*---------------------- LP MEMA Configuration ----------------------------------

; <h> Stack / Heap Configuration
;   <o0> LP_MEMA Size (in Bytes) <0x34000000-0x34100000:8>
;   <o1> LP_MEMA Size (in Bytes)
; </h>
  -----------------------------------------------------------------------------*/
__LP_MEMA_BASE = 0x34000000;
__LP_MEMA_SIZE = 0x00100000;

/*---------------------- LP MEMA Configuration ----------------------------------

; <h> Stack / Heap Configuration
;   <o0> LP_MEMB Size (in Bytes) <0x34100000-0x34170000:8>
;   <o1> LP_MEMB Size (in Bytes)
; </h>
  -----------------------------------------------------------------------------*/
__LP_MEMB_BASE = 0x34100000;
__LP_MEMB_SIZE = 0x00070000;





/*--------------------- Stack / Heap Configuration ----------------------------
; <h> Stack / Heap Configuration
;   <o0> Stack Size (in Bytes) <0x0-0xFFFFFFFF:8>
;   <o1> Heap Size (in Bytes) <0x0-0xFFFFFFFF:8>
; </h>
  -----------------------------------------------------------------------------*/
__STACK_SIZE    = 0x00001000;
__HEAP_SIZE     = 0x00008000;
__VM0_HEAP_SIZE = 0x00001000;

/*
; -------------------- <<< end of configuration section >>> -------------------
 */

MEMORY
{
    ITCM     (rx)   : ORIGIN = __ROM_BASE, LENGTH = __ROM_SIZE
    DTCM     (rw)   : ORIGIN = __RAM_BASE, LENGTH = __RAM_SIZE
    SRAM     (rwx)  : ORIGIN = __VM0_BASE, LENGTH = __VM0_SIZE + __VM1_SIZE + __LP_MEMA_SIZE + __LP_MEMB_SIZE
    VM1      (rwx)  : ORIGIN = __VM1_BASE, LENGTH = __VM1_SIZE
    LP_MEMA  (rwx)  : ORIGIN = __LP_MEMA_BASE, LENGTH = __LP_MEMA_SIZE
    LP_MEMB  (rwx)  : ORIGIN = __LP_MEMB_BASE, LENGTH = __LP_MEMB_SIZE
}


__heap_size__       = __HEAP_SIZE;
__stack_size__      = __STACK_SIZE;
__vm0_heap_size__   = __VM0_HEAP_SIZE;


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

/******************************************************** ITCM ************************************************************/

    ER_S_ITCM_START : ALIGN(32)
    {
        *(.vectors)
        *(isr_code .isr_code.*)
        *startup_sr110_cm55.*    (.text .text.* .rodata.*)
        *system_sr110_cm55.*     (.text .text.* .rodata.*)
        *port.*                         (.text .text.* .rodata.*)
        *portasm.*                      (.text .text.* .rodata.*)
        *queue.*                        (.text .text.* .rodata.*)
        *tasks.*                        (.text .text.* .rodata.*)
        *timers.*                       (.text .text.* .rodata.*)
        *heap_5.*                       (.text .text.* .rodata.*)
        *list.*                         (.text .text.* .rodata.*)

    } > ITCM

    __exidx_start = .;
    .ARM.exidx :
    {
        *(.ARM.exidx* .gnu.linkonce.armexidx.*)
    } > ITCM
    __exidx_end = .;

    __ITCM_end = .;

    ASSERT((__ITCM_end  < __ROM_BASE + __ROM_SIZE), "Secure ITCM region overflowed")

/******************************************************** SRAM ************************************************************/

    ER_S_SRAM_START :
    {
        __SRAM_code_start = .;
        KEEP(*(.vectors))
        __Vectors_End = .;
        __Vectors_Size = __Vectors_End - __SRAM_code_start;
        __end__ = .;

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

        *model*     (nn_model* .text .text.* .rodata.*)


    } > SRAM
    __SRAM_code_end = .;

    /*
     * Place the CMSE Veneers (containing the SG instruction) after the code, in a
     * separate 32 bytes aligned region so that the SAU can programmed to just set
     * this region as Non-Secure Callable. The maximum size of this executable
     * region makes it only used the space left over by the ER_CODE region
     * so that you can rely on code+veneer size combined will not exceed the
     * S_CODE_SIZE value. We also substract from the available space the
     * area used to align this section on 32 bytes boundary (for SAU conf).
     */

    .gnu.sgstubs : ALIGN(32)
    {
        *(.gnu.sgstubs*)
    } > SRAM
    . = ALIGN(32);
    Image$$ER_CODE_CMSE_VENEER$$Base = ADDR(.gnu.sgstubs);
    Image$$ER_CODE_CMSE_VENEER$$Limit = .;
    Image$$ER_CODE_CMSE_VENEER$$Length = Image$$ER_CODE_CMSE_VENEER$$Limit - Image$$ER_CODE_CMSE_VENEER$$Base;

    /* Make sure veneers fit into code memory */
    ASSERT(((__SRAM_code_start + __VM0_SIZE + __VM1_SIZE) > Image$$ER_CODE_CMSE_VENEER$$Limit), "Veneer region does not fit into code memory")

    .ARM.extab : ALIGN(32)
    {
        *(.ARM.extab* .gnu.linkonce.armextab.*)
    } > SRAM

    /* To copy multiple ROM to DTCM sections,
     * define etext2/data2_start/data2_end and
     * define __STARTUP_COPY_MULTIPLE in startup_cmsdk_mps2_sse_200.S */
    .copy.table : ALIGN(4)
    {
        __copy_table_start__ = .;
        __copy_table_end__ = .;
        LONG (__etext)
        LONG (__data_start__)
        LONG ((__data_end__ - __data_start__) / 4)
        LONG (DEFINED(__etext2) ? __etext2 : 0)
        LONG (DEFINED(__data2_start__) ? __data2_start__ : 0)
        LONG (DEFINED(__data2_start__) ? ((__data2_end__ - __data2_start__) / 4) : 0)
    } > SRAM


    .bss2 : ALIGN(4)
    {
        __bss2_start__ = .;
        . = ALIGN(4);
        __bss2_end__ = .;
    } > DTCM AT > DTCM

    bss2_size = __bss2_end__ - __bss2_start__;

    Image$$ER_DATA_ZI$$Base = .;

    .bss : ALIGN(4)
    {
        __bss_start__ = .;
        *(.bss)
        *(.bss.*)
        . = ALIGN(4);
        __bss_end__ = .;
    } > DTCM AT > DTCM

    Image$$DATA_ZI_WATERMARK$$Limit = .;

    bss_size = __bss_end__ - __bss_start__;


     /* To clear multiple BSS sections,
     * uncomment .zero.table section and,
     * define __STARTUP_CLEAR_BSS_MULTIPLE in startup_ARMCMx.S */
    .zero.table : ALIGN(4)
    {
        __zero_table_start__ = .;
        LONG (__bss_start__)
        LONG ((__bss_end__ - __bss_start__) / 4)
        LONG (__bss2_start__)
        LONG ((__bss2_end__ - __bss2_start__) / 4)
        __zero_table_end__ = .;
    } > SRAM




    EMPTY_1 : ALIGN(32)
    {
        LONG(0xFFFFFFFF)
    } > SRAM

    ER_DATA_CACHED : ALIGN(32)
    {
        __SRAM_data_cached_start = .;
        *(ifm)
        *(labels)
        *(.sram.data)
        __SRAM_data_cached_end = .;
    } > SRAM

    ER_DATA_CACHED_NON_INIT : ALIGN(32)
    {
        __SRAM_cached_no_init_start = .;
        KEEP(*(.bssNoInit))
        __SRAM_cached_no_init_end = .;
    } > SRAM

    EMPTY_2 : ALIGN(32)
    {
        LONG(0xFFFFFFFF)
    } > SRAM

    ER_DATA_NON_CACHED (NOLOAD) : ALIGN(32)
    {
        __non_cached_start = .;
        * (.nonCached)
        __non_cached_end = .;
    } > SRAM

    /*CHR ER_DATA_SRAM_HEAP (NOLOAD) : ALIGN(8)*/
    ER_DATA_SRAM_HEAP (NOLOAD) : ALIGN(4)
    {
        _SramHeapBase_ = .;
        . += __vm0_heap_size__;
        _SramHeapEnd_ = .;
    } > SRAM

    __SRAM_end = .;
    __etext = ALIGN(4);

    ASSERT(__SRAM_end <= (__VM0_BASE + __VM0_SIZE + __VM1_SIZE + __LP_MEMA_SIZE + __LP_MEMB_SIZE), "Secure VM0 region overflowed")

/******************************************************** DTCM ************************************************************/
  .data : ALIGN(4)
    {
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

    } > SRAM AT > SRAM

    /* CHR .heap : ALIGN(8)*/
    .heap : ALIGN(4)
    {
        __end__ = .;
        PROVIDE(end = .);
        __HeapBase = .;
        PROVIDE(HeapBase = .);
        . += __heap_size__;
        __HeapLimit = .;
        /*  __heap_limit = .;  */ /* Add for _sbrk */
    } > DTCM

    /*CHR .stack : ALIGN(32)*/
    .stack : ALIGN(4)
    {
        __StackLimit = .;
        KEEP(*(.stack*))
        . += __stack_size__;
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
    ASSERT(__DTCM_end <= (__RAM_BASE + __RAM_SIZE), "Secure DTCM region overflowed")


/******************************************************   VM1   ***********************************************************/

/****************************************************** LP_MEMA ***********************************************************/

}