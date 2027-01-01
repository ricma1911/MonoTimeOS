#include "ioapic.h"

void ioapic_init(){
    map_page(IOAPIC_VIRT_ADDR, IOAPIC_PHYS_ADDR, PRESENT_BIT | RW_BIT | CACHE_DISABLE_BIT);
}