.intel_syntax noprefix

.text
.globl apic_start
apic_start:
    cpuid

.section .note.GNU-stack,"",@progbits