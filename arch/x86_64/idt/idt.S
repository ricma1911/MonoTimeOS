.intel_syntax noprefix

.data
idtr: 
    .short 0x0FFF # Limit (2 bytes) - the size of IDT - 1 in bytes
    .quad interrupt_descriptor_table # Base Address (8 bytes)

.text 
.globl idt_load
idt_load:
    lidt [idtr]
    ret # return to old stack frame

.section .note.GNU-stack,"",@progbits
