#include "interrupt_handlers.h"

void divide_error_handler_event(){
    kwrite(DEVICE_SERIAL, "Zero divide error!");
    for(;;){
        __asm__ volatile("hlt");
    }
}

void double_fault_handler_event(){
    kwrite(DEVICE_SERIAL, "Double fault!");
    for(;;){
        __asm__ volatile("hlt");
    }
}

void page_fault_handler_event(){
    kwrite(DEVICE_SERIAL, "Page fault!");
    for(;;){
        __asm__ volatile("hlt");
    }
}

void apic_timer_interrupt_handler_event(){
    kwrite(DEVICE_SERIAL, "Tick!");
    reset_eoi();
}
