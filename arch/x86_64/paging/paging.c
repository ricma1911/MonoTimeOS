#include "paging.h"

uint64_t map_address(uint64_t pt_el){
    return pt_el % 10;
}