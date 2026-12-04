#include "io.h"
#include <arch/x86_64/idt/idt.h>
#include <arch/x86_64/idt/tests/idt_test.h>

void kernel_main(){
    const char* hw = "Hello, world!";
    int i = 0;
    kwrite(DEVICE_SERIAL, hw);
    kwrite(DEVICE_VGA, hw);
    idt_init();
    //divide_zero_test();
}