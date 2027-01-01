#include "apic.h"

#define APIC_EOI_REGISTER (APIC_BASE + 0xB0ULL)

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
    volatile uint32_t* initial_count_addr = (volatile uint32_t*)APIC_INITIAL_COUNT_REGISTER;
    volatile uint32_t* lvt_timer_addr = (volatile uint32_t*)APIC_LVT_TIMER;
    volatile uint32_t* divide_config_addr = (volatile uint32_t*)APIC_DIVIDE_CONFIG_REGISTER;

    //read
    uint32_t divide_config_data = *divide_config_addr;
    //modify
    divide_config_data |= DIVIDE_CONFIG_DIVIDE_ONE;
    //write
    *divide_config_addr = divide_config_data;

    //read
    uint32_t lvt_timer_data = *lvt_timer_addr;
    //modify
    lvt_timer_data &= NOT_MASKED_LVT;
    lvt_timer_data |= APIC_TIMER_INTERRUPT_VECTOR_NUMBER;
    lvt_timer_data |= PERIODIC_TIMER_MODE;
    //write
    *lvt_timer_addr = lvt_timer_data;

    *initial_count_addr = INITIAL_COUNT_VALUE;

}

void reset_eoi(){
    volatile uint32_t* eoi_addr = (volatile uint32_t*) APIC_EOI_REGISTER;
    *eoi_addr = 0;
}