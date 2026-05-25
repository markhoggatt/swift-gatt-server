MEMORY
{
    FLASH (rx)  : ORIGIN = 0x00027000, LENGTH = 0x59000
    RAM   (rwx) : ORIGIN = 0x20002260, LENGTH = 0x1DDA0
}

ENTRY(Reset_Handler)

SECTIONS
{
    .text :
    {
        KEEP(*(.vectors))
        *(.text*)
        *(.rodata*)
    } > FLASH

    .data :
    {
        __data_load = LOADADDR(.data);
        __data_start = .;
        *(.data*)
        __data_end = .;
    } > RAM AT > FLASH

    .bss :
    {
        __bss_start = .;
        *(.bss*)
        *(COMMON)
        __bss_end = .;
    } > RAM

    __stack_top = ORIGIN(RAM) + LENGTH(RAM);
}
