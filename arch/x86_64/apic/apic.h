#ifndef APIC_H
#define APIC_H

#define APIC_BASE (MMIO_VIRT_BASE)
#define SVR_ADDR (APIC_BASE + 0xF0ULL)
#define APIC_SOFTWARE_ENABLE (1U << 8)
#define SPURIOUS_VECTOR (0xFFU)
#define PIC_BLOCK_MASK (0xFF)
#define MASTER_PIC (0x21)
#define SLAVE_PIC (0xA1)
#define APIC_LVT_TIMER (APIC_BASE + 0x320ULL)
#define NOT_MASKED_LVT (~(1U << 16))
#define APIC_TIMER_INTERRUPT_VECTOR_NUMBER (0x20)
#define PERIODIC_TIMER_MODE (1u << 17)
#define APIC_DIVIDE_CONFIG_REGISTER (APIC_BASE + 0x3E0ULL)
#define DIVIDE_CONFIG_DIVIDE_ONE (1U | (1U << 1) | (1U << 3))
#define APIC_INITIAL_COUNT_REGISTER (APIC_BASE + 0x380ULL)
#define INITIAL_COUNT_VALUE (0xFFFFFFFFU)

#ifndef __ASSEMBLER__

#include <stdint.h>
#include <arch/x86_64/idt/idt.h>
#include <arch/x86_64/paging/paging.h>

void local_apic_init();
void pic_disable();
extern uint64_t apic_start();
void reset_eoi();

#endif

#endif