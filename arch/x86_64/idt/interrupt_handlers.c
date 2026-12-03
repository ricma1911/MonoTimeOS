#include "interrupt_handlers.h"

void divide_error_handler_event(){
    vga_print("Zero divide error!");
}

void double_fault_handler_event(){
    for(;;){
        __asm__ volatile("hlt");
    }
}