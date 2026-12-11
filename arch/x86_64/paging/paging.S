.intel_syntax noprefix 

.globl cr3_init
cr3_init:
    push rax
    mov rax, offset l4_table
    mov cr3, rax
    pop rax 
    ret

.section .note.GNU-stack,"",@progbits