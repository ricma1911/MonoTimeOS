#ifndef PAGING_H
#define PAGING_H
#include <stdint.h>
#define NUM_ENTRIES (512)
#define BITMAP_BYTES (10000)
#define TOTAL_FRAMES (BITMAP_BYTES * 8)
#define VIRT_TO_PHYS(addr) ((addr) - 0xFFFFFFFF80000000ULL)
#define PHYS_TO_VIRT(addr) ((addr) + 0xFFFFFFFF80000000ULL)
#define PAGE_ADDR_MASK (0x000FFFFFFFFFF000ULL)
#define PRESENT_BIT (1ULL) // present bit for entry
#define RW_BIT (2ULL) // read/write bit for entry
#define CACHE_DISABLE_BIT (1ULL << 4)
#define MMIO_VIRT_BASE (0xFFFFFFFFC0000000ULL)

typedef struct __attribute__((aligned(4096))){
    uint64_t entries[NUM_ENTRIES]; //512 * 8 = 4096 bytes
} page_table_t;

typedef struct __attribute__ ((aligned(4096))){
    page_table_t base;
} l4_table_t;

typedef struct __attribute__ ((aligned(4096))){
    page_table_t base;
} l3_table_t;

typedef struct __attribute__ ((aligned(4096))){
    page_table_t base;
} l2_table_t;

typedef struct __attribute__ ((aligned(4096))){
    page_table_t base;
} l1_table_t;

void initialize_4_level_paging();
void cr3_init(uint64_t phys_addr);
void tlb_flush(uint64_t virt_addr);
void map_page(uint64_t virt_addr, uint64_t phys_addr, uint64_t flags);
void initialize_table(page_table_t* page_table);
/*
This function returns physical address of an allocated frame and it is used only for RAM bitmap
*/
uint64_t allocate_frame();
/*
This function allocates physical frame for a virtual address and maps it with paging tables
*/
void alloc_and_map_page(uint64_t virt_addr, uint64_t flags);

#endif