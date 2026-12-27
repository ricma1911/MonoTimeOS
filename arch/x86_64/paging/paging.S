.intel_syntax noprefix 

.globl cr3_init
cr3_init:
    mov cr3, rdi
    ret

.globl tlb_flush
tlb_flush:
    invlpg [rdi]
    ret 

.section .note.GNU-stack,"",@progbits