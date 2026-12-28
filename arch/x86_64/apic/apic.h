#ifndef APIC_H
#define APIC_H

#include <stdint.h>
#include <arch/x86_64/idt/idt.h>
#include <arch/x86_64/paging/paging.h>

void local_apic_init();
extern uint64_t apic_start();

#endif