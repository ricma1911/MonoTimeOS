#ifndef APIC_H
#define APIC_H

#include <stdint.h>
#include <arch/x86_64/idt/idt.h>
#include <arch/x86_64/paging/paging.h>
#define APIC_BASE (MMIO_VIRT_BASE)
#define SVR_ADDR (APIC_BASE + 0xF0ULL)
#define APIC_SOFTWARE_ENABLE (1U << 8)
#define SPURIOUS_VECTOR (0xFFU)

void local_apic_init();
extern uint64_t apic_start();

#endif