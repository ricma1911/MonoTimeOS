#include "idt_test.h"

void divide_zero_test(){
    uint16_t a = 5;
    uint16_t b = 0;
    a = a / b;
}

void page_fault_test(){
    uint64_t* address = (uint64_t*) 0xFFFFFFFFFFFFFFFF;
    *address = 4;
}