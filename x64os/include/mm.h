#ifndef TB_X64OS_INCLUDE_CC_H
#define TB_X64OS_INCLUDE_CC_H

#include "linux/types.h"
#include "bitmap.h"

typedef struct{
    unsigned int base_addr_low;
    unsigned int base_addr_high;
    unsigned int length_low;
    unsigned int length_high;
    unsigned int type;
}check_memory_item_t;

typedef struct{
    unsigned short times;
    check_memory_item_t* data;
}check_memory_info_t;

typedef struct{
    uint addr_start;
    uint addr_end;
    uint valid_mem_size;
    uint pages_total;
    uint pages_free;
    uint pages_used;
}physics_memory_info_t;

typedef struct{
    uint addr_base;
    uint pages_total;
    bitmap_t bitmap;
    uchar* bitmap_buf;
}physics_memory_map_t;

void print_check_memory_info();
void phy_memory_init();
void* get_free_page();
void free_page(void* p);

#endif