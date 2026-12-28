#include "apic.h"

void local_apic_init(){
    uint64_t physical_apic_addr = apic_start();
    map_page(MMIO_VIRT_BASE, physical_apic_addr, (PRESENT_BIT | RW_BIT | CACHE_DISABLE_BIT));
}