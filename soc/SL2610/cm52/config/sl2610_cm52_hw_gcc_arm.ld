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
;   <o0> ITCM Base Address    <0x10000000-0x10040000:8>
;   <o1> ITCM Size (in Bytes)
; </h>
 -----------------------------------------------------------------------------*/
__ROM_BASE = 0x10000000;
__ROM_SIZE = 0x00040000;
__ROM_END = __ROM_BASE + __ROM_SIZE -1;

/*--------------------- Embedded DTCM Configuration ----------------------------
; <h> DTCM Configuration
;   <o0> DTCM Base Address    <0x30000000-0x30040000F:8>
;   <o1> DTCM Size (in Bytes)
; </h>
 -----------------------------------------------------------------------------*/
__RAM_BASE = 0x30000400;
__RAM_SIZE = 0x0003FC00;
__RAM_END = __RAM_BASE + __RAM_SIZE - 1;

/*--------------------- Embedded XIP Configuration ----------------------------
; <h> XIP Configuration
;   <o0> XIP Base Address    <0x38000000-0x3FFFFFFFF:8>
;   <o1> XIP Size (in Bytes)
; </h>
 -----------------------------------------------------------------------------*/
__XIP_REGION_BASE = 0x38800000;
__XIP_REGION_SIZE = 0x0100000;

/*--------------------- Embedded DDR Configuration ----------------------------
; <h> DDR Configuration
;   <o0> DDR Base Address    <0xBB000000-0xC000000F:8>
;   <o1> DDR Size (in Bytes)
; </h>
 -----------------------------------------------------------------------------*/
__DDR_REGION_BASE = 0xBFF00000;
__DDR_REGION_SIZE = 0x00100000;

/*--------------------- Stack / Heap Configuration ----------------------------
; <h> Stack / Heap Configuration
;   <o0> Stack Size (in Bytes) <0x0-0xFFFFFFFF:8>
;   <o1> Heap Size (in Bytes) <0x0-0xFFFFFFFF:8>
; </h>
  -----------------------------------------------------------------------------*/
__STACK_SIZE     = 0x00001000;
__HEAP_SIZE      = 0x00020000;
__HEAP_MEM_SIZE  = 0x00000000;

/*
; -------------------- <<< end of configuration section >>> -------------------
 */

MEMORY
{
    ITCM     (rx)    : ORIGIN = __ROM_BASE, LENGTH = __ROM_SIZE
    DTCM     (rw)     : ORIGIN = __RAM_BASE, LENGTH = __RAM_SIZE
    XIP      (rx)    : ORIGIN = __XIP_REGION_BASE, LENGTH = __XIP_REGION_SIZE
}

REGION_ALIAS("REGION_CODE", ITCM);

__heap_size__          = __HEAP_SIZE;
__stack_size__         = __STACK_SIZE;
__heap_mem_size__      = __HEAP_MEM_SIZE;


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

    __preload_buf_start = 0xBA000000;
    __img_buff_start = 0xBA100000;
    __rom_ram_linkage_table__ = 0x30000000;
    __rom_ram_linkage_table_end__ = __RAM_BASE; /*60 Bytes reserved for ROM RAM Linkage Table */
    __sparse_buff_start = 0xB7900000;
    __sparse_buff_size  = 0x00800000; /* 8MB: max fill buffer (CONFIG_IMAGE_SPARSE_FILLBUF_SIZE) */
    __sparse_buff_end   = __sparse_buff_start + __sparse_buff_size;
    ASSERT(__sparse_buff_end <= __preload_buf_start, "ERROR: __sparse_buff overlaps __preload_buf")

    ER_S_ITCM_START : ALIGN(32)
    {
        *(.vectors)
        *(isr_code .isr_code.*)
        *startup_sm2610_hw_platform.*    (.text .text.* .rodata.*)
        *system_sm2610_hw_platform.*        (.text .text.* .rodata.*)
        *port.*                         (.text .text.* .rodata.*)
        *portasm.*                        (.text .text.* .rodata.*)
        *queue.*                        (.text .text.* .rodata.*)
        *tasks.*                        (.text .text.* .rodata.*)
        *timers.*                        (.text .text.* .rodata.*)
        *heap_5.*                        (.text .text.* .rodata.*)
        *list.*                            (.text .text.* .rodata.*)
        . = ALIGN(8);
		__rt_module_descs_start__ = .;
		KEEP(*(rt_modules))
		__rt_module_descs_end__ = .;
		. = ALIGN(8);
		__device_pm_descs_start__ = .;
		KEEP(*(device_pm))
		__device_pm_descs_end__ = .;
		__domain_pm_descs_start__ = .;
		KEEP(*(domain_pm))
		__domain_pm_descs_end__ = .;
		. = ALIGN(8);
        *(.rodata*)
    } > ITCM

    XIP_START : ALIGN(4)
    {
        *(.text*)
        *(init_code)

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

        KEEP(*(.eh_frame*))

        *model*     (nn_model* .text .text.* .rodata.*)
    } > REGION_CODE
    
    /* DDR initialization code section - cache-aware alignment
     * Placed at 512-byte boundary to reduce I-cache pressure
     * during timing-critical warm DDR initialization
     */
    .text.ddr_init : ALIGN(0x200)
    {
        KEEP(*(.text.ddr_init))
        KEEP(*(.text.sys_ddr_init))
        KEEP(*(.text.dhl_ddr_init))
        KEEP(*(.text.ddr*))
    } > REGION_CODE

    __exidx_start = .;
    .ARM.exidx :
    {
        *(.ARM.exidx* .gnu.linkonce.armexidx.*)
    } > REGION_CODE
    __exidx_end = .;

    .gnu.sgstubs : ALIGN(32)
    {
        *(.gnu.sgstubs*)
    } > REGION_CODE
    . = ALIGN(4);

    .ARM.extab : ALIGN(32)
    {
        *(.ARM.extab* .gnu.linkonce.armextab.*)
    } > ITCM

    /* To copy multiple ROM to DTCM sections,
     * define etext2/data2_start/data2_end and
     * define __STARTUP_COPY_MULTIPLE in startup_cmsdk_mps2_sse_200.S */
    .copy.table : ALIGN(4)
    {
        __copy_table_start__ = .;
        LONG (LOADADDR(.data))
        LONG (ADDR(.data))
        LONG (SIZEOF(.data) / 4)
        __copy_table_end__ = .;
    } > ITCM

     /* To clear multiple BSS sections,
     * uncomment .zero.table section and,
     * define __STARTUP_CLEAR_BSS_MULTIPLE in startup_ARMCMx.S */
    /*.zero.table : ALIGN(4)*/
    .zero.table : ALIGN(4)
    {
        __zero_table_start__ = .;
        LONG (__bss_start__)
        LONG ((__bss_end__ - __bss_start__) / 4)
        LONG (__bss2_start__)
        LONG ((__bss2_end__ - __bss2_start__) / 4)
        __zero_table_end__ = .;
    } > ITCM
    Image$$ER_CODE_CMSE_VENEER$$Base = ADDR(.gnu.sgstubs);
    Image$$ER_CODE_CMSE_VENEER$$Limit = .;
    Image$$ER_CODE_CMSE_VENEER$$Length = Image$$ER_CODE_CMSE_VENEER$$Limit - Image$$ER_CODE_CMSE_VENEER$$Base;
    __etext = ALIGN(4);
    __ITCM_end = .;
    ASSERT((__ITCM_end  < __ROM_BASE + __ROM_SIZE), "Secure ITCM region overflowed")
/******************************************************** DTCM ************************************************************/
  __ddr_settings_saved__ = 0x30000400;
  .ddr_settings (NOLOAD) : ALIGN(4)
  {
    . += 0x400; /* 1024 bytes reserved */
  } > DTCM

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

    } > DTCM AT > ITCM

    ER_DATA_CACHED : ALIGN(32)
    {
        __SRAM_data_cached_start = .;
        *(ifm)
        *(labels)
        *(.sram.data)
        __SRAM_data_cached_end = .;
    } > DTCM AT > ITCM

    Image$$ER_DATA_ZI$$Base = .;

    .bss (NOLOAD) : ALIGN(4)
    {
        __bss_start__ = .;
        *(.bss)
        *(.bss.*)
        . = ALIGN(4);
        __bss_end__ = .;
    } > DTCM AT > DTCM

    Image$$DATA_ZI_WATERMARK$$Limit = .;

    bss_size = __bss_end__ - __bss_start__;

    .bss2 (NOLOAD) : ALIGN(4)
    {
        __bss2_start__ = .;
        . = ALIGN(4);
        __bss2_end__ = .;
    } > DTCM AT > DTCM

    bss2_size = __bss2_end__ - __bss2_start__;

    /*CHR ER_DATA_SRAM_HEAP (NOLOAD) : ALIGN(8)*/
    ER_DATA_SRAM_HEAP (NOLOAD) : ALIGN(8)
    {
        _SramHeapBase_ = .;
        . += __heap_mem_size__;
        _SramHeapEnd_ = .;
    } > DTCM

    /* CHR .heap : ALIGN(8)*/
    .heap (NOLOAD) : ALIGN(8)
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
    .stack (NOLOAD) : ALIGN(4)
    {
        __StackLimit = .;
        KEEP(*(.stack*))
          . += __stack_size__;
           __StackTop = .;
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

}
