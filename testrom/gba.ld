ENTRY(_start)
SECTIONS {
    .text 0x08000000 : { KEEP(*(.crt0)) *(.text*) *(.glue*) }
    .rodata : ALIGN(4) { *(.rodata*) }
    .bss 0x03000000 (NOLOAD) : { __bss_start = .; *(.bss*) *(COMMON) *(.data*) . = ALIGN(4); __bss_end = .; }
    /DISCARD/ : { *(.ARM.exidx*) *(.comment) }
}
