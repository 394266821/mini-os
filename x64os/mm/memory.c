#include "../include/mm.h"
#include "../include/string.h"
#include "../include/assert.h"

#define ARDS_ADDR 0x7e00

#define VALID_MEMORY_FORM 0x100000
#define PHY_MEMORY_USE_FORM 0xa00000
#define ZONE_VALID 1
#define ZONE_RESERVED 2

physics_memory_info_t g_physics_memory;
physics_memory_map_t g_physics_memory_map;

void phy_memory_init(){
    check_memory_info_t *p = (check_memory_info_t*)ARDS_ADDR;
    check_memory_item_t *p_data = (check_memory_item_t*)(ARDS_ADDR + 2);
    
    for(int i=0; i < p->times; i++){
        check_memory_item_t* tmp = p_data + i;
        if(tmp->base_addr_low > 0 && tmp->type == ZONE_VALID){
            g_physics_memory.addr_start = tmp->base_addr_low;
            g_physics_memory.valid_mem_size = tmp->length_low;
            g_physics_memory.addr_end = tmp->base_addr_low + tmp->length_low;
        }
    }

    if(VALID_MEMORY_FORM != g_physics_memory.addr_start){
        printk("[%s:%d] no valid physics memory\n", __FILE__, __LINE__);
        return;
    }

    g_physics_memory.pages_total = g_physics_memory.valid_mem_size >> 12;
    g_physics_memory.pages_used = 0;
    g_physics_memory.pages_free = g_physics_memory.pages_total - (PHY_MEMORY_USE_FORM >> 12);

    {
        g_physics_memory_map.addr_base = PHY_MEMORY_USE_FORM;
        g_physics_memory_map.bitmap_buf = (uchar*)0x500;
        g_physics_memory_map.pages_total = g_physics_memory.pages_free;

        u32 bitmap_len = g_physics_memory_map.pages_total / 8;
        bitmap_len += (0 == g_physics_memory_map.pages_total % 8)? 0: 1;
        memset(g_physics_memory_map.bitmap_buf, 0, bitmap_len);
        bitmap_make(&g_physics_memory_map.bitmap, g_physics_memory_map.bitmap_buf, bitmap_len, 0);
    }
    
}

void* get_free_page(){
    int64 ret;
    int index = bitmap_scan(&g_physics_memory_map.bitmap, 1);
    assert(-1 != index);
    ret = g_physics_memory_map.addr_base + (index << 12);
    return (void*)ret;
}

void free_page(void* p){
    int index = ((unsigned long)p - g_physics_memory_map.addr_base) >> 12;
    assert(index < g_physics_memory_map.bitmap.length);
    bitmap_set(&g_physics_memory_map.bitmap, index, 0);
}

void print_check_memory_info(){
    check_memory_info_t *p = (check_memory_info_t*)ARDS_ADDR;
    check_memory_item_t *p_data = (check_memory_item_t*)(ARDS_ADDR + 2);

    unsigned short times = p->times;

    printk("=====Memory Check Info=====\n");
    for(int i=0; i<times; i++){
        check_memory_item_t *tmp = p_data + i;
        printk("\t %x, %x, %x, %x, %d\n", tmp->base_addr_high, tmp->base_addr_low, tmp->length_high, tmp->length_low, tmp->type);
    }
    printk("=====Memory Check Info=====\n");

}