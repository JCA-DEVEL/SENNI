/**
 * Project:  Senni
 * File:     linker.ld
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
OUTPUT_FORMAT(elf64-x86-64)

ENTRY(KMain)

PHDRS
{
    limine_requests PT_LOAD;
    text PT_LOAD;
    rodata PT_LOAD;
    data PT_LOAD;
}

SECTIONS
{
    . = 0xffffffff80000000;

    __kernel_start = .;

    .limine_requests : {
        KEEP(*(.limine_requests_start))
        KEEP(*(.limine_requests))
        KEEP(*(.limine_requests_end))
    } :limine_requests

    . = ALIGN(0x1000);

    .stack (NOLOAD) : {
        __kernel_stack_start = .;
        . += 0x8000;
        __kernel_stack_end = .;
    } :data

    . = ALIGN(0x1000);

    .text : {
        __text = .;
        *(.text .text.* .ltext .ltext.*)
        __text_end = .;
    } :text

    . = ALIGN(0x1000);

    .rodata : {
        *(.rodata .rodata.*)
    } :rodata

    .init_array : {
        __init_array = .;
        KEEP(*(SORT_BY_INIT_PRIORITY(.init_array.*) SORT_BY_INIT_PRIORITY(.ctors.*)))
        KEEP(*(.init_array .ctors))
        __init_array_end = .;
    } :rodata

    .data : {
        *(.data .data.*)
    } :data

    .bss : {
        *(.bss .bss.*)
        *(COMMON)
    } :data

    /DISCARD/ : {
        *(.eh_frame*)
        *(.note .note.*)
        *(.comment)
    }

    __kernel_end = .;
}
