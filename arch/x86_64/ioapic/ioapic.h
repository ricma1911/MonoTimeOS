#ifndef IOAPIC_H
#define IOAPIC_H

#include <arch/x86_64/paging/paging.h>
#include <arch/x86_64/idt/idt.h>
#include <stdint.h>

void ioapic_init();

#endif