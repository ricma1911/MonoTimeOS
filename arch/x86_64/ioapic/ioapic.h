#ifndef IOAPIC_H
#define IOAPIC_H

#include <arch/x86_64/paging/paging.h>

#define IOAPIC_VIRT_ADDR (MMIO_VIRT_BASE + 0x1000ULL)
#define IOAPIC_PHYS_ADDR (0xFEC00000ULL) // TO DO ACPI MADT parser

void ioapic_init();

#endif