#include "ioapic.h"

#define IOAPIC_VIRT_ADDR (MMIO_VIRT_BASE + 0x1000ULL)
#define IOAPIC_PHYS_ADDR (0xFEC00000ULL) // TO DO ACPI MADT parser
#define IOREGSEL_ADDR (IOAPIC_VIRT_ADDR)
#define IOWIN_ADDR (IOAPIC_VIRT_ADDR + 0x10ULL)
#define IOAPIC_KEYBOARD_VALUE (0x12U)
#define IOWIN_INTERRUPT_MASK (1ULL << 16)
#define DESTINATION_FIELD_ZERO (255ULL << 56)

static void ioapic_read();
static void ioapic_write(uint32_t apic_register_addr, uint32_t idt_table_index);

void ioapic_init(){
    map_page(IOAPIC_VIRT_ADDR, IOAPIC_PHYS_ADDR, PRESENT_BIT | RW_BIT | CACHE_DISABLE_BIT);
    ioapic_write(IOAPIC_KEYBOARD_VALUE, KEYBOARD_INTERRUPT_INDEX);
    ioapic_read();
}

static void ioapic_read(){
}

static void ioapic_write(uint32_t apic_register_addr, uint32_t idt_table_index){
    volatile uint32_t* ioregsel_register = (volatile uint32_t*) IOREGSEL_ADDR;
    uint32_t ioregsel_data = *ioregsel_register;
    ioregsel_data |= apic_register_addr;
    *ioregsel_register = ioregsel_data;

    volatile uint64_t* iowin_register = (volatile uint64_t*) IOWIN_ADDR;
    uint64_t iowin_data = *iowin_register;
    iowin_data |= idt_table_index;
    iowin_data &= ~IOWIN_INTERRUPT_MASK;
    iowin_data &= ~DESTINATION_FIELD_ZERO;
    *iowin_register = iowin_data;
}