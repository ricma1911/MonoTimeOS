#ifndef APIC_H
#define APIC_H

#define APIC_BASE (MMIO_VIRT_BASE)
#define SVR_ADDR (APIC_BASE + 0xF0ULL)
#define APIC_SOFTWARE_ENABLE (1U << 8)
#define SPURIOUS_VECTOR (0xFFU)
#define PIC_BLOCK_MASK (0xFF)
#define MASTER_PIC (0x21)
#define SLAVE_PIC (0xA1)

#ifndef __ASSEMBLER__

#include <stdint.h>
#include <arch/x86_64/idt/idt.h>
#include <arch/x86_64/paging/paging.h>

void local_apic_init();
void pic_disable();
extern uint64_t apic_start();

#endif

#endif