#include <stdint.h>
#include <drivers/video/vga.h>
#ifndef INTERRUPT_HANDLERS_H
#define INTERRUPT_HANDLERS_H

void divide_error_handler_event();
extern void divide_error_handler();
void double_fault_handler_event();
extern void double_fault_handler();


#endif