#include "ioapic.h"

#define IOAPIC_VIRT_ADDR (MMIO_VIRT_BASE + 0x1000ULL)
#define IOAPIC_PHYS_ADDR (0xFEC00000ULL) // TO DO ACPI MADT parser
#define IOREGSEL_ADDR (IOAPIC_VIRT_ADDR)
#define IOWIN_ADDR (IOAPIC_VIRT_ADDR + 0x10ULL)
#define IOAPIC_KEYBOARD_VALUE (0x12)

static void ioapic_read();
static void ioapic_write(uint32_t apic_register_addr);

void ioapic_init(){
    map_page(IOAPIC_VIRT_ADDR, IOAPIC_PHYS_ADDR, PRESENT_BIT | RW_BIT | CACHE_DISABLE_BIT);
    ioapic_write(IOAPIC_KEYBOARD_VALUE);
}

static void ioapic_read(){

}

static void ioapic_write(uint32_t apic_register_addr){
    
}