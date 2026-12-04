// 用 -I os/include 里的统一路径,避免同一个头文件出现两种写法
// (写成 "../include/linux/gdt.h" 的话 IDE 会把它当成另一个文件,报 C3799)
#include "linux/gdt.h"
#include "linux/kernel.h"
#include "../include/string.h"

#define GDT_SIZE 256
// 每个 GDT 表项正好 8 字节(packed),直接用 gdt_item_t 声明,
// 免得 &gdt[i] 是 u64* 而 gdt_item_t* 赋值时类型不兼容
gdt_item_t gdt[GDT_SIZE] = {0};

gdtr32_data_t gdtr32_data;

static void install_x64_code_descriptor(int gdt_index){
    gdt_item_t* item = &gdt[gdt_index];
    item->limit_low = 0;
    item->base_low = 0;
    item->type = 0b1000;
    item->segment = 1;
    item->dpl = 0;
    item->present = 1;
    item->limit_high = 0;
    item->available = 0;
    item->long_mode = 1;
    item->big = 0;
    item->granularity = 0;
    item->base_high = 0;

}

static void install_x64_data_descriptor(int gdt_index){
    gdt_item_t* item = &gdt[gdt_index];
    item->limit_low = 0;
    item->base_low = 0;
    item->type = 0b0010;
    item->segment = 1;
    item->dpl = 0;
    item->present = 1;
    item->limit_high = 0;
    item->available = 0;
    item->long_mode = 1;
    item->big = 0;
    item->granularity = 0;
    item->base_high = 0;
}

void install_x64_descriptor(){
    asm volatile("sgdt gdtr32_data;");
    printk("old gdt: base: 0x%x, limit: 0x%x\n", gdtr32_data.base, gdtr32_data.limit);
    memcpy(gdt, (void*)gdtr32_data.base, gdtr32_data.limit);
    install_x64_code_descriptor(3);
    install_x64_data_descriptor(4);
    gdtr32_data.base = (int)&gdt;
    gdtr32_data.limit = sizeof(gdt) - 1;
    printk("new gdt: base: 0x%x, limit: 0x%x\n", gdtr32_data.base, gdtr32_data.limit);
    asm volatile("lgdt gdtr32_data;");
}

