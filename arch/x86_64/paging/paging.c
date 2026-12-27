#include "paging.h"

l4_table_t l4_table;
l3_table_t l3_table;
l2_table_t l2_table;
l1_table_t l1_table;
l1_table_t first_free_l1_table;

/*
Every element has 8 bits and every bit is linked with one frame.
CURRENTLY UNFINISHED
*/
uint8_t bitmap_array[BITMAP_BYTES]; //1 for allocated frame, 0 for free frame
uint64_t last_bit_map_index = 0;

/*
phys_addr must be aligned with 4096 bytes
*/
static void set_bit_map(uint64_t phys_addr){
    uint64_t idx = phys_addr / 0x1000;
    bitmap_array[idx / 8] |= ((uint8_t)1 << (idx % 8));
}

static uint64_t get_bit(uint64_t idx){
    return bitmap_array[idx / 8] & (1ULL << (idx % 8));
}

void initialize_4_level_paging(){
    //Init
    for (uint64_t i = 0; i < NUM_ENTRIES; i++){
        l4_table.base.entries[i] = 0;
        l3_table.base.entries[i] = 0;
        l2_table.base.entries[i] = 0;
    }

    l4_table.base.entries[511] = VIRT_TO_PHYS((uint64_t)&l3_table.base.entries[0]) + 3;
    l3_table.base.entries[510] = VIRT_TO_PHYS((uint64_t)&l2_table.base.entries[0]) + 3;
    l2_table.base.entries[0] = VIRT_TO_PHYS((uint64_t)&l1_table.base.entries[0]) + 3;
    for (uint64_t i = 0; i < NUM_ENTRIES; i++){
        l1_table.base.entries[i] = i * 0x1000ULL + 3ULL;
    }

    /*
    1s for first 512 frames 
    currently working only for them and not for l4-l1 tables
    */
    for (uint64_t i = 0; i < 64; i++) {
        bitmap_array[i] = 0xFF;
        last_bit_map_index += 8;
    }
    
    set_bit_map(VIRT_TO_PHYS((uint64_t)&l4_table.base.entries[0]));
    set_bit_map(VIRT_TO_PHYS((uint64_t)&l3_table.base.entries[0]));
    set_bit_map(VIRT_TO_PHYS((uint64_t)&l2_table.base.entries[0]));
    set_bit_map(VIRT_TO_PHYS((uint64_t)&l1_table.base.entries[0]));

    l2_table.base.entries[1] = VIRT_TO_PHYS((uint64_t)&first_free_l1_table.base.entries[0]) + 3;
    for (uint64_t i = NUM_ENTRIES; i < 2*NUM_ENTRIES; i++){
        first_free_l1_table.base.entries[i - NUM_ENTRIES] = i * 0x1000ULL + 3ULL;
    }

    //apic start index of l4 is 0, index of l3 is 3, index of l2 is 503, index of l1 is 0
    cr3_init(VIRT_TO_PHYS((uint64_t)&l4_table.base.entries[0]));
}

uint64_t allocate_frame(){
    for(;;){
        if (get_bit(last_bit_map_index) == 0ULL)
            break;
        last_bit_map_index++;
    }
    uint64_t i = last_bit_map_index / 8;
    bitmap_array[i] |= (1ULL << (last_bit_map_index % 8));
    uint64_t phys_addr = last_bit_map_index * 0x1000ULL;
    last_bit_map_index++;
    return phys_addr;
}

void map_page(uint64_t virt_addr, uint64_t phys_addr, uint64_t flags){
    uint16_t l4_index = (virt_addr >> 39) & 0x1FF;
    uint16_t l3_index = (virt_addr >> 30) & 0x1FF;
    uint16_t l2_index = (virt_addr >> 21) & 0x1FF;
    uint16_t l1_index = (virt_addr >> 12) & 0x1FF;

    if ((l4_table.base.entries[l4_index] & PRESENT_BIT) == 0) { // no L3 table, so it should be created
        l3_table_t* new_l3_table = (l3_table_t*)PHYS_TO_VIRT(allocate_frame());
        initialize_table(&new_l3_table->base);
        l4_table.base.entries[l4_index] = VIRT_TO_PHYS((uint64_t)new_l3_table) | PRESENT_BIT | RW_BIT;
    }

    l3_table_t* current_l3_table = (l3_table_t*)PHYS_TO_VIRT((uint64_t)l4_table.base.entries[l4_index] & PAGE_ADDR_MASK);
    if ((current_l3_table->base.entries[l3_index] & PRESENT_BIT) == 0) { // no L2 table, so it should be created
        l2_table_t* new_l2_table = (l2_table_t*)PHYS_TO_VIRT(allocate_frame());
        initialize_table(&new_l2_table->base);
        current_l3_table->base.entries[l3_index] = VIRT_TO_PHYS((uint64_t)new_l2_table) | (PRESENT_BIT | RW_BIT);
    }

    l2_table_t* current_l2_table = (l2_table_t*)PHYS_TO_VIRT((uint64_t)current_l3_table->base.entries[l3_index] & PAGE_ADDR_MASK);
    if ((current_l2_table->base.entries[l2_index] & PRESENT_BIT) == 0){ // no L1 table, so it should be created
        l1_table_t* new_l1_table = (l1_table_t*)PHYS_TO_VIRT(allocate_frame());
        initialize_table(&new_l1_table->base);
        current_l2_table->base.entries[l2_index] = VIRT_TO_PHYS((uint64_t)new_l1_table)| (PRESENT_BIT | RW_BIT);
    }

    l1_table_t* current_l1_table = (l1_table_t*)PHYS_TO_VIRT((uint64_t) current_l2_table->base.entries[l2_index] & PAGE_ADDR_MASK);
    current_l1_table->base.entries[l1_index] = (phys_addr & PAGE_ADDR_MASK) | flags;

    tlb_flush(virt_addr);
}

void alloc_and_map_page(uint64_t virt_addr, uint64_t flags){
    uint64_t phys_addr = allocate_frame();
    map_page(virt_addr, phys_addr, flags);
}


void initialize_table(page_table_t* page_table){
    for(uint64_t i = 0; i < NUM_ENTRIES; i++)
        page_table->entries[i] = 0;
}
