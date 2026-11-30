#include "interrupt_handlers.h"

void divide_error_handler(){
    vga_print("Zero divide error!");
}