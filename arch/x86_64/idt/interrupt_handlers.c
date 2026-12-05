#include "interrupt_handlers.h"

void divide_error_handler_event(){
    kwrite(DEVICE_SERIAL, "Zero divide error!");
}

void double_fault_handler_event(){
    kwrite(DEVICE_SERIAL, "Double fault!");
    for(;;){
        __asm__ volatile("hlt");
    }
}