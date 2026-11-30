#include <drivers/video/vga.h>
#include <arch/x86_64/idt/idt.h>
#include <arch/x86_64/idt/tests/idt_test.h>

void kernel_main(){
    const char* hw = "Hello, world!";
    int i = 0;
    while (hw[i] != '\0'){
        __asm__ volatile(
            "outb %0, %1" 
            :
            : "a" (hw[i]), "Nd" (0x3F8)
        );
        i++;
    }
    vga_print(hw);
    idt_init();
    //divide_zero_test();
}