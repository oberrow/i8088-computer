ENTRY(_entry)

MEMORY {
    ivt (rw)   : ORIGIN = 0x0000, LENGTH = 0x400
    ram (rwx)  : ORIGIN = 0x7e00, LENGTH = 0x8200
    ldr (rwx)  : ORIGIN = 0x7c00, LENGTH = 0x200
/* Rest of RAM is probably hopefully unneeded and extraneous */
    rom (rx)   : ORIGIN = 0xc0000, LENGTH = 256K
    rst (rx)   : ORIGIN = 0xffff0, LENGTH = 16
}

SECTIONS
{
    .ivt (NOLOAD) : {
        *(.ivt)
    } > ivt
    _bss_begin = .;
    .bss (NOLOAD) : {
        *(.ivt)
        *(.bss)
        *(.bss.*)
        *(COMMON)
    } > ram
    .bss (NOLOAD) : {
        *(.ivt)
        *(.bss)
        *(.bss.*)
        *(COMMON)
    } > ram
    . = ALIGN(4);
    _bss_end = .;
    .data : {
        __data_start = .;
        *(.data .data.*)
        *(.rodata) *(.rodata.*)
        __data_end = .;
        . = ALIGN(4);
    } >ram AT >rom
    .bss (NOLOAD) : {
        *(.stack)
    } > ram
    .btldr : {
        *(.btldr)
    } >ldr
    __data_loadaddr = LOADADDR(.data);
    .text : { *(.text) *(.text.*) } > rom
    .flash : { *(.flash) *(.flash.*) } > rom
    . = 0xffff0;
    .rstvec : { *(.rstvec) } > rst
}