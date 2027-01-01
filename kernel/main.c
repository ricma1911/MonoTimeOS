#include "io.h"
#include <arch/x86_64/idt/idt.h>
#include <arch/x86_64/idt/tests/idt_test.h>
#include <arch/x86_64/apic/apic.h>
#include <arch/x86_64/paging/paging.h>
#include <arch/x86_64/gdt/gdt.h>
#include <arch/x86_64/ioapic/ioapic.h>

void kernel_main(){
    initialize_4_level_paging();
    const char* hw = "Hello, world!";
    kwrite(DEVICE_SERIAL, hw);
    kwrite(DEVICE_VGA, hw);
    gdt_init();
    idt_init();
    local_apic_init();
    ioapic_init();
    //page_fault_test();
    //divide_zero_test();

    __asm__ volatile("sti");
    for(;;){
        __asm__ volatile("hlt");
    }
}