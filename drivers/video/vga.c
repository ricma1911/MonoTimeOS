#include "vga.h"

void vga_print(const char* string){
    //added KERNEL_VMA offset
    volatile uint16_t* address = (uint16_t*)(0xb8000 + 0xffffffff80000000); // address of VGA, the structure is [char][attributes][char][attributes]...
    int i = 0;
    while (string[i] != '\0'){
        uint16_t mask = 0;
        mask |= string[i];
        uint16_t atribute = 0x3F; // cyan background, white char
        atribute <<= 8;
        mask |= atribute;
        address[i] = mask;
        i++;
    }
}
