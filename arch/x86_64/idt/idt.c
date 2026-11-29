#include "idt.h"

interrupt_descriptor interrupt_descriptor_table[256];

void idt_init(){
    idt_load();
}

