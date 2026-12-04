#include "serial.h"

void serial_print(const char* message){
    int i = 0;
    while (message[i] != '\0'){
        __asm__ volatile(
            "outb %0, %1" 
            :
            : "a" (message[i]), "Nd" (0x3F8)
        );
        i++;
    }
    __asm__ volatile(
        "outb %0, %1" 
        :
        : "a" ((uint8_t)'\n'), "Nd" (0x3F8)
    );
}
