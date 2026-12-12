#include "io.h"
#include <arch/x86_64/idt/idt.h>
#include <arch/x86_64/idt/tests/idt_test.h>
#include <arch/x86_64/apic/apic.h>
#include <arch/x86_64/paging/paging.h>

void kernel_main(){
    const char* hw = "Hello, world!";
    kwrite(DEVICE_SERIAL, hw);
    kwrite(DEVICE_VGA, hw);
    initialize_4_level_paging();
    idt_init();
    local_apic_init();
    //page_fault_test();
    //divide_zero_test();
}