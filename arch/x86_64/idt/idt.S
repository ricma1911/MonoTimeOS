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

.globl divide_error_handler
divide_error_handler:
    #these registers are possibly changed in C function by compiler convention and because of it I must save them
    push rax
    push rcx
    push rdx
    push rsi 
    push rdi 
    push r8
    push r9
    push r10
    push r11
    push r11 # because of alignment, without this I don't have 16-byte alignment
    #CPU pushes 40 bytes and after that I push 9*8 = 72 bytes, which is in total 112 bytes and that is not divisable by 16
    call divide_error_handler_event
    pop r11
    pop r11 
    pop r10 
    pop r9
    pop r8
    pop rdi 
    pop rsi 
    pop rdx 
    pop rcx 
    pop rax
    iretq

.globl double_fault_handler
double_fault_handler:
    #these registers are possibly changed in C function by compiler convention and because of it I must save them
    push rax
    push rcx
    push rdx
    push rsi 
    push rdi 
    push r8
    push r9
    push r10
    push r11
    push r11 # because of alignment, without this I don't have 16-byte alignment
    #CPU pushes 48 bytes and after that I push 9*8 = 72 bytes, which is in total 120 bytes and that is not divisable by 16
    call double_fault_handler_event
    pop r11
    pop r11 
    pop r10 
    pop r9
    pop r8
    pop rdi 
    pop rsi 
    pop rdx 
    pop rcx 
    pop rax
    add rsp, 8 # pop error code
    iretq

.globl page_fault_handler 
page_fault_handler:
    #these registers are possibly changed in C function by compiler convention and because of it I must save them
    push rax
    push rcx
    push rdx
    push rsi 
    push rdi 
    push r8
    push r9
    push r10
    push r11
    push r11 # because of alignment, without this I don't have 16-byte alignment
    #CPU pushes 48 bytes and after that I push 9*8 = 72 bytes, which is in total 120 bytes and that is not divisable by 16
    call page_fault_handler_event
    pop r11
    pop r11 
    pop r10 
    pop r9
    pop r8
    pop rdi 
    pop rsi 
    pop rdx 
    pop rcx 
    pop rax
    add rsp, 8 # pop error code
    iretq

.globl apic_timer_interrupt_handler
apic_timer_interrupt_handler:
    #these registers are possibly changed in C function by compiler convention and because of it I must save them
    push rax
    push rcx
    push rdx
    push rsi 
    push rdi 
    push r8
    push r9
    push r10
    push r11
    push r11 # because of alignment, without this I don't have 16-byte alignment
    #CPU pushes 40 bytes and after that I push 9*8 = 72 bytes, which is in total 112 bytes and that is not divisable by 16
    call apic_timer_interrupt_handler_event
    pop r11
    pop r11 
    pop r10 
    pop r9
    pop r8
    pop rdi 
    pop rsi 
    pop rdx 
    pop rcx 
    pop rax
    iretq

.section .note.GNU-stack,"",@progbits
