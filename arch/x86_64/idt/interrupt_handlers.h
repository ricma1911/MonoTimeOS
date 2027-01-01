#ifndef INTERRUPT_HANDLERS_H
#define INTERRUPT_HANDLERS_H

#include <stdint.h>
#include <kernel/io.h>
#include "arch/x86_64/apic/apic.h"

void divide_error_handler_event();
extern void divide_error_handler();
void double_fault_handler_event();
extern void double_fault_handler();
void page_fault_handler_event();
extern void page_fault_handler();
void apic_timer_interrupt_handler_event();
extern void apic_timer_interrupt_handler();


#endif