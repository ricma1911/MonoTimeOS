.intel_syntax noprefix 

.globl cr3_init
cr3_init:
    mov cr3, rdi
    ret

.section .note.GNU-stack,"",@progbits