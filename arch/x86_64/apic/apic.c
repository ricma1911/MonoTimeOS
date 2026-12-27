#include "apic.h"

void local_apic_init(){
    uint64_t physical_apic_addr = apic_start();
    (void)physical_apic_addr;
}