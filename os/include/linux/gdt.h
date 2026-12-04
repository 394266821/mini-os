#ifndef ZIYA_OS_X64_GDT_H
#define ZIYA_OS_X64_GDT_H

#include "types.h"

#pragma pack(2)
typedef struct _gdtr32_data_t{
    short limit;
    int base;
} gdtr32_data_t;
#pragma pack()

typedef struct _gdt_item_t{
    unsigned short limit_low;
    unsigned int base_low:24;
    unsigned char type:4;
    unsigned char segment:1;
    unsigned char dpl:2;
    unsigned char present:1;
    unsigned char limit_high:4;
    unsigned char available:1;
    unsigned char long_mode:1;
    unsigned char big:1;
    unsigned char granularity:1;
    unsigned char base_high;
} __attribute__((packed)) gdt_item_t;

void install_x64_descriptor();

#endif