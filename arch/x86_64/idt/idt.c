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

    //After that, I can use lidt
    idt_load();

}

