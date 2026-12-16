#ifndef PAGING_H
#define PAGING_H
#include <stdint.h>
#define NUM_ENTRIES (512)
#define BITMAP_BYTES (10000)
#define TOTAL_FRAMES (BITMAP_BYTES * 8)

typedef struct __attribute__ ((aligned(4096))){
    uint64_t entries[NUM_ENTRIES]; //512 * 8 = 4096 bytes
} l4_table_t;

typedef struct __attribute__ ((aligned(4096))){
    uint64_t entries[NUM_ENTRIES]; //512 * 8 = 4096 bytes
} l3_table_t;

typedef struct __attribute__ ((aligned(4096))){
    uint64_t entries[NUM_ENTRIES]; //512 * 8 = 4096 bytes
} l2_table_t;

typedef struct __attribute__ ((aligned(4096))){
    uint64_t entries[NUM_ENTRIES]; //512 * 8 = 4096 bytes
} l1_table_t;

void initialize_4_level_paging();
void cr3_init();
void map_page(uint64_t virt_addr, uint64_t phys_addr, uint64_t flags);

/*
This function returns physical address of an allocated frame
*/
uint64_t allocate_frame();

#endif