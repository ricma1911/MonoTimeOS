.intel_syntax noprefix

.text
.globl apic_start
apic_start:
    # maybe TO DO - check if CPU supports cpuid
    mov eax, 1
    push rbx
    cpuid
    pop rbx
    # I need to check if edx 9th bit is one, that indicates APIC on chip
    or edx, (1 << 8)
    cmp edx, 0 # if it is 0 then there is no local apic.
    je no_local_apic
    
    ret

    no_local_apic:
        # TO DO
        ret

.section .note.GNU-stack,"",@progbits