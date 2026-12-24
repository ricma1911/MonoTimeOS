.intel_syntax noprefix

.data
gdt: # Global Descriptor Table
    .quad 0 # null descriptor
    .quad 0x00B09A0000000000 # code segment descriptor

gdtr:
    .short 0 # Limit of GDT 
    .quad 0 # Base address of GDT

.text
.globl gdt_load 
gdt_load:
    mov word ptr [gdtr], 0x0F # first two bytes is limit = 16 - 1
    mov qword ptr [gdtr + 2], offset gdt # four bytes for the address of gdt (Global descriptor table)
    lgdt [gdtr]
    mov rax, 0
    mov ss, rax
    ret

.section .note.GNU-stack,"",@progbits
