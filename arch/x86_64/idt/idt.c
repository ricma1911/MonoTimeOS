#include "idt.h"
#include "interrupt_handlers.h"

__attribute__((aligned(16)))
interrupt_descriptor interrupt_descriptor_table[256];

void idt_init(){
    //Firstly, I need to initialize idt
    uint64_t pointer_value = (uint64_t)*divide_error_handler;
    interrupt_descriptor_table[0].offset_1 = (uint16_t) pointer_value;
    interrupt_descriptor_table[0].offset_2 = (uint16_t) (pointer_value >> 16);
    interrupt_descriptor_table[0].offset_3 = (uint32_t) (pointer_value >> 32);
    interrupt_descriptor_table[0].segment_selector = 1 << 3; // 0 for RPL, 0 for TI, 1 for Index
    interrupt_descriptor_table[0].p_dpl_type = 0x8E00;// 1 for P, Type is 1110 for 64 bit Interrupt gate, the rest is 0
    interrupt_descriptor_table[0].reserved = 0;

    uint64_t pointer_value_double_fault = (uint64_t)*double_fault_handler;
    interrupt_descriptor_table[8].offset_1 = (uint16_t) pointer_value_double_fault;
    interrupt_descriptor_table[8].offset_2 = (uint16_t) (pointer_value_double_fault >> 16);
    interrupt_descriptor_table[8].offset_3 = (uint32_t) (pointer_value_double_fault >> 32);
    interrupt_descriptor_table[8].segment_selector = 1 << 3;
    interrupt_descriptor_table[8].p_dpl_type = 0x8E00;
    interrupt_descriptor_table[8].reserved = 0;

    uint64_t pointer_value_page_fault = (uint64_t)*page_fault_handler;
    interrupt_descriptor_table[14].offset_1 = (uint16_t) pointer_value_page_fault;
    interrupt_descriptor_table[14].offset_2 = (uint16_t) (pointer_value_double_fault >> 16);
    interrupt_descriptor_table[14].offset_3 = (uint32_t) (pointer_value_page_fault >> 32);
    interrupt_descriptor_table[14].segment_selector = 1 << 3;
    interrupt_descriptor_table[14].p_dpl_type = 0x8E00;
    interrupt_descriptor_table[14].reserved = 0;

    uint64_t pointer_value_apic_timer_interrupt = (uint64_t)*apic_timer_interrupt_handler;
    interrupt_descriptor_table[32].offset_1 = (uint16_t) pointer_value_apic_timer_interrupt;
    interrupt_descriptor_table[32].offset_2 = (uint16_t) (pointer_value_apic_timer_interrupt >> 16);
    interrupt_descriptor_table[32].offset_3 = (uint32_t) (pointer_value_apic_timer_interrupt >> 32);
    interrupt_descriptor_table[32].segment_selector = 1 << 3;
    interrupt_descriptor_table[32].p_dpl_type = 0x8E00;
    interrupt_descriptor_table[32].reserved = 0;
    
    //After that, I can use lidt
    idt_load();

}

