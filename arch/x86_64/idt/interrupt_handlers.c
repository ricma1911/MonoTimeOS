#include "interrupt_handlers.h"

void divide_error_handler_event(){
    vga_print("Zero divide error!");
}