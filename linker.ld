ENTRY(_start)

KERNEL_VMA = 0xFFFFFFFF80000000;
KERNEL_LMA = 0x100000;

PHDRS
{
    LOAD_BOOT PT_LOAD FLAGS(0x5); /* RE = 0x5 */
    LOAD_CODE PT_LOAD FLAGS(0x5); /* RE = 0x5 */
    LOAD_DATA PT_LOAD FLAGS(0x6); /* RW = 0x6 */
}
SECTIONS
{
    . = KERNEL_LMA;
    .multiboot : ALIGN(8) 
    {
        *(.multiboot) /* * is "from every object file" */ /*!!! KEEP to do !!!*/
    } : LOAD_BOOT

    .boot :
    {
        *(.boot)
        *(.boot.bss)
        *(.boot.data)
    } : LOAD_BOOT

    . += KERNEL_VMA;

    .text : AT(ADDR(.text) - KERNEL_VMA)
    {
        *(.text)
    } : LOAD_CODE

    .bss : AT(ADDR(.bss) - KERNEL_VMA)/* . is location counter */ /* !!! ALIGN() maybe to do  !!! */
    {
        *(.bss)
    } : LOAD_DATA
    .data : AT(ADDR(.data) - KERNEL_VMA)
    {
        *(.data)
    } : LOAD_DATA

    .rodata : AT(ADDR(.rodata) - KERNEL_VMA)
    {
        *(.rodata)
    } : LOAD_DATA


}