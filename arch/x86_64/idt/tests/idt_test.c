#include "idt_test.h"

void divide_zero_test(){
    uint16_t a = 5;
    uint16_t b = 0;
    a = a / b;
}