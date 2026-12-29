.intel_syntax noprefix

#include "apic.h"

.text
.globl apic_start
apic_start:
    # maybe TO DO - check if CPU supports cpuid
    mov eax, 1
    push rbx
    cpuid
    pop rbx
    # I need to check if edx 9th bit is one, that indicates APIC on chip
    and edx, (1 << 9)
    cmp edx, 0 # if it is 0 then there is no local apic.
    je no_local_apic
    push rcx 

    mov ecx, 0x1B # index of MSR IA32_APIC_BASE
    rdmsr # I read MSR (model specific register) the result is in edx:eax
    # I need to change something in those registers now
    or eax, (1 << 11)
    wrmsr # I write edx:eax in MSR

    pop rcx
  
    #now I need to put edx:eax in rax eax - are first 32 bits of rax, and edx are first 32 bits of rdx
    shl rdx, 32 # shift left 
    or rax, rdx
    ret

    no_local_apic:
        # TO DO
        ret

.globl pic_disable
pic_disable:
    mov al, PIC_BLOCK_MASK
    out MASTER_PIC, al
    out SLAVE_PIC, al
    ret


.section .note.GNU-stack,"",@progbits