#include "paging.h"

l4_table_t l4_table;
l3_table_t l3_table;
l2_table_t l2_table;
l1_table_t l1_table;

void initialize_4_level_paging(){
    l4_table.entries[0] = (uint64_t)&l3_table.entries[0] + 3;
    l3_table.entries[0] = (uint64_t)&l2_table.entries[0] + 3;
    l2_table.entries[0] = (uint64_t)&l1_table.entries[0] + 3;
    for (uint64_t i = 0; i < NUM_ENTRIES;i++){
        l1_table.entries[i] = i * 0x1000ULL + 3ULL;
    }
    cr3_init();
}
