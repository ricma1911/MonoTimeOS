#include <stdint.h>
#ifndef IDT_H
#define IDT_H

#define KEYBOARD_INTERRUPT_INDEX (33U)

typedef struct __attribute__((packed)){
    uint16_t offset_1; // offset 0..15
    uint16_t segment_selector; 
    uint16_t p_dpl_type; // first three bits IST, 8..11 bits for TYPE, 13 and 14 bits for DPL, the last bit for P
    uint16_t offset_2; // offset 16..31
    uint32_t offset_3; // offset 32..63
    uint32_t reserved;
}interrupt_descriptor;

void idt_init(void);
void idt_load(void); //.globl in .S

#endif