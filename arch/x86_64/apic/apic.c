#include "apic.h"

static void apic_timer_init();

void local_apic_init(){
    uint64_t physical_apic_addr = apic_start();
    map_page(MMIO_VIRT_BASE, physical_apic_addr, (PRESENT_BIT | RW_BIT | CACHE_DISABLE_BIT));
    volatile uint32_t* svr = (volatile uint32_t*)SVR_ADDR; 
    //read
    uint32_t svr_data = *svr;
    //modify
    svr_data |= APIC_SOFTWARE_ENABLE;
    svr_data |= SPURIOUS_VECTOR;
    //write 
    *svr = svr_data;

    pic_disable();

    apic_timer_init();
}

static void apic_timer_init(){
    
}