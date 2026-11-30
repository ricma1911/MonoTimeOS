#include "idt.h"
#include "interrupt_handlers.h"

interrupt_descriptor interrupt_descriptor_table[256];

void idt_init(){
    idt_load();
    
    uint64_t pointer_value = (uint64_t)*divide_error_handler;
    interrupt_descriptor_table[0].offset_1 = (uint16_t) pointer_value;
    interrupt_descriptor_table[0].offset_2 = (uint16_t) (pointer_value >> 16);
    interrupt_descriptor_table[0].offset_3 = (uint16_t) (pointer_value >> 32);

}

